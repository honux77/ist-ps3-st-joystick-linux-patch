savedcmd_hid-sony.mod := printf '%s\n'   hid-sony.o | awk '!x[$$0]++ { print("./"$$0) }' > hid-sony.mod
