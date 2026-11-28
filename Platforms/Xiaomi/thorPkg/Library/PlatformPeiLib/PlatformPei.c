// SPDX-License-Identifier: BSD-2-Clause-Patent
// THOR: RED bar at PEI entry.
#include <thorPkg/Include/ThorDebugBar.h>

EFI_STATUS EFIAPI PlatformPeim (VOID)
{
  ThorDebugBar (THOR_DEBUG_BAR_RED, 0);
  return EFI_SUCCESS;
}
