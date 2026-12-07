# Lacika UEFI bootloader status

## Implemented in source

- An EDK II AArch64 UEFI application named `LacikaBootManager`.
- Basic framebuffer background/card drawing through UEFI Graphics Output Protocol (GOP).
- Firmware-console text labels and Up/Down + Enter keyboard navigation.
- A loader launch path that reads `\\EFI\\LACIKA\\loader.efi` from the same EFI filesystem and calls UEFI `LoadImage()` / `StartImage()`.
- A separate UEFI application whose output filename is `loader.efi`.
- The loader-stage prototype checks for an XNU payload at `\\EFI\\LACIKA\\XNU` and deliberately stops safely.

## Not implemented

This is not yet a bootable XNU port. The loader currently does **not** parse or relocate an XNU Mach-O image, prepare the XNU-required memory map or boot arguments, construct the required device tree, initialize hanoip platform hardware, or transfer control to the XNU ARM64 entry point.

The stock Android menu item is intentionally informational only. It does not reboot or change boot variables. A safe stock return path must be established from the Moto G60 boot-chain documentation and device testing before enabling it.

The GUI currently combines GOP-drawn panels with UEFI firmware text output. It does not yet embed a custom font renderer or reproduce the HTML/CSS typography pixel-for-pixel. Touchscreen input is not implemented; keyboard navigation is the initial input path.

## Build environment

These modules target EDK II and AArch64. They are source files, not prebuilt EFI binaries. Build them with a compatible EDK II checkout and toolchain. The platform DSC is `bootloader/LacikaBootManager/LacikaBootManager.dsc`.

The generated files should be staged on a test EFI System Partition as:

- `EFI/LACIKA/LacikaBootManager.efi`
- `EFI/LACIKA/loader.efi`

Do not flash these to the phone yet. First build and run the applications in an AArch64 UEFI test environment such as QEMU, then validate the Moto G60 UEFI/firmware entry path separately.

## Safety

Do not overwrite Motorola bootloader, boot, vendor_boot, vbmeta, or other partitions as part of this prototype. Prefer disposable QEMU images and non-destructive RAM boot where the device firmware supports it.
