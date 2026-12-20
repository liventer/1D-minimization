#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace opt {
using Count = std::uint64_t;
struct Cost {
    Count add{}, mul{}, div{}, cmp{}, elem{};
    Count total() const { return add + mul + div + cmp + elem; }
};
struct BudgetExceeded {};
struct Meter {
    Cost algorithm, objective, derivative;
    Cost* current = &algorithm;
    Count left;
    explicit Meter(Count budget) : left(budget) {}
    void tick(Count Cost::*field, Count n = 1) {
        if (left < n) throw BudgetExceeded{};
        left -= n;
        current->*field += n;
    }
    Count total() const { return algorithm.total()+objective.total()+derivative.total(); }
};
inline thread_local Meter* active = nullptr;
struct Tracking {
    Meter* old;
    explicit Tracking(Meter& m) : old(active) { active = &m; }
    ~Tracking() { active = old; }
    Tracking(const Tracking&) = delete;
    Tracking& operator=(const Tracking&) = delete;
};
inline void tick(Count Cost::*field, Count n = 1) { if (active) active->tick(field,n); }

// Считаем операции в исходном коде независимо от того, как их реализует компилятор.
class Real {
    double v_;
public:
    constexpr Real(double x=0) : v_(x) {}
    constexpr double value() const { return v_; }
    friend Real operator+(Real a,Real b){tick(&Cost::add);return a.v_+b.v_;}
    friend Real operator-(Real a,Real b){tick(&Cost::add);return a.v_-b.v_;}
    friend Real operator-(Real a){tick(&Cost::add);return -a.v_;}
    friend Real operator*(Real a,Real b){tick(&Cost::mul);return a.v_*b.v_;}
    friend Real operator/(Real a,Real b){tick(&Cost::div);return a.v_/b.v_;}
    friend bool operator<(Real a,Real b){tick(&Cost::cmp);return a.v_<b.v_;}
    friend bool operator>(Real a,Real b){return b<a;}
    friend bool operator<=(Real a,Real b){tick(&Cost::cmp);return a.v_<=b.v_;}
    friend bool operator>=(Real a,Real b){return b<=a;}
    friend bool operator==(Real a,Real b){tick(&Cost::cmp);return a.v_==b.v_;}
    Real& operator+=(Real b){return *this=*this+b;}
    Real& operator-=(Real b){return *this=*this-b;}
    Real& operator*=(Real b){return *this=*this*b;}
    Real& operator/=(Real b){return *this=*this/b;}
};
inline Real min(Real x,Real y){return x<y?x:y;}
inline Real max(Real x,Real y){return x>y?x:y;}
inline bool finite(Real x){tick(&Cost::cmp);return std::isfinite(x.value());}
inline Real lerp(Real a,Real b,Real t){
    tick(&Cost::add,2);tick(&Cost::mul);return std::lerp(a.value(),b.value(),t.value());
}
inline Real midpoint(Real a,Real b){
    tick(&Cost::add);tick(&Cost::mul);return std::midpoint(a.value(),b.value());
}
#define OPT_UNARY(fn) inline Real fn(Real x){tick(&Cost::elem);return std::fn(x.value());}
OPT_UNARY(abs) OPT_UNARY(sqrt) OPT_UNARY(exp) OPT_UNARY(log) OPT_UNARY(sin)
OPT_UNARY(cos) OPT_UNARY(tanh) OPT_UNARY(atan) OPT_UNARY(sinh) OPT_UNARY(cosh)
OPT_UNARY(log1p) OPT_UNARY(expm1) OPT_UNARY(asinh) OPT_UNARY(tan)
#undef OPT_UNARY
inline Real pow(Real x,Real y){tick(&Cost::elem);return std::pow(x.value(),y.value());}

using Formula = Real(*)(Real);
struct Problem {
    std::string id, group;
    double a,b;
    Formula f,g;
    std::vector<std::pair<double,double>> solutions;
    double minimum;
    std::vector<double> local;
    bool unimodal;
};
std::vector<Problem> catalogue();

struct Point {
    double x, a, b;
    Count cost, nf, ng;
    double direction,limit,initial,alpha;
};
struct Trial { double x, y; bool derivative; Count cost; };
class Oracle {
    const Problem& p_;
    Meter& m_;
    Count nf_{}, ng_{}, ties_{};
    Real evaluate(Real x, bool derivative);
public:
    Oracle(const Problem& p, Meter& m) : p_(p),m_(m) {}
    std::vector<Point> path;
    std::vector<Trial> trials;
    Real f(Real x){return evaluate(x,false);}
    Real g(Real x){return evaluate(x,true);}
    void record(Real x, Real a, Real b, Real d=0,Real limit=0,Real initial=0,Real alpha=0){
        path.push_back({x.value(),a.value(),b.value(),m_.total(),nf_,ng_,
                        d.value(),limit.value(),initial.value(),alpha.value()});
    }
    void tie(){++ties_;}
    Count ties() const {return ties_;}
    Count nf() const {return nf_;}
    Count ng() const {return ng_;}
};
struct State {
    Real x,fx,g,d,slope,limit,initial,prev_x,prev_g,prev_step;
    Real endpoint,curvature;
    Real trial(Real alpha) const {
        if (alpha==limit) return endpoint;
        const Real next=x+alpha*d;
        return d>0?min(endpoint,next):max(endpoint,next);
    }
    int k{};
    std::vector<Real> history;
};
struct Step { bool ok{}; Real alpha,fx; std::optional<Real> g; };
struct Named {
    virtual ~Named() = default;
    virtual std::string name() const = 0;
    virtual std::string family() const = 0;
};
struct LineSearch : Named {
    virtual bool uses_secant() const { return true; }
    virtual Step search(Oracle& o, const State& s) const = 0;
};
struct Minimizer : Named {
    virtual std::string solve(Oracle& o, Real a, Real b, Real start, Real eps) const = 0;
};
std::vector<std::unique_ptr<LineSearch>> wolfe_methods();
std::vector<std::unique_ptr<LineSearch>> armijo_methods();
std::vector<std::unique_ptr<LineSearch>> nonmonotone_methods();
std::vector<std::unique_ptr<LineSearch>> decrease_methods();
std::vector<std::unique_ptr<Minimizer>> interval_methods();
std::vector<std::unique_ptr<Minimizer>> descent_methods();
} // пространство имён opt
