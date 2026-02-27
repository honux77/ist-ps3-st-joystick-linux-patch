# IST SOLUTION PS3 조이스틱 드라이버 패치 가이드 (Arch Linux)

## 문제 원인

`hid-sony` 커널 드라이버가 Sony Sixaxis MAC 주소(feature report 0xf2)를 요청하는데,
IST SOLUTION clone이 이를 지원하지 않아 `failed to claim input` 오류가 발생합니다.

**적용 패치:**
1. `sony_check_add()` — 0xf2 실패 시 중복 체크를 건너뜀 (치명적 오류 → 경고)
2. `sixaxis_set_operational_usb()` — step 1 실패 시 이미 operational 상태로 간주

---

## 사전 준비

```bash
# 필수 패키지 설치
sudo pacman -S base-devel linux-headers git wget

# LTS 커널 사용 중이라면
# sudo pacman -S linux-lts-headers
```

> **커널 확인:** `uname -r` 로 현재 커널 버전과 종류를 먼저 확인하세요.

---

## 방법 1: 수동 설치 (빠르지만 커널 업데이트 시 재적용 필요)

### 1단계 — 작업 디렉터리 생성

```bash
mkdir -p ~/ist-ps3-driver/src
cd ~/ist-ps3-driver
```

### 2단계 — 커널 버전에 맞는 소스 다운로드

```bash
KVER=$(uname -r | sed 's/-.*//')   # 예: 6.12.9

wget "https://raw.githubusercontent.com/torvalds/linux/v${KVER}/drivers/hid/hid-sony.c" \
     -O src/hid-sony.c

wget "https://raw.githubusercontent.com/torvalds/linux/v${KVER}/drivers/hid/hid-ids.h" \
     -O src/hid-ids.h
```

> GitHub에 해당 태그가 없으면 `v${KVER}` 대신 `master` 로 시도하거나
> https://github.com/torvalds/linux/tags 에서 가장 가까운 버전을 사용하세요.

### 3단계 — 패치 적용

```bash
# 패치 1: sony_check_add() — 0xf2 MAC 주소 실패를 경고로 처리
sed -i 's/hid_err(sc->hdev, "failed to retrieve feature report 0xf2 with the Sixaxis MAC address\\n");/hid_warn(sc->hdev, "failed to retrieve feature report 0xf2 with the Sixaxis MAC address; duplicate check skipped\\n");/' src/hid-sony.c

sed -i '/duplicate check skipped/{n;s/ret = ret < 0 ? ret : -EINVAL;/ret = 0;/}' src/hid-sony.c

# 패치 2: sixaxis_set_operational_usb() — step 1 실패를 경고로 처리
sed -i 's/hid_err(hdev, "can'\''t set operational mode: step 1\\n");/hid_warn(hdev, "can'\''t set operational mode: step 1; assuming already operational\\n");\n\t\tret = 0;/' src/hid-sony.c
```

> **또는** 아래 패치 파일을 직접 적용할 수도 있습니다 (더 안전한 방법):

```bash
cat > /tmp/ist-ps3.patch << 'EOF'
--- a/drivers/hid/hid-sony.c
+++ b/drivers/hid/hid-sony.c
@@ -1147,7 +1147,8 @@ static int sixaxis_set_operational_usb(struct hid_device *hdev)
 	if (ret < 0) {
-		hid_err(hdev, "can't set operational mode: step 1\n");
-		goto out;
+		hid_warn(hdev, "can't set operational mode: step 1; assuming already operational\n");
+		ret = 0;
+		goto out;
 	}
@@ -1811,8 +1811,8 @@ static int sony_check_add(struct sony_sc *sc)
 		if (ret != SIXAXIS_REPORT_0xF2_SIZE) {
-			hid_err(sc->hdev, "failed to retrieve feature report 0xf2 with the Sixaxis MAC address\n");
-			ret = ret < 0 ? ret : -EINVAL;
-			goto out_free;
+			hid_warn(sc->hdev, "failed to retrieve feature report 0xf2 with the Sixaxis MAC address; duplicate check skipped\n");
+			ret = 0;
+			goto out_free;
 		}
EOF

patch -p1 -d src < /tmp/ist-ps3.patch
```

### 4단계 — Kbuild 파일 생성

```bash
echo 'obj-m := hid-sony.o' > src/Kbuild
```

### 5단계 — 빌드

```bash
make -C /lib/modules/$(uname -r)/build M=$(pwd)/src modules
```

### 6단계 — 설치

```bash
# 압축 및 교체
zstd -19 -f src/hid-sony.ko -o src/hid-sony.ko.zst

# 기존 모듈 백업
sudo cp /lib/modules/$(uname -r)/kernel/drivers/hid/hid-sony.ko.zst \
        /lib/modules/$(uname -r)/kernel/drivers/hid/hid-sony.ko.zst.bak

# 설치
sudo cp src/hid-sony.ko.zst \
        /lib/modules/$(uname -r)/kernel/drivers/hid/hid-sony.ko.zst

sudo depmod -a

# 모듈 재로드
sudo rmmod hid_sony 2>/dev/null; sudo modprobe hid_sony
```

### 7단계 — 확인

조이스틱을 꽂고 dmesg를 확인합니다:

```bash
dmesg | grep -i sony | tail -5
```

성공 시 아래처럼 `input,` 이 포함되고 "failed to claim input" 이 없어야 합니다:

```
sony ...: failed to retrieve ... ; duplicate check skipped
sony ...: can't set operational mode: step 1; assuming already operational
input: IST SOLUTION INC.  IST SOLUTION PS3 (ST) as ...
sony ...: input,hiddev3,hidraw8: USB HID v81.00 Joystick [...] on usb-...
```

---

## 방법 2: DKMS 설치 (권장 — 커널 업데이트 후 자동 재빌드)

DKMS를 사용하면 `pacman -Syu` 로 커널이 업데이트될 때 모듈이 자동으로 재빌드됩니다.

### 1단계 — DKMS 패키지 설치

```bash
sudo pacman -S dkms
```

### 2단계 — DKMS 모듈 디렉터리 구성

```bash
sudo mkdir -p /usr/src/hid-sony-ist-1.0
```

### 3단계 — 소스 파일 복사 (패치 적용된 것)

방법 1의 1~4단계를 완료한 후:

```bash
sudo cp ~/ist-ps3-driver/src/hid-sony.c  /usr/src/hid-sony-ist-1.0/
sudo cp ~/ist-ps3-driver/src/hid-ids.h   /usr/src/hid-sony-ist-1.0/
sudo cp ~/ist-ps3-driver/src/Kbuild      /usr/src/hid-sony-ist-1.0/
```

### 4단계 — dkms.conf 작성

```bash
sudo tee /usr/src/hid-sony-ist-1.0/dkms.conf << 'EOF'
PACKAGE_NAME="hid-sony-ist"
PACKAGE_VERSION="1.0"

BUILT_MODULE_NAME[0]="hid-sony"
DEST_MODULE_LOCATION[0]="/kernel/drivers/hid"

STRIP[0]="no"
AUTOINSTALL="yes"
EOF
```

### 5단계 — DKMS 등록 및 빌드

```bash
sudo dkms add hid-sony-ist/1.0
sudo dkms build hid-sony-ist/1.0
sudo dkms install hid-sony-ist/1.0
```

### 6단계 — 모듈 재로드

```bash
sudo rmmod hid_sony 2>/dev/null; sudo modprobe hid_sony
```

### DKMS 상태 확인

```bash
dkms status
# 출력 예: hid-sony-ist/1.0, 6.12.9-arch1-1, x86_64: installed
```

### 제거 방법

```bash
sudo dkms remove hid-sony-ist/1.0 --all
sudo rm -rf /usr/src/hid-sony-ist-1.0
```

---

## 문제 해결

### `hid-ids.h` 없음 오류
커널 버전 태그가 GitHub에 없을 때 발생합니다. `master` 브랜치로 시도하세요:
```bash
wget "https://raw.githubusercontent.com/torvalds/linux/master/drivers/hid/hid-ids.h" \
     -O src/hid-ids.h
```

### `Module.symvers` 경고
무시해도 됩니다. 빌드는 정상적으로 완료됩니다.

### 커널 업데이트 후 방법 1 재적용
수동 설치(방법 1)는 커널 업데이트 시 원래 모듈로 돌아갑니다.
업데이트 후 5~6단계를 다시 실행하거나, 방법 2(DKMS)로 전환하세요.

### 입력 테스트
```bash
# 조이스틱 입력 테스트
sudo pacman -S joyutils
jstest /dev/input/js0
```

---

## 참고

- **대상 장치:** IST SOLUTION PS3 (ST), `idVendor=054c idProduct=0268`
- **영향받는 드라이버:** `hid-sony` (Sony PS3 Sixaxis/DualShock3 드라이버)
- **패치 원리:** clone 컨트롤러가 구현하지 않은 feature report 0xf2 실패를 치명적 오류 대신 경고로 처리
