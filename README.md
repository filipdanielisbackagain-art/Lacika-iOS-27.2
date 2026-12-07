# Lacika-iOS-27.2
Experimental Darwin 27.2 / XNU porting project for Motorola Moto G60 (hanoip).

## Bootloader development

The first native UEFI source prototypes are now under `bootloader/`:

- `bootloader/LacikaBootManager/` — AArch64 EDK II UEFI boot-menu application.
- `bootloader/xnuloader/` — separate UEFI loader-stage prototype, built with the output name `loader.efi`.
- `docs/BOOTLOADER_STATUS.md` — implemented features, limitations, and safety notes.

**Current status:** source scaffold only; not yet compiled, QEMU-tested, or tested on the Moto G60. The XNU handoff and stock-Android return path are not implemented. Do not flash these files to a phone.
