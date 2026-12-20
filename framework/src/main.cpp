#include "opt/experiment.hpp"
#include <charconv>
#include <iostream>
#include <string_view>

namespace {
template<class T> T number(std::string_view item){
    T value{};
    auto [end,ec]=std::from_chars(item.data(),item.data()+item.size(),value);
    if(ec!=std::errc{} || end!=item.data()+item.size()) throw std::invalid_argument("invalid number");
    return value;
}
template<> double number<double>(std::string_view item){
    std::size_t end=0;
    const auto value=std::stod(std::string(item),&end);
    if(end!=item.size()) throw std::invalid_argument("invalid real number");
    return value;
}
std::vector<double> list(std::string_view sequence){
    std::vector<double> result;
    for(;;){
        auto pos=sequence.find(',');
        result.push_back(number<double>(sequence.substr(0,pos)));
        if(pos==sequence.npos) return result;
        sequence.remove_prefix(pos+1);
    }
}
}
int main(int argc,char** argv){
    try{
        opt::Protocol config;
        std::filesystem::path dir="results";
        for(int i=1;i<argc;++i){
            const std::string_view key=argv[i];
            if(key=="--help"){
                std::cout<<"study [--out DIR] [--budget N] [--eps E1,E2,...] [--starts F1,F2,...]\n";
                return 0;
            }
            if(++i==argc) throw std::invalid_argument("missing value");
            if(key=="--out") dir=argv[i];
            else if(key=="--budget") config.budget=number<opt::Count>(argv[i]);
            else if(key=="--eps") config.tolerances=list(argv[i]);
            else if(key=="--starts") config.fractions=list(argv[i]);
            else throw std::invalid_argument("unknown option");
        }
        opt::Experiment(std::move(config),dir).execute();
        return 0;
    } catch(const std::exception& e) {
        std::cerr<<"study: "<<e.what()<<'\n';
        return 1;
    }
}
