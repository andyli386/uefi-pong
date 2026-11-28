##
# SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  PLATFORM_NAME                  = thor
  PLATFORM_GUID                  = C3A75F42-E18B-4D29-9A5D-7E4F3B1C6D02
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/thorPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = thorPkg/thor.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0
  USE_PHYSICAL_TIMER             = 0

!include thorPkg/Include/MinimalCommon.dsc.inc

[BuildOptions]
  *_CLANGPDB_AARCH64_CC_FLAGS = -march=armv9-a+crypto+rcpc

[PcdsFixedAtBuild]
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x80000000
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0xA760D000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000
  gArmPlatformTokenSpaceGuid.PcdCoreCount|8
  gArmPlatformTokenSpaceGuid.PcdClusterCount|3
  gArmTokenSpaceGuid.PcdGicDistributorBase|0x17100000
  gArmTokenSpaceGuid.PcdGicRedistributorsBase|0x17180000
  gArmTokenSpaceGuid.PcdArmArchTimerFreqInHz|19200000
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"Xiaomi"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"12S Ultra"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"thor"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"2203121C"
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|1440
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|3200
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32
  gQcomPkgTokenSpaceGuid.PcdPlatformType|"LA"

[LibraryClasses]
  # UniXNU boot manager core
  UniXNULib|UniXNUPkg/Library/UniXNULib/UniXNULib.inf
  # THOR memory map
  MemoryMapLib|thorPkg/Library/MemoryMapLib/MemoryMapLib.inf
  # THOR early display marks
  PlatformPeiLib|thorPkg/Library/PlatformPeiLib/PlatformPeiLib.inf

[Components]
  thorPkg/Drivers/ThorDxeMarker/ThorDxeMarker.inf
  UniXNUPkg/Application/UniXNU/UniXNU.inf
  UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  DarwinBootPkg/Driver/DarwinBoot.inf
