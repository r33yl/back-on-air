#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include "../src/splitdetail_core.h"

namespace {

int g_fail = 0;

void Check(bool cond, const char* msg) {
  if (!cond) {
    fprintf(stderr, "FAIL: %s\n", msg);
    ++g_fail;
  }
}

bool Near(float a, float b) { return std::fabs(a - b) < 1e-4f; }

}  // namespace

int main() {
  using namespace splitdetail;

  // Mode parsing
  Check(ParseMode(nullptr) == Mode::kGame, "null -> game");
  Check(ParseMode("") == Mode::kGame, "empty -> game");
  Check(ParseMode("game") == Mode::kGame, "game -> game");
  Check(ParseMode("off") == Mode::kGame, "off -> game");
  Check(ParseMode("0") == Mode::kGame, "0 -> game");
  Check(ParseMode("full") == Mode::kFull, "full -> full");
  Check(ParseMode("on") == Mode::kFull, "on -> full");
  Check(ParseMode("true") == Mode::kFull, "true -> full");
  Check(ParseMode("1") == Mode::kFull, "1 -> full");
  Check(ParseMode("single") == Mode::kFull, "single -> full");
  Check(std::strcmp(ModeName(Mode::kGame), "game") == 0, "ModeName game");
  Check(std::strcmp(ModeName(Mode::kFull), "full") == 0, "ModeName full");

  // Value range checks
  Check(ValidCopyValue(0.25f), "valid particle rate");
  Check(ValidCopyValue(1500.0f), "valid scenery distance");
  Check(!ValidCopyValue(0.0f), "0 rejected");
  Check(!ValidCopyValue(-10.0f), "negative rejected");
  Check(!ValidCopyValue(std::numeric_limits<float>::quiet_NaN()), "NaN rejected");
  Check(!ValidCopyValue(std::numeric_limits<float>::infinity()), "Inf rejected");

  // Light rig validation
  LightRigValues good = {500.0f, 20.0f, 500.0f, 20.0f, 300.0f, 60.0f, 60.0f};
  Check(ValidLightRig(good), "stock rig valid");

  LightRigValues bad_placed = good;
  bad_placed.placed_range = 50.0f;
  Check(!ValidLightRig(bad_placed), "out-of-range placed_range rejected");

  LightRigValues bad_fade = good;
  bad_fade.split_shadow_fade = 0.0f;
  Check(!ValidLightRig(bad_fade), "zero split_shadow_fade rejected");

  LightRigValues bad_nan = good;
  bad_nan.single_shadow_range = std::numeric_limits<float>::quiet_NaN();
  Check(!ValidLightRig(bad_nan), "NaN single_shadow_range rejected");

  // Split shadow range & fade calculation
  float r = 0.0f, f = 0.0f;
  ComputeSplitShadow(300.0f, &r, &f);
  Check(Near(r, 150.0f) && Near(f, 40.0f), "300m single -> 150m / 40m fade");

  ComputeSplitShadow(120.0f, &r, &f);
  Check(Near(r, 120.0f) && Near(f, 40.0f), "120m single -> capped at 120m / 40m fade");

  ComputeSplitShadow(25.0f, &r, &f);
  Check(Near(r, 25.0f) && Near(f, 25.0f), "25m single -> fade clamped to range");

  if (g_fail) return 1;
  printf("splitdetailtest: all checks passed\n");
  return 0;
}
