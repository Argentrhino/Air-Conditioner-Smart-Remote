#pragma once
#include <cstdint>
enum class VerticalSwingPos : uint8_t {
    Off = 0,
    P1, //Ahead
    P2,
    P3,
    P4,
    P5, //Down
    Auto,
    Count
};
enum class HorizontalSwingPos : uint8_t {
    Off=0,
    MaxLeft,
    Left,
    Centre,
    Right,
    MaxRight,
    Diverge,
    Converge,
    Auto,
    Count
};




inline const char* VerticalSwingText(VerticalSwingPos pos) {
    switch (pos) {
        case VerticalSwingPos::Off: return "Off";
        case VerticalSwingPos::P1: return "1 (Ahead)";
        case VerticalSwingPos::P2: return "2";
        case VerticalSwingPos::P3: return "3";
        case VerticalSwingPos::P4: return "4";
        case VerticalSwingPos::P5: return "5 (Down)";
        case VerticalSwingPos::Auto: return "Auto";
        default: return "Off";
    }
}
inline const char* HorizontalSwingText(HorizontalSwingPos pos) {
    switch (pos) {
        case HorizontalSwingPos::Off: return "Off";
        case HorizontalSwingPos::MaxLeft: return "Max Left";
        case HorizontalSwingPos::Left: return "Left";
        case HorizontalSwingPos::Centre: return "Centre";
        case HorizontalSwingPos::Right: return "Right";
        case HorizontalSwingPos::MaxRight: return "Max Right";
        case HorizontalSwingPos::Diverge: return "Diverge";
        case HorizontalSwingPos::Converge: return "Converge";
        case HorizontalSwingPos::Auto: return "Auto";
        default: return "Off";
    }
}



inline VerticalSwingPos cycleVerticalSwing(VerticalSwingPos current) {
    constexpr uint8_t count = static_cast<uint8_t>(VerticalSwingPos::Count);
    uint8_t next = static_cast<uint8_t>((static_cast<uint8_t>(current) + 1U) % count);
    return static_cast<VerticalSwingPos>(next);
}
inline HorizontalSwingPos cycleHorizontalSwing(HorizontalSwingPos current) {
    constexpr uint8_t count = static_cast<uint8_t>(HorizontalSwingPos::Count);
    uint8_t next = static_cast<uint8_t>((static_cast<uint8_t>(current) + 1U) % count);
    return static_cast<HorizontalSwingPos>(next);
}
