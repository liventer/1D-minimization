#include "opt/backtracking.hpp"

namespace opt {
namespace {
enum class Rule { Armijo, ArmijoUnit, ArmijoWindow, Wan, Shi, ZhangFR, ArmijoExpand };

class Armijo final : public LineSearch {
    Rule rule_;
    const char* label_;
    mutable Real previous_l_;

public:
    Armijo(Rule rule, const char* label) : rule_(rule), label_(label) {}
    std::string name() const override { return label_; }
    std::string family() const override { return "Armijo"; }
    bool uses_secant() const override {
        return rule_ != Rule::ArmijoUnit && rule_ != Rule::ArmijoExpand;
    }

    Step search(Oracle& o, const State& s) const override {
        // В начале каждой траектории сбрасываем предыдущую оценку кривизны.
        if (s.k == 0) previous_l_ = 0;
        if (!Backtracking::valid(s)) return {};

        Backtracking test(s);
        switch (rule_) {
        case Rule::Armijo:
            break;
        case Rule::ArmijoUnit:
            test.alpha = min(1, s.limit);
            break;
        case Rule::ArmijoWindow:
            test.window(s, previous_l_);
            break;
        case Rule::Wan:
        case Rule::Shi:
            // У правил Wan и Shi противоположные знаки квадратичной поправки.
            test.quadratic = (rule_ == Rule::Wan ? -0.5 : 0.5)
                             * Backtracking::c * Backtracking::curvature(s);
            break;
        case Rule::ZhangFR:
            test.quadratic = -Backtracking::c;
            break;
        case Rule::ArmijoExpand:
            test.expand(s);
            break;
        }
        return test.search(o, s, [](Real f, Real rhs) { return f <= rhs; });
    }
};
} // безымянное пространство имён

std::vector<std::unique_ptr<LineSearch>> armijo_methods() {
    std::vector<std::unique_ptr<LineSearch>> methods;
    const auto add = [&](Rule r, const char* name) {
        methods.push_back(std::make_unique<Armijo>(r, name));
    };
    add(Rule::Armijo, "Armijo");
    add(Rule::ArmijoUnit, "ArmijoUnit");
    add(Rule::ArmijoWindow, "ArmijoWindow");
    add(Rule::Wan, "Wan");
    add(Rule::Shi, "Shi");
    add(Rule::ZhangFR, "ZhangFR");
    add(Rule::ArmijoExpand, "ArmijoExpand");
    return methods;
}
} // пространство имён opt
