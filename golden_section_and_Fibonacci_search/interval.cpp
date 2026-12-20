#include "opt/core.hpp"

namespace opt {
namespace {

// Координату нового узла вычисляем по границам текущего отрезка.
// Отражение сохранённого узла усилило бы накопленную погрешность.
struct GoldenSchedule {
    static constexpr auto label = "Golden";
    Real fraction = (sqrt(5.0) - 1.0) * 0.5;

    GoldenSchedule(Real, Real) {}
    bool advance() const { return true; }
};

struct FibonacciSchedule {
    static constexpr auto label = "Fibonacci";
    Real fraction = 0.5;
    std::vector<Real> ratios;

    FibonacciSchedule(Real radius, Real eps) {
        // При F₀ = F₁ = 1 начальный радиус равен L₀/F₂. Умножаем его на
        // отношения соседних чисел Фибоначчи, чтобы не вычислять большие числа и L₀/ε.
        while (radius > eps) {
            fraction = 1.0 / (1.0 + fraction);
            ratios.push_back(fraction);
            radius *= fraction;
        }
    }

    bool advance() {
        ratios.pop_back();
        // При доле 1/2 узлы совпали бы. Из-за округления число сокращений
        // известно лишь приближённо, поэтому проверяем и фактический радиус.
        if (ratios.empty()) return false;
        fraction = ratios.back();
        return true;
    }
};

template<class Schedule>
class IntervalSearch final : public Minimizer {
public:
    std::string name() const override { return Schedule::label; }
    std::string family() const override { return name(); }

    std::string solve(Oracle& o, Real a, Real b, Real /* старт не нужен */, Real eps) const override {
        if (!finite(a) || !finite(b) || !finite(eps) || a > b || eps <= 0.0)
            return "invalid_input";

        const auto report = [&]() {
            const Real center = midpoint(a, b);
            o.record(center, a, b);
            return max(center - a, b - center);
        };
        const Real radius = report();
        if (radius <= eps) return "radius";
        Schedule schedule(radius, eps);
        Real x = lerp(b, a, schedule.fraction);
        Real y = lerp(a, b, schedule.fraction);
        if (!(a < x && x < y && y < b)) return "resolution";
        Real fx = o.f(x);
        Real fy = o.f(y);

        for (;;) {
            if (!finite(fx) || !finite(fy)) return "nonfinite";
            // При строгой унимодальности и точном равенстве допустим любой из двух отрезков.
            // Регистрируем совпадения для проверки возможной потери минимума при округлении.
            if (fx == fy) o.tie();
            const bool keep_left = fx <= fy;
            if (keep_left) b = y;
            else a = x;

            if (report() <= eps) return "radius";
            if (!schedule.advance()) return "horizon";
            if (keep_left) {
                y = x;
                fy = fx;
                x = lerp(b, a, schedule.fraction);
                if (!(a < x && x < y)) return "resolution";
                fx = o.f(x);
            } else {
                x = y;
                fx = fy;
                y = lerp(a, b, schedule.fraction);
                if (!(x < y && y < b)) return "resolution";
                fy = o.f(y);
            }
        }
    }
};

} // безымянное пространство имён

std::vector<std::unique_ptr<Minimizer>> interval_methods() {
    std::vector<std::unique_ptr<Minimizer>> result;
    result.push_back(std::make_unique<IntervalSearch<GoldenSchedule>>());
    result.push_back(std::make_unique<IntervalSearch<FibonacciSchedule>>());
    return result;
}

} // пространство имён opt
