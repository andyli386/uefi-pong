// SPDX-License-Identifier: BSD-2-Clause-Patent
// THOR: reusable early-display debug bars.
//
// The Android bootloader leaves the panel ON and scanout live at 0xB8000000.
// These helpers draw solid color bars at any row, usable from SEC, PEI, DXE
// and BDS — any code that can write to memory and flush cache.
//
// Usage:
//   #include <thorPkg/Include/ThorDebugBar.h>
//   ThorDebugBar (THOR_DEBUG_BAR_RED, 0);   // red bar at top
//   ThorDebugBar (THOR_DEBUG_BAR_BLUE, 1);  // blue bar below it
//
// Colors are RGB888. Bar 0 = rows 0-63, bar 1 = rows 64-127, etc.
// Each bar is 64 rows (256 pixels at 1440x3200) — wide and unmistakable.

#pragma once

#include <Base.h>
#include <Library/CacheMaintenanceLib.h>

#define THOR_DEBUG_FB_WIDTH   1440
#define THOR_DEBUG_FB_BASE    0xB8000000ULL
#define THOR_DEBUG_BAR_ROWS   64

// Distinct colors — high contrast against any background
#define THOR_DEBUG_BAR_RED     0xFF0000
#define THOR_DEBUG_BAR_GREEN   0x00FF00
#define THOR_DEBUG_BAR_BLUE    0x0000FF
#define THOR_DEBUG_BAR_YELLOW  0xFFFF00
#define THOR_DEBUG_BAR_MAGENTA 0xFF00FF
#define THOR_DEBUG_BAR_CYAN    0x00FFFF
#define THOR_DEBUG_BAR_WHITE   0xFFFFFF
#define THOR_DEBUG_BAR_ORANGE  0xFF8000

//
// Draw a solid color bar at the given slot (0 = top of screen).
// Slot N occupies rows [N*64, (N+1)*64). Safe to call from any privilege level
// after the MMU maps 0xB8000000 (write-through or device is fine).
//
STATIC
INLINE
VOID
ThorDebugBar (
  IN UINT32  Color,
  IN UINTN   Slot
  )
{
  volatile UINT32 *Frame = (volatile UINT32 *)(UINTN)THOR_DEBUG_FB_BASE;
  UINTN Start = Slot * THOR_DEBUG_BAR_ROWS * THOR_DEBUG_FB_WIDTH;
  UINTN Count = THOR_DEBUG_BAR_ROWS * THOR_DEBUG_FB_WIDTH;

  for (UINTN i = 0; i < Count; ++i) {
    Frame[Start + i] = Color;
  }

  WriteBackDataCacheRange (
    (VOID *)(UINTN)(THOR_DEBUG_FB_BASE + Start * 4),
    Count * 4
    );
}

//
// Draw a thin 4-row bar (for compact multi-stage tracing).
//
STATIC
INLINE
VOID
ThorDebugThinBar (
  IN UINT32  Color,
  IN UINTN   Row
  )
{
  volatile UINT32 *Frame = (volatile UINT32 *)(UINTN)THOR_DEBUG_FB_BASE;
  UINTN Start = Row * THOR_DEBUG_FB_WIDTH;
  UINTN Count = 4 * THOR_DEBUG_FB_WIDTH;

  for (UINTN i = 0; i < Count; ++i) {
    Frame[Start + i] = Color;
  }

  WriteBackDataCacheRange (
    (VOID *)(UINTN)(THOR_DEBUG_FB_BASE + Start * 4),
    Count * 4
    );
}
