#!/bin/sh
# file: load.sh — deploy + load Ch3ckmat3.kext on rootless jailbreak
# run as root on-device

KEXT_SRC="./Ch3ckmat3.kext"
KEXT_DST="/var/jb/Library/Extensions/Ch3ckmat3.kext"

# ── copy bundle ──
echo "[*] copying kext bundle..."
cp -r "$KEXT_SRC" "$KEXT_DST"

# ── fix ownership and permissions — kextload enforces these ──
echo "[*] fixing ownership..."
chown -R root:wheel "$KEXT_DST"
chmod -R 755        "$KEXT_DST"

# ── load ──
echo "[*] loading..."
kextload "$KEXT_DST"
if [ $? -ne 0 ]; then
    echo "[!] kextload failed — check /var/log/system.log"
    exit 1
fi

# ── verify ──
echo "[*] verifying device node..."
ls -la /dev/Ch3ckmat3

echo "[*] verifying IOKit plane..."
ioreg -l -w0 | grep -i ch3ckmat3

echo "[+] done"
