// VeloSense Gen 1 (BSD-Moto v1.0): alert-state logic,
// identical to the rules in the 3D simulation.
// Per side: target present, distance (m) and closing
// speed (km/h, positive = approaching). Closing speed is
// the change in radar distance over time.

#pragma once
#include <math.h>

enum AlertLevel { ALERT_CLEAR, ALERT_WARNING, ALERT_CRITICAL };

struct Target {
  bool  present;
  float distM;
  float closingKmh;
};

const float CRIT_DIST_M   = 3.0f;  // critical if closer
const float CRIT_TTC_S    = 2.5f;  // critical if TTC below
const float LEAN_HOLD_DEG = 25.0f; // hold during strong lean
const float SHOCK_HOLD_G  = 1.8f;  // hold during road shocks

// Time to collision in s; INFINITY if not closing.
inline float ttcSeconds(const Target& t) {
  if (!t.present || t.closingKmh <= 0) return INFINITY;
  return t.distM / (t.closingKmh / 3.6f);
}

inline AlertLevel evaluate(const Target& L,
                           const Target& R) {
  if (!L.present && !R.present) return ALERT_CLEAR;
  float ttc = fminf(ttcSeconds(L), ttcSeconds(R));
  bool near = (L.present && L.distM < CRIT_DIST_M) ||
              (R.present && R.distM < CRIT_DIST_M);
  return (near || ttc < CRIT_TTC_S) ? ALERT_CRITICAL
                                    : ALERT_WARNING;
}

// IMU gate: during strong lean or a shock, keep the
// previous level instead of reacting to readings that
// may be the road surface.
inline AlertLevel gateWithImu(AlertLevel next,
                              AlertLevel prev,
                              float rollDeg, float accelG) {
  if (fabsf(rollDeg) > LEAN_HOLD_DEG ||
      accelG > SHOCK_HOLD_G) return prev;
  return next;
}
