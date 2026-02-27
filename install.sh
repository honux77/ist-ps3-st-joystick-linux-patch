#!/bin/bash
set -e

KVER=$(uname -r)
DEST="/lib/modules/${KVER}/kernel/drivers/hid"
SRC="/home/honux/ist-ps3-driver/src/hid-sony.ko"

echo "[1/5] 패치된 모듈 압축..."
zstd -19 -f "${SRC}" -o "${SRC}.zst"

echo "[2/5] 기존 모듈 백업..."
cp "${DEST}/hid-sony.ko.zst" "${DEST}/hid-sony.ko.zst.bak"

echo "[3/5] 패치된 모듈 설치..."
cp "${SRC}.zst" "${DEST}/hid-sony.ko.zst"

echo "[4/5] 모듈 DB 갱신..."
depmod -a

echo "[5/5] 모듈 재로드..."
rmmod hid_sony 2>/dev/null || true
modprobe hid_sony

echo ""
echo "완료! 조이스틱을 다시 꽂아주세요."
