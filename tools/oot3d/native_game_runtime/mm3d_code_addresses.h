#pragma once

#include <array>
#include <cstdint>
#include <utility>

namespace Oot3dNativeGame {

// Majora's Mask 3D with Project Restoration (1.5.9, for v1.1) is a relinked
// code.bin: its functions sit at other addresses than in the original v1.1.
// The runtime names them by their v1.1 address and asks here for the one of the
// game that is running.
inline bool gMm3dRestoration = false;

constexpr uint32_t Mm3dRestorationAddress(uint32_t v11) {
  constexpr std::array<std::pair<uint32_t, uint32_t>, 15> kMoved{{
      {0x0011232CU, 0x00112358U}, {0x001205E0U, 0x00120608U}, {0x00122FE8U, 0x00123010U},
      {0x001267E8U, 0x00126810U}, {0x00131810U, 0x00131838U}, {0x00141D44U, 0x00141D88U},
      {0x0014F550U, 0x0014F698U}, {0x001DF798U, 0x001DF9A8U}, {0x001F3F5CU, 0x001F416CU},
      {0x001F4FB0U, 0x001F51C0U}, {0x001F55CCU, 0x001F57DCU}, {0x0022053CU, 0x0022074CU},
      {0x005E9254U, 0x005E90E4U}, {0x005E9504U, 0x005E9394U}, {0x005EAD48U, 0x005EABD8U},
  }};
  for (const auto& [from, to] : kMoved) {
    if (from == v11) return to;
  }
  return 0U;  // not known there: a hook at 0 never runs
}

inline uint32_t Mm3dCodeAddress(uint32_t v11) {
  return gMm3dRestoration ? Mm3dRestorationAddress(v11) : v11;
}

// .data and .bss are where they were, but for a part of .bss 8 bytes lower.
inline uint32_t Mm3dDataAddress(uint32_t v11) {
  return gMm3dRestoration && v11 >= 0x006B1E48U && v11 <= 0x006F8180U ? v11 - 8U : v11;
}

}  // namespace Oot3dNativeGame
