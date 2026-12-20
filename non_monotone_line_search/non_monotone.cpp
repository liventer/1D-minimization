#include "opt/backtracking.hpp"

namespace opt {
namespace {
enum class Rule {
    GLL, ZhangHager, Amini, Sachs, Grapiglia, YuPu, Huang, HuangExt,
    ShiGLL, ShiWindow, Ahookhosh
};

struct Memory {
    Real reference, weight{1}, allowance, previous_l;
    std::array<Real,3> averages{};
};

constexpr double eta = 0.5;

Real recent(const State& s, bool average = false) {
    const auto n = std::min<std::size_t>(3, s.history.size());
    Real r = s.fx;
    for (std::size_t i = 1; i < n; ++i) {
        const Real old = s.history[s.history.size() - i - 1];
        r = average ? r + old : max(r, old);
    }
    return average && n > 1 ? r / static_cast<double>(n) : r;
}

class Nonmonotone final : public LineSearch {
    Rule rule_;
    const char* label_;
    // У каждого метода своя память. При k == 0 начинается новая траектория.
    mutable Memory mem_;

public:
    Nonmonotone(Rule rule, const char* label) : rule_(rule), label_(label) {}
    std::string name() const override { return label_; }
    std::string family() const override { return "Nonmonotone"; }
    bool uses_secant() const override {
        return rule_ != Rule::Sachs && rule_ != Rule::Grapiglia;
    }

    Step search(Oracle& o, const State& s) const override {
        if (s.k == 0) {
            mem_ = {};
            mem_.reference = s.fx;
            mem_.averages.fill(s.fx);
            if (rule_ == Rule::Sachs) mem_.allowance = 0.01 * max(1, abs(s.fx));
        }
        if (!Backtracking::valid(s)) return {};

        Backtracking test(s);
        Real w, next_q, retained;
        const bool extended = rule_ == Rule::HuangExt;
        switch (rule_) {
        case Rule::ShiWindow:
        case Rule::ShiGLL: {
            const Real l = rule_ == Rule::ShiWindow
                ? test.window(s, mem_.previous_l) : Backtracking::curvature(s);
            test.reference = recent(s);
            test.quadratic = (0.5 * Backtracking::c) * l;
            break;
        }
        case Rule::GLL:
            test.reference = recent(s);
            break;
        case Rule::Amini:
            test.reference = s.fx + eta * (recent(s) - s.fx);
            break;
        case Rule::YuPu:
            test.reference = max(s.fx, recent(s, true));
            break;
        case Rule::Ahookhosh:
            test.reference = mem_.reference;
            // Ограничиваем поправку, чтобы наклон вдоль единичного направления оставался отрицательным.
            test.slope += min(0.1 * s.g * s.g, -0.5 * test.slope);
            break;
        case Rule::Sachs:
        case Rule::Grapiglia:
            test.expand(s);
            if (rule_ == Rule::Grapiglia) test.reference = mem_.reference;
            else test.reference += mem_.allowance;
            break;
        case Rule::ZhangHager:
        case Rule::Huang:
        case Rule::HuangExt:
            w = eta * mem_.weight;
            next_q = 1 + w;
            test.reference = mem_.reference;
            if (rule_ == Rule::Huang) test.coefficient *= next_q;
            if (extended) {
                retained = max(mem_.averages[0], mem_.averages[1]);
                test.reference = max(retained, mem_.averages[2]);
            }
            break;
        }

        bool second = false;
        return test.search(o, s, [&](Real f, Real rhs) {
            // В алгоритме 1 Хуана и соавторов (2018) обе проверки используют одно значение функции.
            if (extended && !second) {
                const Real candidate = (w * mem_.reference + f) / next_q;
                if (!(candidate <= rhs)) return false;
                if (f <= max(retained, candidate)) {
                    mem_.reference = candidate;
                    mem_.weight = next_q;
                } else {
                    second = true;
                }
            }
            if ((!extended || second) && !(f <= rhs)) return false;
            if (extended) {
                if (second) mem_.reference = f;
                mem_.averages = {mem_.reference, mem_.averages[0], mem_.averages[1]};
            } else if (rule_ == Rule::Huang || rule_ == Rule::ZhangHager) {
                mem_.reference = (w * mem_.reference + f) / next_q;
                mem_.weight = next_q;
            } else if (rule_ == Rule::Ahookhosh || rule_ == Rule::Grapiglia) {
                mem_.reference = f + eta * (mem_.reference - f);
            } else if (rule_ == Rule::Sachs) {
                mem_.allowance *= 0.5;
            }
            return true;
        });
    }
};
} // безымянное пространство имён

std::vector<std::unique_ptr<LineSearch>> nonmonotone_methods() {
    std::vector<std::unique_ptr<LineSearch>> methods;
    const auto add = [&](Rule r, const char* name) {
        methods.push_back(std::make_unique<Nonmonotone>(r, name));
    };
    add(Rule::GLL, "GLL");
    add(Rule::ZhangHager, "ZhangHager");
    add(Rule::Amini, "Amini");
    add(Rule::Sachs, "Sachs");
    add(Rule::Grapiglia, "Grapiglia");
    add(Rule::YuPu, "YuPu");
    add(Rule::Huang, "Huang");
    add(Rule::HuangExt, "HuangExt");
    add(Rule::ShiGLL, "ShiGLL");
    add(Rule::ShiWindow, "ShiWindow");
    add(Rule::Ahookhosh, "Ahookhosh");
    return methods;
}
} // пространство имён opt
