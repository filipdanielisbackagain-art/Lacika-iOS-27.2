#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Guid/FileInfo.h>

#define XNU_IMAGE_PATH L"\\EFI\\LACIKA\\XNU"

EFI_STATUS
EFIAPI
UefiMain(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;
  EFI_LOADED_IMAGE_PROTOCOL *LoadedImage;
  EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *FileSystem;
  EFI_FILE_PROTOCOL *Root;
  EFI_FILE_PROTOCOL *KernelFile;

  (VOID)SystemTable;
  Print(L"\nLacika XNULoader - early UEFI stage\n");
  Print(L"Target: Motorola Moto G60 (hanoip), ARM64\n\n");

  Status = gBS->HandleProtocol(ImageHandle, &gEfiLoadedImageProtocolGuid, (VOID **)&LoadedImage);
  if (EFI_ERROR(Status)) {
    Print(L"ERROR: Cannot identify loader device: %r\n", Status);
    return Status;
  }

  Status = gBS->HandleProtocol(LoadedImage->DeviceHandle, &gEfiSimpleFileSystemProtocolGuid, (VOID **)&FileSystem);
  if (EFI_ERROR(Status)) {
    Print(L"ERROR: No UEFI filesystem protocol: %r\n", Status);
    return Status;
  }

  Status = FileSystem->OpenVolume(FileSystem, &Root);
  if (EFI_ERROR(Status)) {
    Print(L"ERROR: Cannot open boot volume: %r\n", Status);
    return Status;
  }

  Status = Root->Open(Root, &KernelFile, XNU_IMAGE_PATH, EFI_FILE_MODE_READ, 0);
  Root->Close(Root);
  if (EFI_ERROR(Status)) {
    Print(L"XNU payload not found at %s\n", XNU_IMAGE_PATH);
    Print(L"Expected path: \\EFI\\LACIKA\\XNU\n");
    return Status;
  }

  KernelFile->Close(KernelFile);
  Print(L"XNU payload file found.\n");
  Print(L"\nSAFE STOP: kernel format validation, memory-map preparation,");
  Print(L" device-tree handoff and ARM64 XNU entry are not implemented yet.\n");
  Print(L"No kernel was executed.\n");
  return EFI_UNSUPPORTED;
}
