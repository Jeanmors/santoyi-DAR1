// Santoyi DAR — reel / tape-pack physics.
//
// Tape is wound on a hub as a tight spiral. Treating each wrap as a thin ring,
// the cross-sectional area of the pack equals (tape length x tape thickness):
//
//     pi * (R^2 - r_hub^2) = L * t     =>     R(L) = sqrt(r_hub^2 + L*t/pi)
//
// The tape moves past the heads at a constant linear speed v (held by the
// capstan), so each reel turns at angular velocity  omega = v / R.
// The supply pack shrinks (spins faster), the take-up pack grows (spins slower).
#pragma once

#include <cmath>

namespace santoyi
{

constexpr double kPi = 3.14159265358979323846;

struct ReelSpec
{
    const char* name;
    double flangeDiameterIn;   // reel flange (outer) diameter
    double hubDiameterIn;      // hub diameter the tape winds on
    double tapeLengthFt;       // full reel of tape
    double tapeThicknessIn;    // total tape thickness (base + oxide + backcoat)
    double tapeWidthIn;        // 2.0 for 2-inch multitrack

    double tapeLengthIn() const noexcept { return tapeLengthFt * 12.0; }
    double hubRadiusIn() const noexcept  { return hubDiameterIn * 0.5; }
};

// Assumed figures (labelled as assumptions, editable):
//  - total thickness 1.93 mil = 0.00193 in (published figure for a common 1.5-mil
//    "standard play" 2-inch mastering tape: 1.40 base + 0.50 oxide + 0.03 backcoat)
//  - 4.5 in hub diameter (NAB-type hub); checks out: 2500 ft packs to ~9.7 in
//    on a 10.5 in reel and 5000 ft packs to ~12.9 in on a 14 in reel.
inline ReelSpec reel14in5000ft()  { return { "14 in reel / 5000 ft",  14.0, 4.5, 5000.0, 0.00193, 2.0 }; }
inline ReelSpec reel10in2500ft()  { return { "10.5 in reel / 2500 ft", 10.5, 4.5, 2500.0, 0.00193, 2.0 }; }

// Radius (in) of a pack holding `tapeOnReelIn` inches of tape.
inline double packRadiusIn (const ReelSpec& s, double tapeOnReelIn) noexcept
{
    const double rh = s.hubRadiusIn();
    const double L  = tapeOnReelIn < 0.0 ? 0.0 : tapeOnReelIn;
    return std::sqrt (rh * rh + L * s.tapeThicknessIn / kPi);
}

// Angular velocity (rad/s) of a pack of radius r for linear tape speed v (in/s).
inline double angularVelocity (double linearIps, double radiusIn) noexcept
{
    return radiusIn > 0.0 ? linearIps / radiusIn : 0.0;
}

inline double radPerSecToRpm (double w) noexcept { return w * 60.0 / (2.0 * kPi); }

} // namespace santoyi
