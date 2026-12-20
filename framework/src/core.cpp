#include "opt/core.hpp"

namespace opt {
Real Oracle::evaluate(Real x, bool derivative) {
    if (!std::isfinite(x.value()) || x.value()<p_.a || x.value()>p_.b)
        throw std::domain_error("trial outside domain: "+p_.id);
    Formula fn=derivative?p_.g:p_.f;
    if(!fn) throw std::logic_error("unavailable derivative");
    if (derivative) ++ng_; else ++nf_;
    struct Restore {
        Meter& meter;
        ~Restore(){meter.current=&meter.algorithm;}
    } guard{m_};
    m_.current=derivative?&m_.derivative:&m_.objective;
    const Real result=fn(x);
    trials.push_back({x.value(),result.value(),derivative,m_.total()});
    return result;
}

namespace {
class Descent final : public Minimizer {
    std::unique_ptr<LineSearch> rule_;
public:
    explicit Descent(std::unique_ptr<LineSearch> rule) : rule_(std::move(rule)) {}
    std::string name() const override { return rule_->name(); }
    std::string family() const override { return rule_->family(); }
    std::string solve(Oracle& o, Real a, Real b, Real start, Real eps) const override {
        if(!finite(start)||!finite(eps)||eps<=0||start<a||start>b) return "invalid_input";
        State s;
        s.x=start;
        o.record(start,a,b);
        s.fx=o.f(s.x);
        s.g=o.g(s.x);
        for (;s.k<512;++s.k) {
            if (!finite(s.fx)||!finite(s.g)) return "nonfinite";
            if (s.g==0) return "stationary";
            s.d=s.g>0?-1:1;
            s.slope=s.g*s.d;
            s.limit=s.d>0?b-s.x:s.x-a;
            s.endpoint=s.d>0?b:a;
            if (s.limit<=0) return "boundary";
            if (s.k && s.prev_step<=eps && abs(s.g)<=eps) return "small_step";
            s.history.push_back(s.fx);
            s.curvature=0;
            if (rule_->uses_secant() && s.k && s.prev_g!=s.g)
                s.curvature=abs((s.g-s.prev_g)/(s.x-s.prev_x));
            if (s.curvature>0 && finite(s.curvature))
                s.initial=min(s.limit,abs(s.g)/s.curvature);
            else s.initial=s.k && !rule_->uses_secant()?s.limit:min(s.limit,(b-a)*0.25);
            if (!(s.initial>0)) return "resolution";
            const Step step=rule_->search(o,s);
            if (!step.ok) return "search_failed";
            if (!(step.alpha>0 && step.alpha<=s.limit)) return "invalid_step";
            s.prev_x=s.x;
            s.prev_g=s.g;
            s.prev_step=step.alpha;
            s.x=s.trial(step.alpha);
            if (s.x==s.prev_x) return "resolution";
            s.fx=step.fx;
            o.record(s.x,a,b,s.d,s.limit,s.initial,s.prev_step);
            s.g=step.g?*step.g:o.g(s.x);
        }
        return "iteration_limit";
    }
};
}
std::vector<std::unique_ptr<LineSearch>> decrease_methods() {
    auto rules = armijo_methods();
    for (auto& rule : nonmonotone_methods()) rules.push_back(std::move(rule));
    return rules;
}

std::vector<std::unique_ptr<Minimizer>> descent_methods(){
    std::vector<std::unique_ptr<Minimizer>> out;
    auto append=[&](auto rules){
        for(auto& rule:rules) out.push_back(std::make_unique<Descent>(std::move(rule)));
    };
    append(decrease_methods());
    append(wolfe_methods());
    return out;
}
} // пространство имён opt
