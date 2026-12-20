#pragma once
#include "opt/core.hpp"
#include <filesystem>
#include <iosfwd>
#include <map>
#include <set>

namespace opt {
struct Protocol {
    Count budget = 100000;
    std::vector<double> tolerances{1e-2,1e-4,1e-6,1e-8,1e-10,1e-12};
    std::vector<double> fractions{0.19,0.81};
};
struct Outcome {
    Count rating,full;
    bool success;
};
class Experiment {
    Protocol config_;
    std::filesystem::path dir_;
    std::vector<Problem> problems_=catalogue();
    std::vector<std::unique_ptr<Minimizer>> rules_=descent_methods();
    Outcome run(const Problem&,const Minimizer&,double,double,std::ostream&,
                std::ostream*,std::ostream*) const;
    std::set<std::string> select() const;
public:
    Experiment(Protocol config,std::filesystem::path dir);
    void execute() const;
};
}
