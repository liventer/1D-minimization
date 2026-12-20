#pragma once
#include "opt/core.hpp"

namespace opt {
// Правила Армихо и немонотонного поиска используют общий цикл дробления шага.
// Каждое правило задаёт опорное значение, наклон и при необходимости квадратичную поправку.
struct Backtracking {
    static constexpr double c = 1e-4;
    Real alpha, reference, slope, coefficient = c;
    std::optional<Real> quadratic;

    explicit Backtracking(const State& s)
        : alpha(s.initial), reference(s.fx), slope(s.slope) {}

    static bool valid(const State& s) {
        return s.slope < 0 && s.initial > 0 && s.limit > 0;
    }

    void expand(const State& s) {
        if (s.k) alpha = min(s.limit, 2 * s.prev_step);
    }

    static Real curvature(const State& s) {
        if (s.curvature > 0 && finite(s.curvature)) return s.curvature;
        return -s.slope / s.initial;
    }

    // Для следующего окна сохраняем текущую оценку кривизны до взятия максимума.
    Real window(const State& s, Real& previous) {
        Real l = curvature(s);
        if (s.k > 0) {
            const Real last = l;
            if (s.k > 1) l = max(l, previous);
            previous = last;
            alpha = min(s.limit, -slope / l);
        }
        return l;
    }

    template<class Accept>
    Step search(Oracle& o, const State& s, Accept accept) const {
        const Real linear = coefficient * slope;
        for (Real t = alpha; t > 0; t *= 0.5) {
            const Real trial = s.trial(t);
            if (trial == s.x) break;
            const Real f = o.f(trial);
            const Real rhs = reference + t * (quadratic ? linear + *quadratic * t : linear);
            if (finite(f) && finite(rhs) && accept(f, rhs))
                return {true, t, f, std::nullopt};
        }
        return {};
    }
};
} // пространство имён opt
