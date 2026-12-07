#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/LoadedImage.h>
#include <Guid/FileInfo.h>

#define LACIKA_LOADER_PATH L"\\EFI\\LACIKA\\loader.efi"

STATIC UINTN mSelection = 0;
STATIC EFI_HANDLE mImageHandle = NULL;
STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL *mGop = NULL;

STATIC VOID
FillRect(UINTN X, UINTN Y, UINTN Width, UINTN Height, UINT8 Red, UINT8 Green, UINT8 Blue)
{
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL Pixel;
  if (mGop == NULL || Width == 0 || Height == 0 ||
      X >= mGop->Mode->Info->HorizontalResolution ||
      Y >= mGop->Mode->Info->VerticalResolution) {
    return;
  }

  if (Width > mGop->Mode->Info->HorizontalResolution - X) {
    Width = mGop->Mode->Info->HorizontalResolution - X;
  }
  if (Height > mGop->Mode->Info->VerticalResolution - Y) {
    Height = mGop->Mode->Info->VerticalResolution - Y;
  }

  Pixel.Red = Red;
  Pixel.Green = Green;
  Pixel.Blue = Blue;
  Pixel.Reserved = 0;
  mGop->Blt(mGop, &Pixel, EfiBltVideoFill, 0, 0, X, Y, Width, Height, 0);
}

STATIC VOID
PutText(UINTN Column, UINTN Row, UINTN Attribute, CONST CHAR16 *Text)
{
  gST->ConOut->SetAttribute(gST->ConOut, Attribute);
  gST->ConOut->SetCursorPosition(gST->ConOut, Column, Row);
  gST->ConOut->OutputString(gST->ConOut, (CHAR16 *)Text);
}

STATIC VOID
DrawScreen(VOID)
{
  UINTN Width;
  UINTN Height;
  UINTN CardWidth;
  UINTN Left;
  UINTN Top;

  gST->ConOut->ClearScreen(gST->ConOut);

  if (mGop != NULL) {
    Width = mGop->Mode->Info->HorizontalResolution;
    Height = mGop->Mode->Info->VerticalResolution;
    CardWidth = (Width > 680) ? 560 : Width - 40;
    Left = (Width - CardWidth) / 2;
    Top = Height / 5;

    FillRect(0, 0, Width, Height, 9, 9, 14);
    FillRect(Left, Top, CardWidth, 190, 28, 20, 29);
    FillRect(Left, Top, 5, 190, 237, 38, 63);
    FillRect(Left, Top + 215, CardWidth, 150, 22, 23, 31);
    FillRect(Left, Top + 215, 5, 150, 70, 190, 125);

    if (mSelection == 0) {
      FillRect(Left, Top + 185, CardWidth, 3, 237, 38, 63);
    } else {
      FillRect(Left, Top + 365, CardWidth, 3, 70, 190, 125);
    }
  }

  gST->ConOut->EnableCursor(gST->ConOut, FALSE);
  PutText(2, 1, EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK), L"L A C I K A   B O O T   M A N A G E R");
  PutText(2, 3, EFI_TEXT_ATTR(EFI_RED, EFI_BLACK), L"LACIKA-iOS-27.2");
  PutText(2, 4, EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK), L"Experimental Darwin / XNU project - Motorola hanoip");
  PutText(3, 7, EFI_TEXT_ATTR(mSelection == 0 ? EFI_WHITE : EFI_GRAY, EFI_BLACK),
          mSelection == 0 ? L">  Boot Lacika-iOS-27.2" : L"   Boot Lacika-iOS-27.2");
  PutText(5, 8, EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK), L"   Experimental - ARM64 - XNU");
  PutText(3, 11, EFI_TEXT_ATTR(mSelection == 1 ? EFI_WHITE : EFI_GRAY, EFI_BLACK),
          mSelection == 1 ? L">  Reboot to Stock Android" : L"   Reboot to Stock Android");
  PutText(5, 12, EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK), L"   Original Motorola system");
  PutText(2, 16, EFI_TEXT_ATTR(EFI_YELLOW, EFI_BLACK), L"UP/DOWN: Select    ENTER: Confirm");
  PutText(2, 18, EFI_TEXT_ATTR(EFI_DARKGRAY, EFI_BLACK), L"Early UEFI prototype - not yet device tested");
}

STATIC EFI_STATUS
ReadLoaderImage(OUT VOID **ImageBuffer, OUT UINTN *ImageSize)
{
  EFI_STATUS Status;
  EFI_LOADED_IMAGE_PROTOCOL *LoadedImage;
  EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *FileSystem;
  EFI_FILE_PROTOCOL *Root;
  EFI_FILE_PROTOCOL *File;
  EFI_FILE_INFO *FileInfo;
  UINTN InfoSize;
  UINTN ReadSize;

  *ImageBuffer = NULL;
  *ImageSize = 0;

  Status = gBS->HandleProtocol(mImageHandle, &gEfiLoadedImageProtocolGuid, (VOID **)&LoadedImage);
  if (EFI_ERROR(Status)) return Status;

  Status = gBS->HandleProtocol(LoadedImage->DeviceHandle, &gEfiSimpleFileSystemProtocolGuid, (VOID **)&FileSystem);
  if (EFI_ERROR(Status)) return Status;

  Status = FileSystem->OpenVolume(FileSystem, &Root);
  if (EFI_ERROR(Status)) return Status;

  Status = Root->Open(Root, &File, LACIKA_LOADER_PATH, EFI_FILE_MODE_READ, 0);
  Root->Close(Root);
  if (EFI_ERROR(Status)) return Status;

  InfoSize = 0;
  Status = File->GetInfo(File, &gEfiFileInfoGuid, &InfoSize, NULL);
  if (Status != EFI_BUFFER_TOO_SMALL) {
    File->Close(File);
    return EFI_ERROR(Status) ? Status : EFI_BAD_BUFFER_SIZE;
  }

  FileInfo = AllocatePool(InfoSize);
  if (FileInfo == NULL) {
    File->Close(File);
    return EFI_OUT_OF_RESOURCES;
  }

  Status = File->GetInfo(File, &gEfiFileInfoGuid, &InfoSize, FileInfo);
  if (EFI_ERROR(Status) || FileInfo->FileSize == 0 || FileInfo->FileSize > MAX_UINTN) {
    if (!EFI_ERROR(Status)) Status = EFI_BAD_BUFFER_SIZE;
    FreePool(FileInfo);
    File->Close(File);
    return Status;
  }

  *ImageSize = (UINTN)FileInfo->FileSize;
  FreePool(FileInfo);

  *ImageBuffer = AllocatePool(*ImageSize);
  if (*ImageBuffer == NULL) {
    File->Close(File);
    return EFI_OUT_OF_RESOURCES;
  }

  ReadSize = *ImageSize;
  Status = File->Read(File, &ReadSize, *ImageBuffer);
  File->Close(File);
  if (EFI_ERROR(Status) || ReadSize != *ImageSize) {
    FreePool(*ImageBuffer);
    *ImageBuffer = NULL;
    *ImageSize = 0;
    return EFI_ERROR(Status) ? Status : EFI_DEVICE_ERROR;
  }

  return EFI_SUCCESS;
}

STATIC EFI_STATUS
LaunchXnuLoader(VOID)
{
  EFI_STATUS Status;
  EFI_HANDLE ChildImage;
  VOID *ImageBuffer;
  UINTN ImageSize;

  Status = ReadLoaderImage(&ImageBuffer, &ImageSize);
  if (EFI_ERROR(Status)) {
    PutText(2, 21, EFI_TEXT_ATTR(EFI_RED, EFI_BLACK), L"Cannot find/read \\EFI\\LACIKA\\loader.efi");
    gBS->Stall(2500000);
    return Status;
  }

  Status = gBS->LoadImage(FALSE, gImageHandle, NULL, ImageBuffer, ImageSize, &ChildImage);
  FreePool(ImageBuffer);
  if (EFI_ERROR(Status)) {
    PutText(2, 21, EFI_TEXT_ATTR(EFI_RED, EFI_BLACK), L"UEFI LoadImage rejected loader.efi");
    gBS->Stall(2500000);
    return Status;
  }

  PutText(2, 21, EFI_TEXT_ATTR(EFI_LIGHTGREEN, EFI_BLACK), L"Starting Lacika XNU loader...");
  Status = gBS->StartImage(ChildImage, NULL, NULL);
  if (EFI_ERROR(Status)) {
    PutText(2, 22, EFI_TEXT_ATTR(EFI_RED, EFI_BLACK), L"XNULoader returned an error.");
    gBS->Stall(2500000);
  }
  return Status;
}

EFI_STATUS
EFIAPI
UefiMain(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;
  EFI_INPUT_KEY Key;

  (VOID)SystemTable;
  mImageHandle = ImageHandle;

  gBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID **)&mGop);
  DrawScreen();

  for (;;) {
    Status = gST->ConIn->ReadKeyStroke(gST->ConIn, &Key);
    if (Status == EFI_NOT_READY) {
      gBS->Stall(10000);
      continue;
    }
    if (EFI_ERROR(Status)) continue;

    if (Key.ScanCode == SCAN_UP || Key.ScanCode == SCAN_DOWN) {
      mSelection = (mSelection == 0) ? 1 : 0;
      DrawScreen();
    } else if (Key.UnicodeChar == CHAR_CARRIAGE_RETURN) {
      if (mSelection == 0) {
        LaunchXnuLoader();
        DrawScreen();
      } else {
        PutText(2, 21, EFI_TEXT_ATTR(EFI_YELLOW, EFI_BLACK),
                L"Stock reboot is disabled until hanoip boot-chain support is verified.");
        PutText(2, 22, EFI_TEXT_ATTR(EFI_LIGHTGRAY, EFI_BLACK),
                L"No Android partitions or boot settings have been changed.");
        gBS->Stall(3500000);
        DrawScreen();
      }
    }
  }
}
