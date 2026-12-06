#include "radio_wheel.h"

#include <cassert>
#include <cmath>

int main() {
    improved_radio::RadioWheel wheel;

    assert(!wheel.OnHornTap(1000));
    assert(wheel.OnHornTap(1200));
    assert(wheel.State() == improved_radio::WheelState::Opening);
    assert(std::fabs(wheel.RequestedTimeScale() - 0.25f) < 0.001f);

    wheel.Update(200.0f);
    assert(wheel.State() == improved_radio::WheelState::Open);

    const int stationCount = 12;
    assert(wheel.SelectStation({0.0f, -1.0f}, stationCount) == 0);
    assert(wheel.SelectStation({1.0f, 0.0f}, stationCount) == 3);
    assert(wheel.SelectStation({0.0f, 1.0f}, stationCount) == 6);
    assert(wheel.SelectStation({-1.0f, 0.0f}, stationCount) == 9);
    assert(wheel.SelectStation({0.0f, 0.0f}, stationCount) == -1);

    wheel.Close();
    wheel.Update(200.0f);
    assert(wheel.State() == improved_radio::WheelState::Closed);
    assert(std::fabs(wheel.RequestedTimeScale() - 1.0f) < 0.001f);
    return 0;
}
