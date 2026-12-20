#include "opt/core.hpp"

namespace opt {
namespace {

// Все правила проверяем вдоль одного и того же единичного направления спуска.
// Из исходных работ заимствуем только условия приёма шага.
enum class Rule {
    Weak, Strong, Relaxed, XuKong, Yu, ChenDu, Yuan17, Yuan20, DaiKou,
    HuangLiu, Bojari1, Bojari2, WeiWeak, WeiStrong, Window
};

struct Variant { Rule rule; const char* id; };
constexpr Variant variants[] = {
    {Rule::Weak, "WW"},          {Rule::Strong, "SW"},
    {Rule::Relaxed, "RSW"},      {Rule::XuKong, "XuKong"},
    {Rule::Yu, "Yu09"},          {Rule::ChenDu, "ChenDu"},
    {Rule::Yuan17, "Yuan17"},    {Rule::Yuan20, "Yuan20"},
    {Rule::DaiKou, "DaiKou"},    {Rule::HuangLiu, "HuangLiu"},
    {Rule::Bojari1, "Bojari1"},  {Rule::Bojari2, "Bojari2"},
    {Rule::WeiWeak, "WeiWW"},    {Rule::WeiStrong, "WeiSW"},
    {Rule::Window, "WindowWW"}
};

constexpr Real a = 1e-4, b = 0.9;
constexpr Real gamma_yu = 1e-8, delta_yuan = 1e-8, mu_wei = 1e-4;
constexpr Real relative_slack = 1e-6;

struct Bojari {
    Real sigma1, sigma2, sigma3, delta1, delta2;
};
constexpr Bojari profile1{0.05, 0.05, 0.85, 1e-3, 1e-7};
constexpr Bojari profile2{0.09, 0.01, 0.89, 1e-2, 1e-7};

// Вычисляем коэффициенты один раз для всех проб на текущей внешней итерации.
struct Conditions {
    Rule rule;
    Real base, slope, linear, lower, upper, slack, cap;
    bool two_sided = false;
    Bojari profile;

    Conditions(Rule r, const State& s) : rule(r), base(s.fx), slope(s.slope),
        profile(r == Rule::Bojari2 ? profile2 : profile1) {
        if (rule == Rule::ChenDu || rule == Rule::Bojari1 || rule == Rule::Bojari2)
            return;
        linear = a * slope;
        if (rule == Rule::XuKong) {
            const Real bound = 0.6 * min(-slope, s.g * s.g);
            lower = -bound;
            upper = bound;
            two_sided = true;
            return;
        }
        lower = b * slope;
        switch (rule) {
        case Rule::Strong:
        case Rule::WeiStrong:
            two_sided = true;
            upper = -lower;
            break;
        case Rule::Relaxed:
            two_sided = true;
            upper = -0.1 * slope;
            break;
        case Rule::Yuan17:
            cap = -0.00005 * slope;
            break;
        case Rule::DaiKou:
        case Rule::HuangLiu: {
            const Real k = Real(s.k) + 1;
            slack = 1 / (k * k);
            cap = relative_slack * abs(rule == Rule::DaiKou ? slope : s.fx);
            two_sided = rule == Rule::HuangLiu;
            upper = linear;
            break;
        }
        case Rule::Window:
            // В окне Хана и соавторов учитываем текущее значение и до шести предыдущих.
            for (std::size_t j = 1; j <= 6 && j < s.history.size(); ++j)
                base = max(base, s.history[s.history.size() - 1 - j]);
            break;
        default: break;
        }
    }

    // В правиле Bojari сохраняем экспоненту для последующей проверки кривизны.
    Real threshold(Real t, Real& h) const {
        switch (rule) {
        case Rule::Yu:
            return base + min(linear * t, -gamma_yu * t * t);
        case Rule::ChenDu:
            return base - a * t * t;
        case Rule::Yuan17:
            return base + t * (linear + min(cap, 0.5 * a * t));
        case Rule::Yuan20:
            return base + t * (linear + 0.5 * delta_yuan * a * t);
        case Rule::DaiKou:
        case Rule::HuangLiu:
            return base + min(cap, linear * t + slack);
        case Rule::Bojari1:
        case Rule::Bojari2: {
            const Real square = 0.5 * t * t;
            h = -exp(-square);
            const Real ts = t * slope;
            return base + profile.sigma1 * ts +
                min(profile.sigma2 * ts + profile.delta1 * square, profile.delta2 * h);
        }
        case Rule::WeiWeak:
        case Rule::WeiStrong:
            return base + t * (linear - 0.5 * mu_wei * t);
        default:
            return base + linear * t;
        }
    }

    // Возвращаем −1 для слишком короткого шага, 1 для слишком длинного и 0 для допустимого.
    int curvature(Real t, Real q, Real h) const {
        Real lo = lower, hi = upper;
        switch (rule) {
        case Rule::ChenDu:
            lo = -2 * b * t;
            break;
        case Rule::Yuan17:
            lo += min(cap, a * t);
            break;
        case Rule::Yuan20:
            lo += delta_yuan * a * t;
            break;
        case Rule::Bojari1:
        case Rule::Bojari2:
            lo = profile.sigma3 * slope +
                 min(profile.sigma2 * slope + profile.delta1 * t, -profile.delta2 * t * h);
            break;
        case Rule::WeiWeak:
        case Rule::WeiStrong: {
            const Real shift = mu_wei * t;
            lo -= shift;
            if (two_sided) hi -= shift;
            break;
        }
        default: break;
        }
        if (q < lo) return -1;
        return two_sided && q > hi ? 1 : 0;
    }
};

struct Bracket {
    Real left, right, f_left, f_right, q_left;
    bool bounded = false;

    // Строим параболу по значениям на концах отрезка и производной на левом конце.
    // Ограничиваем положение её минимума, чтобы пробы не скапливались у границ.
    Real quadratic() const {
        const Real w = right - left;
        const Real u = -q_left * w;
        const Real v = (f_right - f_left) + u;
        if (!finite(v) || !(v > 0) || !finite(u)) return midpoint(left, right);
        const Real r = (0.5 * u) / v;
        return lerp(left, right, max(0.1, min(0.9, r)));
    }
};

class Wolfe final : public LineSearch {
    Variant variant_;
public:
    explicit Wolfe(Variant v) : variant_(v) {}
    std::string name() const override { return variant_.id; }
    std::string family() const override { return "Wolfe"; }

    Step search(Oracle& o, const State& s) const override {
        if (!(s.slope < 0) || !(s.initial > 0) || !(s.limit >= s.initial))
            return {};
        const Conditions policy(variant_.rule, s);
        Bracket box{0, s.limit, s.fx, 0, s.slope};
        Real t = s.initial;
        for (int probe = 0; probe < 128; ++probe) {
            const Real x = s.trial(t);
            if (x == s.x || !finite(x)) return {};
            const Real f = o.f(x);
            Real h = 0;
            const Real bound = policy.threshold(t, h);
            int verdict = 1;
            Real q;
            if (finite(f) && finite(bound) && f <= bound) {
                const Real g = o.g(x);
                if (!finite(g)) return {};
                q = g * s.d;
                verdict = policy.curvature(t, q, h);
                if (verdict == 0) return {true, t, f, g};
            }
            if (verdict > 0) {
                box.right = t;
                box.f_right = f;
                box.bounded = true;
            } else {
                box.left = t;
                box.f_left = f;
                box.q_left = q;
            }
            if (!box.bounded) {
                // Даже на границе допустимого отрезка шаг должен удовлетворять условию кривизны.
                if (t >= s.limit) return {};
                t = min(s.limit, 2 * t);
            } else {
                t = variant_.rule == Rule::DaiKou
                    ? box.quadratic() : midpoint(box.left, box.right);
                if (!(box.left < t && t < box.right)) return {};
            }
        }
        return {};
    }
};
} // безымянное пространство имён

std::vector<std::unique_ptr<LineSearch>> wolfe_methods() {
    std::vector<std::unique_ptr<LineSearch>> out;
    for (const auto& v : variants) out.push_back(std::make_unique<Wolfe>(v));
    return out;
}
} // пространство имён opt
