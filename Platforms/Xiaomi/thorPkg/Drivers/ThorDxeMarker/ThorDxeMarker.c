// SPDX-License-Identifier: BSD-2-Clause-Patent
// Minimal DXE driver: draws a YELLOW bar immediately when dispatched.
// If this bar appears, the DXE core is working.
#include <PiDxe.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/CacheMaintenanceLib.h>

#define FB_WIDTH  1440
#define FB_BASE   0xB8000000ULL

EFI_STATUS EFIAPI ThorDxeMarkerEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  volatile UINT32 *Frame = (volatile UINT32 *)(UINTN)FB_BASE;
  for (UINTN i = 0; i < FB_WIDTH * 64; ++i) {
    Frame[128 * FB_WIDTH + i] = 0xFFFF00;  /* YELLOW, rows 128-191 */
  }
  WriteBackDataCacheRange ((VOID *)(UINTN)(FB_BASE + 128 * FB_WIDTH * 4),
                           FB_WIDTH * 64 * 4);
  return EFI_SUCCESS;
}
