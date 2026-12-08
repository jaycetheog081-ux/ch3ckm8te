#!/bin/sh
# file: unload.sh — unload and remove Ch3ckmat3.kext
# run as root on-device

KEXT_DST="/var/jb/Library/Extensions/Ch3ckmat3.kext"

echo "[*] unloading..."
kextunload "$KEXT_DST"
if [ $? -ne 0 ]; then
    echo "[!] kextunload failed — may already be unloaded"
fi

echo "[*] removing bundle..."
rm -rf "$KEXT_DST"

echo "[*] verifying removal..."
ls /dev/Ch3ckmat3 2>/dev/null && echo "[!] node still present" || echo "[+] /dev/Ch3ckmat3 gone"

echo "[+] done"
