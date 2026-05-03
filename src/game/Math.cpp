#include "Math.hpp"

bool W2S(const float vm[16], const Vec3& w, float& sx, float& sy, int sw, int sh) {
    float clipW = vm[12]*w.x + vm[13]*w.y + vm[14]*w.z + vm[15];
    if (clipW < 0.1f) return false;
    float clipX = vm[0]*w.x + vm[1]*w.y + vm[2]*w.z + vm[3];
    float clipY = vm[4]*w.x + vm[5]*w.y + vm[6]*w.z + vm[7];
    sx = (sw / 2.0f) * (clipX / clipW + 1.0f);
    sy = (sh / 2.0f) * (1.0f - clipY / clipW);
    return true;
}