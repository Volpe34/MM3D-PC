#pragma once

#include <algorithm>
#include <cstdint>

namespace Fast {

struct WindowPlacementRect {
    int32_t X = 0;
    int32_t Y = 0;
    int32_t Width = 0;
    int32_t Height = 0;
};

// Moves a decorated window (position of its client area, as SDL reports it) so
// its title bar can be grabbed: below the top of the display's usable area,
// with part of it inside the display. A window as large as the display kept
// the title bar above the screen's edge, where nothing could move it.
inline void KeepTitleBarReachable(int32_t& x, int32_t& y, int32_t width, int32_t titleBarHeight,
                                  const WindowPlacementRect& usable) {
    constexpr int32_t kGrabbable = 120;
    if (usable.Width <= 0 || usable.Height <= 0) {
        return;
    }
    const int32_t grab = std::min({kGrabbable, std::max(width, 1), usable.Width});
    x = std::clamp(x, usable.X - std::max(width, 1) + grab, usable.X + usable.Width - grab);
    const int32_t top = usable.Y + std::max(titleBarHeight, 0);
    y = std::clamp(y, top, std::max(top, usable.Y + usable.Height));
}

} // namespace Fast
