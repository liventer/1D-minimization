#include "opt/experiment.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <tuple>

namespace opt {
namespace {
namespace fs=std::filesystem;
constexpr double missing=std::numeric_limits<double>::quiet_NaN();

std::ofstream stream(const fs::path& path) {
    std::ofstream out;
    out.exceptions(std::ios::badbit | std::ios::failbit);
    out.open(path);
    out<<std::setprecision(17);
    return out;
}
void header(std::ostream& out){
    out<<"id,group,family,method,eps,start,x,err_x,err_f64,success,local_hit,status,iterations,"
          "first_ops,ops,score,algorithm,f_ops,g_ops,add,mul,div,cmp,elem,nf,ng,ties,"
          "a,b,width,kept,obs_a,obs_b,obs_width,obs_kept\n";
}
void trace_header(std::ostream& out){
    out<<"id,method,eps,start,j,x,err_x,ops,nf,ng,a,b,d,limit,seed,alpha\n";
}
double error(const Problem& p,double x){
    double v=std::numeric_limits<double>::infinity();
    for(const auto& [l,r]:p.solutions) v=std::min(v,std::abs(x-std::clamp(x,l,r)));
    return v;
}
bool contains(const Problem& p,double a,double b){
    for(const auto& [l,r]:p.solutions) if(l<=b && r>=a) return true;
    return false;
}
// Восстанавливаем отрезок после завершения поиска. Для унимодальной функции
// по двум разным значениям можно отсечь часть отрезка со стороны худшей точки.
// При равенстве значений оставляем границы без изменений.
struct Observer {
    double a,b;
    std::optional<Trial> best;
    void read(Trial t) {
        if (t.derivative || !std::isfinite(t.y)) return;
        if(!best){ best=t; return; }
        if(t.y==best->y || t.x==best->x) return;
        if(t.y<best->y) std::swap(t,*best);
        if(t.x<best->x) a=std::max(a,t.x);
        else b=std::min(b,t.x);
    }
};
struct Score {
    Count total{},ok{},full{},n{};
    void add(Outcome result){
        constexpr auto max_count=std::numeric_limits<Count>::max();
        if(result.rating>max_count-total || result.full>max_count-full)
            throw std::overflow_error("pilot score overflow, reduce --budget");
        total+=result.rating;
        ok+=result.success;
        full+=result.full;
        ++n;
    }
    auto order() const { return std::tuple(total,n-ok,full); }
};
}

Experiment::Experiment(Protocol config,fs::path dir)
    :config_(std::move(config)),dir_(std::move(dir)){
    if(config_.budget<100 || config_.tolerances.empty() || config_.fractions.empty())
        throw std::invalid_argument("empty protocol or budget below 100");
    for(double e:config_.tolerances)
        if(!(e>0 && std::isfinite(e))) throw std::invalid_argument("invalid eps");
    for(double f:config_.fractions)
        if(!(f>=0 && f<=1)) throw std::invalid_argument("invalid start fraction");
    const std::set<double> eps(config_.tolerances.begin(),config_.tolerances.end());
    if(eps.size()!=config_.tolerances.size())
        throw std::invalid_argument("duplicate eps");
    // На коротком отрезке разным долям после округления может соответствовать одна точка.
    for(const auto& p:problems_) if(p.g){
        std::set<double> starts;
        for(double f:config_.fractions)
            if(!starts.insert(std::lerp(p.a,p.b,f)).second)
                throw std::invalid_argument("duplicate start coordinate");
    }
    const auto pilots=std::count_if(problems_.begin(),problems_.end(),
        [](const Problem& p){return p.group=="pilot";});
    if(pilots<=0) throw std::logic_error("empty pilot set");
    if(config_.budget>std::numeric_limits<Count>::max()/pilots/eps.size()/config_.fractions.size())
        throw std::invalid_argument("budget too large for aggregate pilot score");
    fs::create_directories(dir_);
}

Outcome Experiment::run(const Problem& p,const Minimizer& method,double eps,double fraction,
                        std::ostream& out,std::ostream* trace,std::ostream* probes) const {
    Meter m(config_.budget);
    Oracle o(p,m);
    const bool interval=method.family()=="Golden" || method.family()=="Fibonacci";
    const double start=std::lerp(p.a,p.b,fraction);
    std::string status;
    try {
        Tracking scope(m);
        status=method.solve(o,p.a,p.b,start,eps);
    } catch (const BudgetExceeded&) { status="budget"; }
    if(o.path.empty()) throw std::logic_error("no initial point");
    const Point& last=o.path.back();
    const double x=last.x;
    const double err=error(p,x);
    const bool success=err<=eps;
    bool local=success;
    for(double root:p.local) if(std::abs(x-root)<=eps) local=true;
    std::optional<Count> first;
    auto prefix=[&](std::ostream& log){
        log<<p.id<<','<<method.name()<<','<<eps<<','<<start<<',';
    };
    for(std::size_t j=0;j<o.path.size();++j){
        const auto& t=o.path[j];
        const double delta=error(p,t.x);
        if(!first && delta<=eps) first=t.cost;
        if(trace){
            prefix(*trace);
            *trace<<j<<','<<t.x<<','<<delta<<','<<t.cost<<','<<t.nf<<','<<t.ng<<','
                  <<(interval?t.a:missing)<<','<<(interval?t.b:missing)<<','
                  <<t.direction<<','<<t.limit<<','<<t.initial<<','<<t.alpha<<'\n';
        }
    }
    const Count score=success?first.value():config_.budget;
    Observer obs{p.a,p.b,{}};
    for(auto t:o.trials){
        if(p.unimodal) obs.read(t);
        if(probes){
            prefix(*probes);
            *probes<<(t.derivative?"g":"f")<<','<<t.x<<','<<t.y<<','<<t.cost<<'\n';
        }
    }
    const auto sum=[&](Count Cost::*field){
        return m.algorithm.*field+m.objective.*field+m.derivative.*field;
    };
    const bool native=interval && p.unimodal;
    out<<p.id<<','<<p.group<<','<<method.family()<<','<<method.name()<<','<<eps<<','
       <<start<<','<<x<<','<<err<<','<<p.f(x).value()-p.minimum<<','<<success<<','<<local
       <<','<<status<<','<<o.path.size()-1<<',';
    if(first) out<<*first;
    out<<','<<m.total()<<','<<score<<','<<m.algorithm.total()<<','<<m.objective.total()
       <<','<<m.derivative.total()<<','<<sum(&Cost::add)<<','<<sum(&Cost::mul)
       <<','<<sum(&Cost::div)<<','<<sum(&Cost::cmp)<<','<<sum(&Cost::elem)
       <<','<<o.nf()<<','<<o.ng()<<','<<o.ties()<<','
       <<(interval?last.a:missing)<<','<<(interval?last.b:missing)<<','
       <<(interval?last.b-last.a:missing)<<','
       <<(native?int(contains(p,last.a,last.b)):-1)<<','
       <<(p.unimodal?obs.a:missing)<<','<<(p.unimodal?obs.b:missing)<<','
       <<(p.unimodal?obs.b-obs.a:missing)<<','
       <<(p.unimodal?int(contains(p,obs.a,obs.b)):-1)<<'\n';
    return {score,m.total(),success};
}

std::set<std::string> Experiment::select() const {
    auto pilot=stream(dir_/"pilot.csv");
    auto history=stream(dir_/"pilot_trace.csv");
    trace_header(history);
    header(pilot);
    std::map<std::string,std::map<std::string,Score>> scores;
    for(const auto& rule:rules_){
        auto& current=scores[rule->family()][rule->name()];
        for(const auto& p:problems_) if(p.group=="pilot")
            for(double eps:config_.tolerances) for(double f:config_.fractions)
                current.add(run(p,*rule,eps,f,pilot,&history,nullptr));
    }
    auto rank=stream(dir_/"selection.csv");
    rank<<"family,method,solved,runs,mean_score,mean_ops,selected\n";
    std::set<std::string> selected;
    for(auto& [family,candidates]:scores){
        auto winner=std::min_element(candidates.begin(),candidates.end(),
            [](const auto& a,const auto& b){return a.second.order()<b.second.order();});
        if(!winner->second.ok) throw std::logic_error("no usable method for "+family);
        selected.insert(winner->first);
        std::cout<<family<<" -> "<<winner->first<<'\n';
        for(const auto& [name,s]:candidates)
            rank<<family<<','<<name<<','<<s.ok<<','<<s.n<<','
                <<double(s.total)/double(s.n)<<','<<double(s.full)/double(s.n)<<','
                <<(name==winner->first)<<'\n';
    }
    return selected;
}

void Experiment::execute() const {
    const auto chosen=select();
    auto results=stream(dir_/"results.csv");
    auto trace=stream(dir_/"trace.csv");
    auto probes=stream(dir_/"probes.csv");
    header(results);
    trace_header(trace);
    probes<<"id,method,eps,start,kind,x,value,ops\n";
    const auto intervals=interval_methods();
    Count runs=0;
    for(const Problem& p:problems_) if(p.group!="pilot"){
        for(double eps:config_.tolerances){
            if(p.g) for(const auto& rule:rules_) if(chosen.contains(rule->name()))
                for(double f:config_.fractions){
                    run(p,*rule,eps,f,results,&trace,&probes);
                    ++runs;
                }
            // Интервальные методы начинают с середины отрезка. Для каждого допуска
            // запускаем их один раз, независимо от числа стартов методов спуска.
            for(const auto& rule:intervals){
                run(p,*rule,eps,0.5,results,&trace,&probes);
                ++runs;
            }
        }
    }
    auto metadata=stream(dir_/"protocol.json");
    metadata<<"{\"budget\":"<<config_.budget<<",\"cases\":"<<problems_.size()
            <<",\"runs\":"<<runs<<",\"candidates\":"<<rules_.size()
            <<",\"binary_digits\":"<<std::numeric_limits<double>::digits
            <<",\"eps\":[";
    auto array=[&](const std::vector<double>& values){
        for(std::size_t i=0;i<values.size();++i) metadata<<(i?",":"")<<values[i];
    };
    array(config_.tolerances);
    metadata<<"],\"fractions\":[";
    array(config_.fractions);
    metadata<<"]}\n";
    std::cout<<runs<<" study runs\n";
}
} // пространство имён opt
