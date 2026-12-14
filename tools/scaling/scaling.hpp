#pragma once
#include <cstdint>
#include <algorithm>
class Scaling
{
private:
    /* data */
public:
    [[nodiscard]] static constexpr float raw2real_value(uint16_t value, float offset, float factor, float min, float max) noexcept{
        return std::clamp((static_cast<float>(value))*factor+(offset), min-0.1f, max+0.1f);
    };
    [[nodiscard]] static constexpr uint16_t real2raw_value(float value, uint16_t adc, float factor, float offset) noexcept{
        return static_cast<uint16_t>(((value-offset)/factor));
    };
};

