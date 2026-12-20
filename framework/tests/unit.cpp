#include "opt/core.hpp"

#include <iostream>
#include <limits>
#include <set>

namespace {
using namespace opt;

void require(bool passed, const std::string& context) {
    if (!passed) throw std::runtime_error(context);
}

Problem quadratic() {
    return {"unit", "test", 0.0, 5.0,
            [](Real x) { const Real t = x - 0.25; return t * t; },
            [](Real x) { return 2 * (x - 0.25); },
            {{0.25, 0.25}}, 0.0, {}, true};
}

void accounting() {
    const Problem p = quadratic();
    Meter m(8);
    Oracle o(p, m);
    {
        Tracking guard(m);
        const Real f = o.f(1.25);
        const Real g = o.g(1.25);
        const Real ratio = g / f;
        const Real root = opt::sqrt(ratio);
        require(root > 1, "elementary operation result");
        require(m.total() == 7 && m.left == 1, "operation accounting");
        require(m.objective.add == 1 && m.objective.mul == 1 &&
                m.derivative.add == 1 && m.derivative.mul == 1, "oracle categories");
        require(m.algorithm.div == 1 && m.algorithm.elem == 1 && m.algorithm.cmp == 1,
                "algorithm categories");
        require(o.nf() == 1 && o.ng() == 1 && o.trials.size() == 2, "oracle calls");
        bool stopped = false;
        try { (void)o.f(0.5); } catch (const BudgetExceeded&) { stopped = true; }
        require(stopped && m.left == 0 && m.total() == 8, "hard operation limit");
        require(m.current == &m.algorithm, "cost category restored after exception");
    }
    require(active == nullptr, "tracking scope");
    bool rejected = false;
    try { (void)o.f(-0.1); } catch (const std::domain_error&) { rejected = true; }
    require(rejected, "out-of-domain trial");
}

void intervals() {
    const auto methods = interval_methods();
    require(methods.size() == 2, "both interval methods required");
    for (const auto& method : methods) {
        const std::string id = method->name();
        const bool golden = id == "Golden";
        require(golden || id == "Fibonacci", "unexpected interval method");
        const auto execute = [&](const Problem& p, double a, double b, double eps,
                                 const char* status, auto verify) {
            Meter m(100000);
            Oracle o(p, m);
            std::string actual;
            {
                Tracking guard(m);
                actual = method->solve(o, a, b, a, eps);
            }
            require(actual == status, id + " status " + actual + " expected " + status);
            verify(o, m);
        };
        const auto none = [](const Oracle& o, const Meter&) {
            require(o.nf() == 0 && o.ng() == 0, "unexpected function call");
        };
        const auto p = quadratic();
        execute(p, 0, 5, 1, "radius", [&](const Oracle& o, const Meter& m) {
            require(o.nf() == 3 && o.ng() == 0 && o.path.size() == 3, id + " reuse");
            require(m.objective.total() == 6 && m.total() == (golden ? 54 : 60),
                    id + " worked-example cost " + std::to_string(m.total()));
            const double expected = golden ? 2.5 * (3 - std::sqrt(5.0)) : 2;
            require(std::abs(o.path.back().b - expected) < 1e-14, id + " bracket");
        });
        for (const double eps : {1e-3, 1e-7, 1e-12}) {
            execute(p, 0, 5, eps, "radius", [&](const Oracle& o, const Meter&) {
                require(o.nf() == o.path.size() && o.ng() == 0, id + " call count");
                double lo = 0, hi = 5;
                for (std::size_t k = 0; k < o.path.size(); ++k) {
                    const Point& z = o.path[k];
                    require(lo <= z.a && z.a <= 0.25 && 0.25 <= z.b && z.b <= hi,
                            id + " nested brackets preserve the minimum");
                    if (k) {
                        require(z.a > lo || z.b < hi, id + " contraction");
                        require(z.nf == k + 1, id + " one fresh call per contraction");
                    }
                    require(z.x == std::midpoint(z.a, z.b), id + " reported midpoint");
                    lo = z.a;
                    hi = z.b;
                }
                require(std::abs(o.path.back().x - 0.25) <= eps, id + " accuracy");
                std::set<double> seen;
                for (const auto& t : o.trials)
                    require(seen.insert(t.x).second, id + " evaluated a point twice");
            });
        }
        execute(p, 0, 5, 2.5, "radius", none);
        execute(p, 1, 1, 0.1, "radius", none);
        execute(p, 1, 0, 0.1, "invalid_input", none);
        execute(p, 0, 5, 0, "invalid_input", none);
        execute(p, 0, 5, std::numeric_limits<double>::quiet_NaN(), "invalid_input", none);
        execute(p, 1, std::nextafter(1.0, 2.0), 1e-30, "resolution", none);
        auto flat = p;
        flat.f = [](Real) { return Real(1); };
        execute(flat, 0, 5, 1, "radius", [](const Oracle& o, const Meter&) {
            require(o.ties() == 2 && o.path.back().a == 0, "ties logged, left branch");
        });
        auto bad = p;
        bad.f = [](Real) { return Real(std::numeric_limits<double>::infinity()); };
        execute(bad, 0, 5, 1, "nonfinite", [](const Oracle& o, const Meter&) {
            require(o.path.size() == 1, "invalid observations must not narrow bracket");
        });
    }
}

State ray(double x, double initial, int k = 0) {
    State s;
    s.x = x;
    s.fx = x * x;
    s.g = 2 * x;
    s.d = x > 0 ? -1 : 1;
    s.slope = s.g * s.d;
    s.endpoint = x > 0 ? -5 : 5;
    s.limit = std::abs(s.endpoint.value() - x);
    s.initial = initial;
    s.k = k;
    s.history.push_back(s.fx);
    return s;
}

void acceptance() {
    const Problem p{"unit", "test", -5, 5, [](Real x) { return x * x; },
                    [](Real x) { return 2 * x; }, {{0, 0}}, 0, {}, true};
    const auto check_family = [](const auto& rules, const std::string& family, std::size_t count) {
        std::set<std::string> names;
        for (const auto& rule : rules)
            require(rule->family() == family && names.insert(rule->name()).second,
                    family + " registration " + rule->name());
        require(names.size() == count, family + " candidate count");
    };
    check_family(armijo_methods(), "Armijo", 7);
    check_family(nonmonotone_methods(), "Nonmonotone", 11);
    check_family(wolfe_methods(), "Wolfe", 15);
    auto rules = decrease_methods();
    for (auto& r : wolfe_methods()) rules.push_back(std::move(r));
    std::set<std::string> checked;
    for (const auto& rule : rules) {
        const auto id = rule->name();
        if (id=="ArmijoExpand" || id=="Sachs") {
            Meter m(100000);
            Oracle o(p,m);
            const auto one=rule->search(o,ray(1.25,0.25));
            require(one.ok && one.alpha==0.25 && one.fx==1,id+" setup for expansion");
            auto next=ray(1,0.75,1);
            next.prev_step=one.alpha;
            next.history={1.5625,1};
            const auto two=rule->search(o,next);
            require(two.ok && two.alpha==0.5 && two.fx==0.25 && o.nf()==2,
                    id+" expand last accepted step instead of using the seed");
            next.endpoint=0.625;
            next.limit=0.375;
            (void)rule->search(o,ray(1.25,0.25));
            const auto limited=rule->search(o,next);
            require(limited.ok && limited.alpha==next.limit && limited.fx==0.390625,
                    id+" clip expanded step at the feasible boundary");
        }
        const bool wolfe = id == "WW" || id == "SW";
        if (!wolfe && id != "Armijo" && id != "GLL" && id != "ZhangHager") continue;
        checked.insert(id);
        Meter m(100000);
        Oracle o(p, m);
        for (double start : {-1.0, 1.0}) {
            const State s = ray(start, 6);
            require(s.trial(s.limit) == s.endpoint, id + " exact endpoint");
            const auto step = rule->search(o, s);
            require(step.ok && step.alpha > 0 && step.alpha <= s.limit, id + " feasible step");
            require(step.fx == p.f(s.trial(step.alpha)), id + " reused function value");
            require(step.fx <= s.fx + 1e-4 * step.alpha * s.slope, id + " sufficient decrease");
            if (wolfe) {
                require(step.g && *step.g == p.g(s.trial(step.alpha)), id + " stored gradient");
                const Real q = *step.g * s.d;
                require(q >= 0.9 * s.slope, id + " lower curvature bound");
                if (id == "SW") require(q <= -0.9 * s.slope, "strong curvature bound");
            } else {
                require(!step.g && step.alpha == 1.5, id + " backtracking");
            }
        }
        if (wolfe) {
            const auto overshoot = rule->search(o, ray(1, 1.95));
            require(overshoot.ok && (overshoot.alpha == 1.95) == (id == "WW"),
                    id + " distinguish weak and strong curvature");
            State short_ray = ray(1, 0.01);
            short_ray.limit = 0.01;
            short_ray.endpoint = 0.99;
            require(!rule->search(o, short_ray).ok, id + " infeasible curvature at boundary");
        } else {
            const auto first = rule->search(o, ray(2, 1));
            require(first.ok && first.fx == 1, id + " history initialization");
            State second = ray(1, 2.25, 1);
            second.history = {4, 1};
            const auto next = rule->search(o, second);
            // В точке −1,25 значение функции равно 1,5625. Опора GLL равна 4, а ZhangHager — 2.
            require(next.ok && (next.fx > second.fx) == (id != "Armijo"),
                    id + " nonmonotone allowance");
            (void)rule->search(o, ray(2, 1));
            second.initial = 2.75; // Значение 3,0625 допустимо только при опоре 4.
            const auto distinguish = rule->search(o, second);
            require(distinguish.ok && (distinguish.alpha == 2.75) == (id == "GLL"),
                    id + " history reference");
            const auto reset = rule->search(o, ray(1, 2.25));
            require(reset.ok && reset.fx < 1, id + " independent new solve");
        }
        State invalid = ray(1, 1);
        invalid.slope = 1;
        require(!rule->search(o, invalid).ok, id + " non-descent direction");
    }
    require(checked.size() == 5, "five required step policies");
}

void full_descent(){
    const Problem parabola{"ray","test",-3,1,[](Real x){return x*x;},
        [](Real x){return 2*x;}, {{0,0}},0,{},true};
    const Problem peak{"peak","test",-1,1,[](Real x){return -x*x;},
        [](Real x){return -2*x;}, {{-1,-1},{1,1}},-1,{},false};
    auto rules=descent_methods();
    require(rules.size()==33,"number of candidate methods");
    for (const auto& rule:rules){
        const auto id=rule->name();
        Meter m(100000);
        Oracle oracle(parabola,m);
        {
            Tracking scope(m);
            rule->solve(oracle,-3,1,1,1e-6);
        }
        require(oracle.path.size()>=2 && oracle.path[1].direction==-1,id+" first step");
        auto cost=[&](Count first,Count total){
            require(oracle.path[1].cost==first && m.total()==total &&
                oracle.path[1].x==0,id+" measured first/full "+
                std::to_string(oracle.path[1].cost)+"/"+std::to_string(m.total()));
        };
        if(id=="Armijo" || id=="GLL" || id=="ArmijoExpand") cost(46,50);
        if(id=="Sachs") cost(51,55);
        // По сравнению с WW вычисление двух границ требует четырёх дополнительных
        // операций, а проверка верхней границы добавляет ещё одно сравнение.
        if(id=="XuKong") cost(56,59);
        if(id=="ZhangHager") cost(51,55);
        if(id=="WW") cost(51,54);
        if(id=="SW") cost(53,56);
        Oracle stationary(peak,m),boundary(peak,m);
        require(rule->solve(stationary,-1,1,0,1e-6)=="stationary" &&
            stationary.path.size()==1 && stationary.path[0].x==0,id+" stationary maximum");
        require(rule->solve(boundary,-1,1,-1,1e-6)=="boundary" &&
            boundary.path.size()==1,id+" boundary");
    }
}

void catalogue_checks() {
    std::set<std::string> ids;
    std::size_t controls = 0, smooth = 0;
    for (const Problem& p : catalogue()) {
        require(ids.insert(p.id).second && p.a < p.b && p.f && !p.solutions.empty(),
                p.id + " catalogue metadata");
        if (p.group != "pilot" && p.group != "isolated") ++controls;
        for (const auto& [l, r] : p.solutions) {
            require(p.a <= l && l <= r && r <= p.b, p.id + " solution set");
            for (double x : {l, std::midpoint(l, r), r}) {
                const double err = std::abs(p.f(x).value() - p.minimum);
                require(err <= 1e-11 * std::max(1.0, std::abs(p.minimum)),
                        p.id + " analytic minimum value");
            }
        }
        if (!p.g) continue;
        ++smooth;
        for (double v : {0.137, 0.416, 0.826}) {
            const double x = std::lerp(p.a, p.b, v);
            const double h = (p.b - p.a) * 1e-4;
            const double fm = p.f(x - h).value(), fp = p.f(x + h).value();
            const double fmm = p.f(x - 2*h).value(), fpp = p.f(x + 2*h).value();
            const double numerical = (8*(fp-fm) - (fpp-fmm)) / (12*h);
            const double analytical = p.g(x).value();
            const double scale = std::max({std::abs(fm), std::abs(fp),
                                           std::abs(fmm), std::abs(fpp)});
            const double roundoff = 8 * std::numeric_limits<double>::epsilon() * scale / h;
            require(std::isfinite(analytical) && std::isfinite(numerical) &&
                    std::abs(analytical - numerical) <=
                        2e-6 * std::max(1.0, std::abs(analytical)) + roundoff,
                    p.id + " finite difference at " + std::to_string(x));
        }
    }
    require(controls >= 120 && smooth > 100, "catalogue coverage");
}
} // безымянное пространство имён

int main() {
    try {
        accounting();
        intervals();
        acceptance();
        full_descent();
        catalogue_checks();
        std::cout << "All numerical checks passed.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
    } catch (const opt::BudgetExceeded&) {
        std::cerr << "FAIL: unexpected budget exhaustion\n";
    }
    return 1;
}
