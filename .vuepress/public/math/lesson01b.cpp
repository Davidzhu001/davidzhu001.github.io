// 01B：3D 向量迁移复习 · 完整演示程序（Vec3 对照 Vec2）
// 编译：g++ -std=c++17 -O2 -o lesson01b lesson01b.cpp && ./lesson01b
#include <cstdio>
#include <cmath>
#include <optional>
#include <cassert>

struct Vec3 { double x, y, z; };

Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 operator*(Vec3 a, double k) { return {a.x * k, a.y * k, a.z * k}; }

double length(Vec3 v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
double dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

Vec3 cross(Vec3 a, Vec3 b) {
    return { a.y * b.z - a.z * b.y,
             a.z * b.x - a.x * b.z,
             a.x * b.y - a.y * b.x };
}

std::optional<Vec3> normalize(Vec3 v) {
    double len = length(v);
    if (len < 1e-12) return std::nullopt;    // 零向量没有方向，和 2D 同一条规矩
    return v * (1.0 / len);
}

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }
static bool near3(Vec3 a, Vec3 b) { return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z); }

int main() {
    // 点与位移：Q=(1,3,0) 在地板，P=(1,3,2) 在正上方
    Vec3 Q{1, 3, 0}, P{1, 3, 2};
    Vec3 d = P - Q;
    std::printf("P - Q = (%.1f, %.1f, %.1f)  (只有 z 变了)\n", d.x, d.y, d.z);

    // 长度两层算：先地板 √10，再配高度 2 得 √14
    Vec3 b{1, 3, 2};
    double flat = std::sqrt(b.x * b.x + b.y * b.y);
    std::printf("floor part = %.4f (sqrt(10)), |b| = %.4f (sqrt(14) = %.4f)\n",
                flat, length(b), std::sqrt(14.0));

    auto nb = normalize(b);
    std::printf("normalize(1,3,2) = (%.3f, %.3f, %.3f), length = %.4f\n",
                nb->x, nb->y, nb->z, length(*nb));

    // 叉积：交换输入，法线掉头；平行输入，得到零向量
    Vec3 a{2, 1, 0}, bb{1, 2, 0};
    Vec3 n1 = cross(a, bb), n2 = cross(bb, a), n3 = cross({1, 1, 0}, {2, 2, 0});
    std::printf("a x b = (%.1f, %.1f, %.1f)\n", n1.x, n1.y, n1.z);
    std::printf("b x a = (%.1f, %.1f, %.1f)\n", n2.x, n2.y, n2.z);
    std::printf("(1,1,0) x (2,2,0) = (%.1f, %.1f, %.1f)  (平行 -> 零向量)\n", n3.x, n3.y, n3.z);

    // 验收断言
    assert(near3(P - Q, {0, 0, 2}));
    assert(near(length(b), std::sqrt(14.0)));
    assert(nb && near(length(*nb), 1.0));
    assert(!normalize({0, 0, 0}).has_value());
    assert(near3(n1, {0, 0, 3}));
    assert(near3(n2, {0, 0, -3}));
    assert(near3(n3, {0, 0, 0}));
    // a=(4,1,0), b 从 (1,3,0) 换成 (1,3,2)：只有和的 z 分量变
    assert(near3(Vec3{4,1,0} + Vec3{1,3,0}, {5, 4, 0}));
    assert(near3(Vec3{4,1,0} + Vec3{1,3,2}, {5, 4, 2}));
    std::printf("ALL CHECKS PASSED\n");
    return 0;
}
