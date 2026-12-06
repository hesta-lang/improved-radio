#include "radio_wheel.h"
#include <algorithm>
#include <cmath>

namespace improved_radio {
namespace { constexpr float kPi = 3.14159265358979323846f; }

RadioWheel::RadioWheel(WheelConfig config) : config_(config) {}

bool RadioWheel::OnHornTap(std::uint64_t timestampMs) {
    if (hasPreviousTap_ && timestampMs >= lastHornTapMs_ &&
        static_cast<float>(timestampMs - lastHornTapMs_) <= config_.doubleTapWindowMs) {
        hasPreviousTap_ = false;
        if (state_ == WheelState::Closed || state_ == WheelState::Closing) Open();
        else Close();
        return true;
    }
    lastHornTapMs_ = timestampMs;
    hasPreviousTap_ = true;
    return false;
}

void RadioWheel::Open() {
    if (state_ == WheelState::Open || state_ == WheelState::Opening) return;
    state_ = WheelState::Opening;
}
void RadioWheel::Close() {
    if (state_ == WheelState::Closed || state_ == WheelState::Closing) return;
    state_ = WheelState::Closing;
}
void RadioWheel::Cancel() { Close(); }

int RadioWheel::SelectStation(Vec2 pointer, int stationCount) const {
    if (stationCount <= 0) return -1;
    const float radiusSquared = pointer.x * pointer.x + pointer.y * pointer.y;
    if (radiusSquared < config_.innerDeadZone * config_.innerDeadZone) return -1;
    float angle = std::atan2(pointer.x, -pointer.y);
    if (angle < 0.0f) angle += 2.0f * kPi;
    const float segment = (2.0f * kPi) / static_cast<float>(stationCount);
    const int index = static_cast<int>(std::floor((angle + segment * 0.5f) / segment));
    return index % stationCount;
}

float RadioWheel::Update(float deltaMs) {
    if (config_.animationDurationMs <= 0.0f) {
        animation_ = (state_ == WheelState::Closing || state_ == WheelState::Closed) ? 0.0f : 1.0f;
    } else {
        const float step = std::max(0.0f, deltaMs) / config_.animationDurationMs;
        if (state_ == WheelState::Opening) {
            animation_ = std::min(1.0f, animation_ + step);
            if (animation_ >= 1.0f) state_ = WheelState::Open;
        } else if (state_ == WheelState::Closing) {
            animation_ = std::max(0.0f, animation_ - step);
            if (animation_ <= 0.0f) state_ = WheelState::Closed;
        }
    }
    return animation_;
}

float RadioWheel::RequestedTimeScale() const noexcept {
    return IsVisible() ? config_.openTimeScale : 1.0f;
}
} // namespace improved_radio
