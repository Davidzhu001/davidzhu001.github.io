#include <cstdio>
#include <cmath>

struct Vec3 { double x, y, z; };

Vec3 operator+(Vec3 a, Vec3 b) { return {a.x+b.x, a.y+b.y, a.z+b.z}; }
Vec3 operator-(Vec3 a, Vec3 b) { return {a.x-b.x, a.y-b.y, a.z-b.z}; }
Vec3 operator*(Vec3 a, double k) { return {a.x*k, a.y*k, a.z*k}; }
double dot(Vec3 a, Vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
Vec3 cross(Vec3 a, Vec3 b) {
    return { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x };
}
double length(Vec3 v) { return std::sqrt(dot(v, v)); }   // 注意：长度 = 自己和自己点积再开方

Vec3 normalize(Vec3 v) {
    double len = length(v);
    if (len < 1e-12) return {0, 0, 0};
    return v * (1.0 / len);
}

int main() {
    Vec3 deerA = {3, 1, 0};    // 鹿 A 的速度：偏东
    Vec3 deerB = {2, 2, 0};    // 鹿 B 的速度：东北

    double align = dot(normalize(deerA), normalize(deerB));
    std::printf("对齐程度 cos = %.3f\n", align);   // 越接近 1 跑得越齐

    Vec3 turn = cross(deerA, deerB);
    std::printf("叉积 z = %.1f\n", turn.z);        // 二维地面上看 z 分量：正负告诉你 B 在 A 的哪一侧

    Vec3 flee = Vec3{4, 0, 0} - Vec3{10, 0, 0};    // 鹿在 (4,0)，狼在 (10,0)：从狼指向鹿
    std::printf("逃跑方向 = (%.0f, %.0f, %.0f)，距离 = %.0f\n",
                flee.x, flee.y, flee.z, length(flee));
    return 0;
}
