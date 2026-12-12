# EFI API

A small reusable API for building 64-bit UEFI applications with GNU EFI.
The demo identifies the firmware, reads the system time and memory map,
and waits for a key press before returning to the firmware.

## Requirements

- A 64-bit Linux host
- `gcc`, `ld`, `objcopy`, `make`
- GNU EFI headers and libraries
- Optional: `dosfstools`, `mtools`, QEMU, and OVMF for a virtual boot

On Ubuntu:

```sh
sudo apt-get install build-essential gnu-efi dosfstools mtools qemu-system-x86 ovmf
```

## Build

```sh
make
```

The UEFI executable is written to:

```text
build/EFI/BOOT/BOOTX64.EFI
```

## Boot in QEMU

```sh
make run
```

To add EFI API support to another application, include `src/efi_api.h`,
call `EfiApiInitialize(image_handle, system_table)` from `efi_main`,
and use the `EfiApi*` functions.

## Windows GitHub API CLI

The separate `github-api.exe` Windows CLI provides read-only repository,
branch, and release lookups. It is built by the **Build Windows GitHub API CLI**
workflow; download the `github-api-windows-amd64` artifact from a successful
workflow run in the repository's Actions tab.

```powershell
.\github-api.exe repo OWNER/REPO
.\github-api.exe branches OWNER/REPO
.\github-api.exe releases OWNER/REPO 2
```

Public lookups work without authentication. For authenticated requests, set
`GITHUB_TOKEN` to a GitHub personal access token in the environment. Do not
put account passwords or tokens in source code or command-line arguments.

## UEFI API

| Function | Purpose |
| --- | --- |
| `EfiApiInitialize` | Store the image handle and system table |
| `EfiApiClearScreen` | Clear the console |
| `EfiApiPrint` | Write text without a line ending |
| `EfiApiPrintLine` | Write text followed by CR/LF |
| `EfiApiReadKey` | Wait for and read a console key |
| `EfiApiGetTime` | Read the UEFI runtime clock |
| `EfiApiGetFirmwareInfo` | Read firmware vendor and revision |
| `EfiApiGetMemoryMap` | Count memory map descriptors |
| `EfiApiResetSystem` | Request a firmware reset |
