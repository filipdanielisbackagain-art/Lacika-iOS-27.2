[Defines]
  PLATFORM_NAME                  = LacikaBootManager
  PLATFORM_GUID                  = 8B5C9B42-7A31-4A40-9D7E-9D7A27A20003
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION               = 0x0001001B
  OUTPUT_DIRECTORY                = Build/LacikaBootManager
  SUPPORTED_ARCHITECTURES         = AARCH64
  BUILD_TARGETS                   = DEBUG|RELEASE

[Packages]
  MdePkg/MdePkg.dec

[LibraryClasses]
  UefiApplicationEntryPoint|MdePkg/Library/UefiApplicationEntryPoint/UefiApplicationEntryPoint.inf
  UefiLib|MdePkg/Library/UefiLib/UefiLib.inf
  UefiBootServicesTableLib|MdePkg/Library/UefiBootServicesTableLib/UefiBootServicesTableLib.inf
  MemoryAllocationLib|MdePkg/Library/UefiMemoryAllocationLib/UefiMemoryAllocationLib.inf

[Components]
  bootloader/LacikaBootManager/LacikaBootManager.inf
  bootloader/xnuloader/XnuLoader.inf
