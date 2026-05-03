#pragma once
struct Vec3 { float x, y, z; };
bool W2S(const float vm[16], const Vec3& w, float& sx, float& sy, int sw, int sh);