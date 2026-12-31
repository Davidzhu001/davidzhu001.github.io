// 01A：2D 向量主课 · 完整演示程序（Vec2）
// 编译：g++ -std=c++17 -O2 -o lesson01a lesson01a.cpp && ./lesson01a
#include <cstdio>
#include <cmath>
#include <optional>
#include <cassert>

struct Vec2 { double x, y; };

Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
Vec2 operator*(Vec2 a, double k) { return {a.x * k, a.y * k}; }

double length(Vec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }
double dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
double cross2d(Vec2 a, Vec2 b) { return a.x * b.y - a.y * b.x; }  // 二维有向面积（标量，不是向量）

// 零向量没有方向：用 optional 明说「没有结果」，不伪装成某个数
std::optional<Vec2> normalize(Vec2 v) {
    double len = length(v);
    if (len < 1e-12) return std::nullopt;
    return v * (1.0 / len);
}

// 夹角（度数）：任一向量是零向量时无定义，返回 nullopt
std::optional<double> angle_deg(Vec2 a, Vec2 b) {
    auto ua = normalize(a), ub = normalize(b);
    if (!ua || !ub) return std::nullopt;
    double c = dot(*ua, *ub);
    if (c > 1.0) c = 1.0;          // 浮点误差可能让 cos 略超 [-1, 1]，先夹住再 acos
    if (c < -1.0) c = -1.0;
    return std::acos(c) * 180.0 / M_PI;
}

// 投影：第 1 课推导题的成果 —— proj = (v·u)/(u·u) * u（u 必须非零）
Vec2 project(Vec2 v, Vec2 u) { return u * (dot(v, u) / dot(u, u)); }

// NPC 视野：直接比 cos，不算角度（更快）；目标与 NPC 重合时按游戏规则算「看得见」
bool can_see(Vec2 facing, Vec2 to_target, double half_angle_deg) {
    if (length(to_target) < 1e-12) return true;    // 贴脸：游戏规则，不是数学结论
    auto f = normalize(facing), t = normalize(to_target);
    if (!f || !t) return false;                    // 朝向本身无效（facing 为零向量）时保守处理
    return dot(*f, *t) > std::cos(half_angle_deg * M_PI / 180.0);
}

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }
static bool near2(Vec2 a, Vec2 b) { return near(a.x, b.x) && near(a.y, b.y); }

int main() {
    Vec2 B{4, 1}, C{5, 4};
    Vec2 b = C - B;                                   // 减法：终点 − 起点
    std::printf("C - B = (%.1f, %.1f)\n", b.x, b.y);
    std::printf("|b| = %.4f  (sqrt(10) = %.4f)\n", length(b), std::sqrt(10.0));
    std::printf("0.5b = (%.1f, %.1f), 2b = (%.1f, %.1f), -b = (%.1f, %.1f)\n",
                (b * 0.5).x, (b * 0.5).y, (b * 2).x, (b * 2).y, (b * -1).x, (b * -1).y);
    auto nb = normalize(b);
    std::printf("normalize(b) = (%.4f, %.4f), length = %.4f\n", nb->x, nb->y, length(*nb));
    std::printf("cross2d((2,1),(1,2)) = %.1f  (>0: b 在 a 左侧)\n", cross2d({2, 1}, {1, 2}));
    auto ang = angle_deg({1, 0}, {0, 1});
    std::printf("angle((1,0),(0,1)) = %.1f deg\n", *ang);
    std::printf("angle((0,0),(1,0)) has value? %s  (无定义，不是 90)\n",
                angle_deg({0, 0}, {1, 0}).has_value() ? "yes" : "no");
    Vec2 p = project({3, 4}, {1, 1});
    std::printf("project((3,4) onto (1,1)) = (%.1f, %.1f)\n", p.x, p.y);
    std::printf("can_see(facing=(1,0), target dir=(2.5,0.6), half=30) = %s\n",
                can_see({1, 0}, {2.5, 0.6}, 30) ? "true" : "false");

    // 验收断言（练习题的参考答案也过同一套）
    assert(near2(C - B, {1, 3}));
    assert(near(length(b), std::sqrt(10.0)));
    assert(near2(b * 0.5, {0.5, 1.5}));
    assert(nb && near(length(*nb), 1.0));
    assert(!normalize({0, 0}).has_value());
    assert(!angle_deg({0, 0}, {1, 0}).has_value());
    assert(ang && near(*ang, 90.0));
    assert(near2(project({3, 4}, {1, 1}), {3.5, 3.5}));
    assert(near(cross2d({2, 1}, {1, 2}), 3.0));
    std::printf("ALL CHECKS PASSED\n");
    return 0;
}
