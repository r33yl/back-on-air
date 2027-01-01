// Pure logic for split_screen_detail (config parsing, range validation, shadow target calculation).
// Kept header-only and free of Win32 dependencies so test/splitdetailtest.cpp can run on the host.
#pragma once

#include <cmath>
#include <cstring>

namespace splitdetail {

enum class Mode { kGame = 0, kFull = 1 };

constexpr float kSplitShadowMaxRange = 150.0f;
constexpr float kSplitShadowFade = 40.0f;

inline Mode ParseMode(const char* s) {
  if (!s || !*s) return Mode::kGame;
  if (!std::strcmp(s, "full") || !std::strcmp(s, "on") || !std::strcmp(s, "true") || !std::strcmp(s, "1") ||
      !std::strcmp(s, "single"))
    return Mode::kFull;
  return Mode::kGame;
}

inline const char* ModeName(Mode m) { return m == Mode::kFull ? "full" : "game"; }

inline bool InRange(float v, float lo, float hi) { return std::isfinite(v) && v >= lo && v <= hi; }

inline bool ValidCopyValue(float v) { return InRange(v, 0.01f, 100000.0f); }

struct LightRigValues {
  float placed_range;
  float placed_fade;
  float gen_range;
  float gen_fade;
  float single_shadow_range;
  float split_shadow_range;
  float split_shadow_fade;
};

// Validates that the active light rig's fields fall inside the game's authored parameter ranges before
// copying dynamic light ranges or updating the split-screen sun shadow.
inline bool ValidLightRig(const LightRigValues& r) {
  return InRange(r.placed_range, 100.0f, 1000.0f) && InRange(r.placed_fade, 10.0f, 100.0f) &&
         InRange(r.gen_range, 100.0f, 1000.0f) && InRange(r.gen_fade, 10.0f, 100.0f) &&
         InRange(r.single_shadow_range, 10.0f, 1000.0f) && InRange(r.split_shadow_range, 10.0f, 1000.0f) &&
         InRange(r.split_shadow_fade, 1.0f, 200.0f);
}

// Target split-screen sun shadow range and fadeout: reaches up to 150 m (never past the level's own
// single-player shadow range) and fades out over the last 40 m instead of across the entire reach.
inline void ComputeSplitShadow(float single_range, float* out_range, float* out_fade) {
  float range = single_range < kSplitShadowMaxRange ? single_range : kSplitShadowMaxRange;
  if (!(range > 0.0f)) range = kSplitShadowMaxRange;
  float fade = kSplitShadowFade < range ? kSplitShadowFade : range;
  if (out_range) *out_range = range;
  if (out_fade) *out_fade = fade;
}

}  // namespace splitdetail
