#pragma once
#include <cstdint>

namespace improved_radio {
enum class WheelState : std::uint8_t { Closed, Opening, Open, Closing };
struct Vec2 { float x{0.0f}; float y{0.0f}; };

struct WheelConfig {
    float doubleTapWindowMs{280.0f};
    float innerDeadZone{0.18f};
    float animationDurationMs{170.0f};
    float openTimeScale{0.25f};
};

class RadioWheel final {
public:
    explicit RadioWheel(WheelConfig config = {});
    bool OnHornTap(std::uint64_t timestampMs);
    void Open();
    void Close();
    void Cancel();
    int SelectStation(Vec2 pointer, int stationCount) const;
    float Update(float deltaMs);
    WheelState State() const noexcept { return state_; }
    bool IsVisible() const noexcept { return state_ != WheelState::Closed; }
    float AnimationProgress() const noexcept { return animation_; }
    float RequestedTimeScale() const noexcept;
private:
    WheelConfig config_;
    WheelState state_{WheelState::Closed};
    std::uint64_t lastHornTapMs_{0};
    bool hasPreviousTap_{false};
    float animation_{0.0f};
};
} // namespace improved_radio
