#include "fast/backends/window_placement.h"

#include <source_location>
#include <stdexcept>
#include <string>

int main() {
    const auto check = [](int32_t x, int32_t y, int32_t width, const Fast::WindowPlacementRect& usable,
                          int32_t expectedX, int32_t expectedY,
                          std::source_location where = std::source_location::current()) {
        Fast::KeepTitleBarReachable(x, y, width, 31, usable);
        if (x != expectedX || y != expectedY) {
            throw std::runtime_error("window placement regression at line " + std::to_string(where.line()) +
                                     ": " + std::to_string(x) + "," + std::to_string(y));
        }
    };
    const Fast::WindowPlacementRect screen{0, 0, 1920, 1040};
    check(0, 0, 1920, screen, 0, 31);         // as large as the screen (issue #20)
    check(0, 0, 1280, screen, 0, 31);         // made smaller afterwards: still movable
    check(100, 100, 1280, screen, 100, 100);  // already fine: not moved
    check(-300, 200, 1280, screen, -300, 200);
    check(-5000, 200, 1280, screen, -1160, 200);
    check(5000, 5000, 1280, screen, 1800, 1040);
    const Fast::WindowPlacementRect left{-2560, -200, 2560, 1400};  // a second display
    check(-2560, -200, 2560, left, -2560, -169);
    check(40, 50, 1280, {}, 40, 50);  // no display information
    return 0;
}
