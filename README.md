# Ch3ckmat3 — iOS Kernel Extension

Creates `/dev/Ch3ckmat3` and publishes an IOKit service to the kernel plane.

**Targets:** A14–A18 (arm64e + PAC) · iOS 26.0–27.2.1 · rootless jailbreak

---

## Files

| File | Purpose |
|---|---|
| `Ch3ckmat3.hpp` | IOService + IOUserClient declarations |
| `Ch3ckmat3.cpp` | cdev callbacks, IOKit lifecycle, cdevsw registration |
| `Info.plist` | Bundle metadata, KPI dependencies, IOKit personality |
| `Makefile` | Theos build config (arm64e, iOS 26 deployment target) |
| `load.sh` | Copy, permission-fix, load, verify on-device |
| `unload.sh` | Unload and remove bundle on-device |

---

## Build

Requires [Theos](https://theos.dev) with iOS 26 SDK.

```sh
make clean && make
```

Output: `.theos/obj/Ch3ckmat3.kext`

---

## Deploy

Transfer the built `.kext` bundle to the device, then:

```sh
chmod +x load.sh
./load.sh
```

Verify:

```sh
ls -la /dev/Ch3ckmat3
ioreg -l -w0 | grep -i ch3ckmat3
```

---

## KPI version pin

`OSBundleLibraries` in `Info.plist` is set to `26.0`.  
On iOS 27.x devices, update the version strings to match the running KPI:

```sh
# on-device — shows live KPI versions
kextstat | grep com.apple.kpi
```

Replace `26.0` entries in `Info.plist` with the matching output.

---

## PAC note (arm64e)

The `cdevsw` table holds function pointers in kernel data.  
On A12+ the compiler authenticates these via `__ptrauth`.  
If you extend `g_cdevsw` with custom callbacks and see `paciasp` faults  
in Corellium traces, annotate the offending pointers:

```cpp
__attribute__((noinline)) static int my_callback(...) { ... }
```

---

## Unload

```sh
chmod +x unload.sh
./unload.sh
```
