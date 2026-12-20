// Каталог создан скриптом framework/scripts/generate.py. Формулы задаются в framework/scripts/problems.py.
#include "opt/core.hpp"
namespace opt {
std::vector<Problem> catalogue(){
    std::vector<Problem> out;
    out.push_back(Problem{"T001","pilot",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=2.0 + v1; const Real v3=v1 * v2; const Real v4=opt::pow(t,6.0); const Real v5=opt::log1p(v4); const Real v6=v3 + v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=t * t; const Real v3=2.0 + v2; const Real v4=v1 * v3; const Real v5=v2 * v1; const Real v6=v4 + v5; const Real v7=opt::pow(t,6.0); const Real v8=1.0 + v7; const Real v9=1.0 / v8; const Real v10=opt::pow(t,5.0); const Real v11=6.0 * v10; const Real v12=v9 * v11; const Real v13=v6 + v12; return v13; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T002","pilot",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=2.0 + t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=opt::pow(t,8.0); const Real v6=v4 + v5; const Real v7=opt::pow(t,10.0); const Real v8=v6 + v7; const Real v9=v1 * v8; return v9; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=2.0 + t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=opt::pow(t,8.0); const Real v6=v4 + v5; const Real v7=opt::pow(t,10.0); const Real v8=v6 + v7; const Real v9=v1 * v8; const Real v10=t * t; const Real v11=opt::pow(t,3.0); const Real v12=4.0 * v11; const Real v13=1.0 + v12; const Real v14=opt::pow(t,7.0); const Real v15=8.0 * v14; const Real v16=v13 + v15; const Real v17=opt::pow(t,9.0); const Real v18=10.0 * v17; const Real v19=v16 + v18; const Real v20=v10 * v19; const Real v21=v9 + v20; return v21; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T003","pilot",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::pow(t,6.0); const Real v3=v1 + v2; const Real v4=opt::log1p(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::pow(t,6.0); const Real v3=v1 + v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=t + t; const Real v7=opt::pow(t,5.0); const Real v8=6.0 * v7; const Real v9=v6 + v8; const Real v10=v5 * v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T004","pilot",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=v1 / 3.0; const Real v3=opt::expm1(v2); const Real v4=opt::pow(t,6.0); const Real v5=opt::atan(v4); const Real v6=v3 + v5; return v6; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=v1 / 3.0; const Real v3=opt::exp(v2); const Real v4=t + t; const Real v5=v4 * 3.0; const Real v6=3.0 * 3.0; const Real v7=v5 / v6; const Real v8=v3 * v7; const Real v9=opt::pow(t,6.0); const Real v10=v9 * v9; const Real v11=1.0 + v10; const Real v12=1.0 / v11; const Real v13=opt::pow(t,5.0); const Real v14=6.0 * v13; const Real v15=v12 * v14; const Real v16=v8 + v15; return v16; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T005","pilot",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; const Real v4=opt::atan(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; const Real v4=v3 * v3; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=t + t; const Real v8=opt::pow(t,3.0); const Real v9=4.0 * v8; const Real v10=v7 + v9; const Real v11=v6 * v10; return v11; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T006","pilot",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::atan(v1); const Real v3=2.0 + v2; const Real v4=v2 / v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=v1 * v1; const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=t + t; const Real v6=v4 * v5; const Real v7=opt::atan(v1); const Real v8=2.0 + v7; const Real v9=v6 * v8; const Real v10=v7 * v6; const Real v11=v9 - v10; const Real v12=v8 * v8; const Real v13=v11 / v12; return v13; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T007","pilot",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=opt::pow(v1,2.0); const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=2.0 * v1; const Real v3=opt::cosh(t); const Real v4=v2 * v3; const Real v5=opt::pow(t,3.0); const Real v6=4.0 * v5; const Real v7=v4 + v6; return v7; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T008","pilot",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::sin(t); const Real v3=opt::pow(v2,4.0); const Real v4=v1 + v3; const Real v5=opt::pow(t,8.0); const Real v6=v4 + v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=opt::sin(t); const Real v3=opt::pow(v2,3.0); const Real v4=4.0 * v3; const Real v5=opt::cos(t); const Real v6=v4 * v5; const Real v7=v1 + v6; const Real v8=opt::pow(t,7.0); const Real v9=8.0 * v8; const Real v10=v7 + v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T009","pilot",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=3.0 - t; const Real v3=opt::pow(t,2.0); const Real v4=v2 + v3; const Real v5=v1 * v4; const Real v6=opt::expm1(v1); const Real v7=v5 + v6; return v7; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=3.0 - t; const Real v3=opt::pow(t,2.0); const Real v4=v2 + v3; const Real v5=v1 * v4; const Real v6=t * t; const Real v7=0.0 - 1.0; const Real v8=2.0 * t; const Real v9=v7 + v8; const Real v10=v6 * v9; const Real v11=v5 + v10; const Real v12=opt::exp(v6); const Real v13=v12 * v1; const Real v14=v11 + v13; return v14; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T010","pilot",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=v1 / v3; const Real v5=opt::pow(t,8.0); const Real v6=opt::atan(v5); const Real v7=v4 + v6; return v7; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=v2 * v4; const Real v6=opt::pow(t,4.0); const Real v7=t + t; const Real v8=v6 * v7; const Real v9=v5 - v8; const Real v10=v4 * v4; const Real v11=v9 / v10; const Real v12=opt::pow(t,8.0); const Real v13=v12 * v12; const Real v14=1.0 + v13; const Real v15=1.0 / v14; const Real v16=opt::pow(t,7.0); const Real v17=8.0 * v16; const Real v18=v15 * v17; const Real v19=v11 + v18; return v19; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T011","pilot",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=t / 3.0; const Real v3=opt::exp(v2); const Real v4=v1 * v3; const Real v5=opt::pow(t,4.0); const Real v6=v4 + v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=t / 3.0; const Real v3=opt::exp(v2); const Real v4=v1 * v3; const Real v5=t * t; const Real v6=3.0 * 3.0; const Real v7=3.0 / v6; const Real v8=v3 * v7; const Real v9=v5 * v8; const Real v10=v4 + v9; const Real v11=opt::pow(t,3.0); const Real v12=4.0 * v11; const Real v13=v10 + v12; return v13; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T012","pilot",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,6.0); const Real v2=t * t; const Real v3=v2 / 10.0; const Real v4=v1 + v3; const Real v5=opt::pow(t,8.0); const Real v6=opt::atan(v5); const Real v7=v4 + v6; return v7; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=t + t; const Real v4=v3 * 10.0; const Real v5=10.0 * 10.0; const Real v6=v4 / v5; const Real v7=v2 + v6; const Real v8=opt::pow(t,8.0); const Real v9=v8 * v8; const Real v10=1.0 + v9; const Real v11=1.0 / v10; const Real v12=opt::pow(t,7.0); const Real v13=8.0 * v12; const Real v14=v11 * v13; const Real v15=v7 + v14; return v15; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T013","polynomial",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; return v1; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; return v1; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T014","polynomial",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=opt::pow(t,3.0); const Real v3=4.0 * v2; const Real v4=v1 + v3; return v4; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T015","polynomial",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,6.0); const Real v3=v1 + v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t + t; const Real v2=opt::pow(t,5.0); const Real v3=6.0 * v2; const Real v4=v1 + v3; return v4; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T016","polynomial",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; const Real v4=opt::pow(t,8.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=opt::pow(t,3.0); const Real v3=4.0 * v2; const Real v4=v1 + v3; const Real v5=opt::pow(t,7.0); const Real v6=8.0 * v5; const Real v7=v4 + v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T017","polynomial",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=1.0 + v2; const Real v4=opt::pow(v3,2.0); const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=opt::pow(t,4.0); const Real v3=1.0 + v2; const Real v4=opt::pow(v3,2.0); const Real v5=v1 * v4; const Real v6=t * t; const Real v7=2.0 * v3; const Real v8=opt::pow(t,3.0); const Real v9=4.0 * v8; const Real v10=v7 * v9; const Real v11=v6 * v10; const Real v12=v5 + v11; return v12; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T018","polynomial",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=opt::pow(v2,3.0); const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(v3,3.0); const Real v5=v1 * v4; const Real v6=opt::pow(v3,2.0); const Real v7=3.0 * v6; const Real v8=v7 * v1; const Real v9=v2 * v8; const Real v10=v5 + v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T019","polynomial",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=opt::pow(t,8.0); const Real v3=v1 + v2; const Real v4=opt::pow(t,10.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=opt::pow(t,7.0); const Real v3=8.0 * v2; const Real v4=v1 + v3; const Real v5=opt::pow(t,9.0); const Real v6=10.0 * v5; const Real v7=v4 + v6; return v7; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T020","polynomial",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,6.0); const Real v3=1.0 + v2; const Real v4=opt::pow(v3,3.0); const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t + t; const Real v2=opt::pow(t,6.0); const Real v3=1.0 + v2; const Real v4=opt::pow(v3,3.0); const Real v5=v1 * v4; const Real v6=t * t; const Real v7=opt::pow(v3,2.0); const Real v8=3.0 * v7; const Real v9=opt::pow(t,5.0); const Real v10=6.0 * v9; const Real v11=v8 * v10; const Real v12=v6 * v11; const Real v13=v5 + v12; return v13; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T021","polynomial",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=opt::pow(t,6.0); const Real v4=v2 + v3; const Real v5=opt::pow(v4,2.0); const Real v6=v1 * v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=opt::pow(v5,2.0); const Real v7=v1 * v6; const Real v8=2.0 * v5; const Real v9=opt::pow(t,5.0); const Real v10=6.0 * v9; const Real v11=v1 + v10; const Real v12=v8 * v11; const Real v13=v2 * v12; const Real v14=v7 + v13; return v14; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T022","polynomial",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::pow(t,2.0); const Real v3=2.0 + v2; const Real v4=opt::pow(t,8.0); const Real v5=v3 + v4; const Real v6=opt::pow(v5,3.0); const Real v7=v1 * v6; return v7; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=opt::pow(t,2.0); const Real v3=2.0 + v2; const Real v4=opt::pow(t,8.0); const Real v5=v3 + v4; const Real v6=opt::pow(v5,3.0); const Real v7=v1 * v6; const Real v8=t * t; const Real v9=opt::pow(v5,2.0); const Real v10=3.0 * v9; const Real v11=2.0 * t; const Real v12=opt::pow(t,7.0); const Real v13=8.0 * v12; const Real v14=v11 + v13; const Real v15=v10 * v14; const Real v16=v8 * v15; const Real v17=v7 + v16; return v17; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T023","flat",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,4.0); return v1; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; return v2; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T024","flat",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,6.0); return v1; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; return v2; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T025","flat",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,8.0); return v1; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,7.0); const Real v2=8.0 * v1; return v2; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T026","flat",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,12.0); return v1; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,11.0); const Real v2=12.0 * v1; return v2; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T027","flat",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,4.0); const Real v2=opt::pow(t,6.0); const Real v3=v1 + v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=opt::pow(t,5.0); const Real v4=6.0 * v3; const Real v5=v2 + v4; return v5; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T028","flat",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,6.0); const Real v2=opt::pow(t,10.0); const Real v3=v1 + v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=opt::pow(t,9.0); const Real v4=10.0 * v3; const Real v5=v2 + v4; return v5; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T029","flat",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,8.0); const Real v2=opt::pow(t,14.0); const Real v3=v1 + v2; const Real v4=opt::pow(t,18.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,7.0); const Real v2=8.0 * v1; const Real v3=opt::pow(t,13.0); const Real v4=14.0 * v3; const Real v5=v2 + v4; const Real v6=opt::pow(t,17.0); const Real v7=18.0 * v6; const Real v8=v5 + v7; return v8; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T030","flat",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(v3,3.0); const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(v4,3.0); const Real v6=v2 * v5; const Real v7=opt::pow(t,4.0); const Real v8=opt::pow(v4,2.0); const Real v9=3.0 * v8; const Real v10=t + t; const Real v11=v9 * v10; const Real v12=v7 * v11; const Real v13=v6 + v12; return v13; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T031","flat",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,6.0); const Real v2=opt::pow(t,4.0); const Real v3=1.0 + v2; const Real v4=opt::pow(v3,2.0); const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=opt::pow(t,4.0); const Real v4=1.0 + v3; const Real v5=opt::pow(v4,2.0); const Real v6=v2 * v5; const Real v7=opt::pow(t,6.0); const Real v8=2.0 * v4; const Real v9=opt::pow(t,3.0); const Real v10=4.0 * v9; const Real v11=v8 * v10; const Real v12=v7 * v11; const Real v13=v6 + v12; return v13; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T032","flat",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,10.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=v1 * v5; return v6; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,9.0); const Real v2=10.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(t,6.0); const Real v6=v4 + v5; const Real v7=v2 * v6; const Real v8=opt::pow(t,10.0); const Real v9=t + t; const Real v10=opt::pow(t,5.0); const Real v11=6.0 * v10; const Real v12=v9 + v11; const Real v13=v8 * v12; const Real v14=v7 + v13; return v14; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T033","skew",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=1.0 - t; const Real v3=v2 + v1; const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=1.0 - t; const Real v3=t * t; const Real v4=v2 + v3; const Real v5=v1 * v4; const Real v6=0.0 - 1.0; const Real v7=v6 + v1; const Real v8=v3 * v7; const Real v9=v5 + v8; return v9; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T034","skew",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=2.0 + t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=2.0 + t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=v1 * v4; const Real v6=t * t; const Real v7=opt::pow(t,3.0); const Real v8=4.0 * v7; const Real v9=1.0 + v8; const Real v10=v6 * v9; const Real v11=v5 + v10; return v11; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T035","skew",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=2.0 - t; const Real v3=opt::pow(t,6.0); const Real v4=v2 + v3; const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t + t; const Real v2=2.0 - t; const Real v3=opt::pow(t,6.0); const Real v4=v2 + v3; const Real v5=v1 * v4; const Real v6=t * t; const Real v7=0.0 - 1.0; const Real v8=opt::pow(t,5.0); const Real v9=6.0 * v8; const Real v10=v7 + v9; const Real v11=v6 * v10; const Real v12=v5 + v11; return v12; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T036","skew",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::pow(t,3.0); const Real v3=2.0 + v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=v1 * v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=opt::pow(t,3.0); const Real v3=2.0 + v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=v1 * v5; const Real v7=t * t; const Real v8=opt::pow(t,2.0); const Real v9=3.0 * v8; const Real v10=opt::pow(t,5.0); const Real v11=6.0 * v10; const Real v12=v9 + v11; const Real v13=v7 * v12; const Real v14=v6 + v13; return v14; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T037","skew",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::pow(t,3.0); const Real v3=1.0 - v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=opt::pow(t,8.0); const Real v7=v5 + v6; const Real v8=v1 * v7; return v8; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=opt::pow(t,3.0); const Real v3=1.0 - v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=opt::pow(t,8.0); const Real v7=v5 + v6; const Real v8=v1 * v7; const Real v9=t * t; const Real v10=opt::pow(t,2.0); const Real v11=3.0 * v10; const Real v12=0.0 - v11; const Real v13=opt::pow(t,5.0); const Real v14=6.0 * v13; const Real v15=v12 + v14; const Real v16=opt::pow(t,7.0); const Real v17=8.0 * v16; const Real v18=v15 + v17; const Real v19=v9 * v18; const Real v20=v8 + v19; return v20; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T038","skew",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,4.0); const Real v2=1.0 + t; const Real v3=t * t; const Real v4=v2 + v3; const Real v5=v1 * v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=1.0 + t; const Real v4=t * t; const Real v5=v3 + v4; const Real v6=v2 * v5; const Real v7=opt::pow(t,4.0); const Real v8=t + t; const Real v9=1.0 + v8; const Real v10=v7 * v9; const Real v11=v6 + v10; return v11; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T039","skew",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,4.0); const Real v2=opt::pow(t,3.0); const Real v3=1.0 - v2; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=v1 * v5; return v6; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=1.0 - v1; const Real v4=opt::pow(t,6.0); const Real v5=v3 + v4; const Real v6=v2 * v5; const Real v7=opt::pow(t,4.0); const Real v8=opt::pow(t,2.0); const Real v9=3.0 * v8; const Real v10=0.0 - v9; const Real v11=opt::pow(t,5.0); const Real v12=6.0 * v11; const Real v13=v10 + v12; const Real v14=v7 * v13; const Real v15=v6 + v14; return v15; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T040","skew",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,6.0); const Real v2=opt::pow(t,3.0); const Real v3=2.0 + v2; const Real v4=v3 + v1; const Real v5=opt::pow(t,10.0); const Real v6=v4 + v5; const Real v7=v1 * v6; return v7; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=opt::pow(t,3.0); const Real v4=2.0 + v3; const Real v5=opt::pow(t,6.0); const Real v6=v4 + v5; const Real v7=opt::pow(t,10.0); const Real v8=v6 + v7; const Real v9=v2 * v8; const Real v10=opt::pow(t,2.0); const Real v11=3.0 * v10; const Real v12=v11 + v2; const Real v13=opt::pow(t,9.0); const Real v14=10.0 * v13; const Real v15=v12 + v14; const Real v16=v5 * v15; const Real v17=v9 + v16; return v17; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T041","skew",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=1.0 + t; const Real v3=v2 + v1; const Real v4=opt::pow(t,8.0); const Real v5=v3 + v4; const Real v6=v1 * v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=1.0 + t; const Real v3=t * t; const Real v4=v2 + v3; const Real v5=opt::pow(t,8.0); const Real v6=v4 + v5; const Real v7=v1 * v6; const Real v8=1.0 + v1; const Real v9=opt::pow(t,7.0); const Real v10=8.0 * v9; const Real v11=v8 + v10; const Real v12=v3 * v11; const Real v13=v7 + v12; return v13; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T042","skew",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=1.0 - t; const Real v3=v2 + v1; const Real v4=opt::pow(t,4.0); const Real v5=v3 + v4; const Real v6=opt::pow(t,6.0); const Real v7=v5 + v6; const Real v8=v1 * v7; return v8; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=1.0 - t; const Real v3=t * t; const Real v4=v2 + v3; const Real v5=opt::pow(t,4.0); const Real v6=v4 + v5; const Real v7=opt::pow(t,6.0); const Real v8=v6 + v7; const Real v9=v1 * v8; const Real v10=0.0 - 1.0; const Real v11=v10 + v1; const Real v12=opt::pow(t,3.0); const Real v13=4.0 * v12; const Real v14=v11 + v13; const Real v15=opt::pow(t,5.0); const Real v16=6.0 * v15; const Real v17=v14 + v16; const Real v18=v3 * v17; const Real v19=v9 + v18; return v19; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T043","rational",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=v1 * v3; const Real v5=v2 * v1; const Real v6=v4 - v5; const Real v7=v3 * v3; const Real v8=v6 / v7; return v8; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T044","rational",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,4.0); const Real v2=1.0 + v1; const Real v3=v1 / v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=opt::pow(t,4.0); const Real v4=1.0 + v3; const Real v5=v2 * v4; const Real v6=v3 * v2; const Real v7=v5 - v6; const Real v8=v4 * v4; const Real v9=v7 / v8; return v9; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T045","rational",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,6.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=v1 / v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=v2 * v4; const Real v6=opt::pow(t,6.0); const Real v7=t + t; const Real v8=v6 * v7; const Real v9=v5 - v8; const Real v10=v4 * v4; const Real v11=v9 / v10; return v11; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T046","rational",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=opt::pow(v2,0.5); const Real v4=v1 / v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(v3,0.5); const Real v5=v1 * v4; const Real v6=opt::pow(v3,-0.5); const Real v7=0.5 * v6; const Real v8=v7 * v1; const Real v9=v2 * v8; const Real v10=v5 - v9; const Real v11=v4 * v4; const Real v12=v10 / v11; return v12; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T047","rational",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,4.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(v3,2.0); const Real v5=v1 / v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(v4,2.0); const Real v6=v2 * v5; const Real v7=opt::pow(t,4.0); const Real v8=2.0 * v4; const Real v9=t + t; const Real v10=v8 * v9; const Real v11=v7 * v10; const Real v12=v6 - v11; const Real v13=v5 * v5; const Real v14=v12 / v13; return v14; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T048","rational",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,8.0); const Real v2=opt::pow(t,6.0); const Real v3=1.0 + v2; const Real v4=v1 / v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,7.0); const Real v2=8.0 * v1; const Real v3=opt::pow(t,6.0); const Real v4=1.0 + v3; const Real v5=v2 * v4; const Real v6=opt::pow(t,8.0); const Real v7=opt::pow(t,5.0); const Real v8=6.0 * v7; const Real v9=v6 * v8; const Real v10=v5 - v9; const Real v11=v4 * v4; const Real v12=v10 / v11; return v12; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T049","rational",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,6.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(v3,2.0); const Real v5=v1 / v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(v4,2.0); const Real v6=v2 * v5; const Real v7=opt::pow(t,6.0); const Real v8=2.0 * v4; const Real v9=t + t; const Real v10=v8 * v9; const Real v11=v7 * v10; const Real v12=v6 - v11; const Real v13=v5 * v5; const Real v14=v12 / v13; return v14; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T050","rational",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=v3 + v1; const Real v5=v1 / v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(t,4.0); const Real v6=v4 + v5; const Real v7=v2 * v6; const Real v8=t + t; const Real v9=v8 + v2; const Real v10=v5 * v9; const Real v11=v7 - v10; const Real v12=v6 * v6; const Real v13=v11 / v12; return v13; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T051","rational",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 * v2; const Real v4=opt::pow(t,4.0); const Real v5=v2 + v4; const Real v6=v3 / v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=v1 * v3; const Real v5=v2 * v1; const Real v6=v4 + v5; const Real v7=opt::pow(t,4.0); const Real v8=v3 + v7; const Real v9=v6 * v8; const Real v10=v2 * v3; const Real v11=opt::pow(t,3.0); const Real v12=4.0 * v11; const Real v13=v1 + v12; const Real v14=v10 * v13; const Real v15=v9 - v14; const Real v16=v8 * v8; const Real v17=v15 / v16; return v17; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T052","rational",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,6.0); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::pow(t,4.0); const Real v5=v3 + v4; const Real v6=v5 + v1; const Real v7=v1 / v6; return v7; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::pow(t,4.0); const Real v6=v4 + v5; const Real v7=opt::pow(t,6.0); const Real v8=v6 + v7; const Real v9=v2 * v8; const Real v10=t + t; const Real v11=opt::pow(t,3.0); const Real v12=4.0 * v11; const Real v13=v10 + v12; const Real v14=v13 + v2; const Real v15=v7 * v14; const Real v16=v9 - v15; const Real v17=v8 * v8; const Real v18=v16 / v17; return v18; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T053","exp",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::expm1(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::exp(v1); const Real v3=t + t; const Real v4=v2 * v3; return v4; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T054","exp",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=0.0 - t; const Real v2=v1 * t; const Real v3=opt::exp(v2); const Real v4=1.0 - v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=0.0 - t; const Real v2=v1 * t; const Real v3=opt::exp(v2); const Real v4=0.0 - 1.0; const Real v5=v4 * t; const Real v6=v5 + v1; const Real v7=v3 * v6; const Real v8=0.0 - v7; return v8; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T055","exp",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=opt::expm1(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=opt::exp(v1); const Real v3=opt::pow(t,3.0); const Real v4=4.0 * v3; const Real v5=v2 * v4; return v5; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T056","exp",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::expm1(v1); const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::exp(v1); const Real v3=t + t; const Real v4=v2 * v3; const Real v5=opt::pow(t,3.0); const Real v6=4.0 * v5; const Real v7=v4 + v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T057","exp",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::exp(v1); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=t * t; const Real v3=opt::exp(v2); const Real v4=v1 * v3; const Real v5=v3 * v1; const Real v6=v2 * v5; const Real v7=v4 + v6; return v7; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T058","exp",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,4.0); const Real v2=t * t; const Real v3=opt::exp(v2); const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=t * t; const Real v4=opt::exp(v3); const Real v5=v2 * v4; const Real v6=opt::pow(t,4.0); const Real v7=t + t; const Real v8=v4 * v7; const Real v9=v6 * v8; const Real v10=v5 + v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T059","exp",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=opt::expm1(v1); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=t * t; const Real v3=opt::expm1(v2); const Real v4=v1 * v3; const Real v5=opt::exp(v2); const Real v6=v5 * v1; const Real v7=v2 * v6; const Real v8=v4 + v7; return v8; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T060","exp",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=0.0 - v1; const Real v3=opt::exp(v2); const Real v4=1.0 - v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,4.0); const Real v2=0.0 - v1; const Real v3=opt::exp(v2); const Real v4=opt::pow(t,3.0); const Real v5=4.0 * v4; const Real v6=0.0 - v5; const Real v7=v3 * v6; const Real v8=0.0 - v7; return v8; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T061","exp",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=v1 + 1.0; const Real v3=opt::pow(t,6.0); const Real v4=0.0 - v3; const Real v5=opt::exp(v4); const Real v6=v2 - v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=opt::pow(t,6.0); const Real v3=0.0 - v2; const Real v4=opt::exp(v3); const Real v5=opt::pow(t,5.0); const Real v6=6.0 * v5; const Real v7=0.0 - v6; const Real v8=v4 * v7; const Real v9=v1 - v8; return v9; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T062","exp",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=opt::expm1(v3); return v4; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=opt::exp(v3); const Real v5=t + t; const Real v6=v5 * v2; const Real v7=v1 * v5; const Real v8=v6 - v7; const Real v9=v2 * v2; const Real v10=v8 / v9; const Real v11=v4 * v10; return v11; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T063","log",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::log1p(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=1.0 / v2; const Real v4=t + t; const Real v5=v3 * v4; return v5; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T064","log",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,4.0); const Real v2=opt::log1p(v1); return v2; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,4.0); const Real v2=1.0 + v1; const Real v3=1.0 / v2; const Real v4=opt::pow(t,3.0); const Real v5=4.0 * v4; const Real v6=v3 * v5; return v6; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T065","log",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; const Real v4=opt::log1p(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=t + t; const Real v7=opt::pow(t,3.0); const Real v8=4.0 * v7; const Real v9=v6 + v8; const Real v10=v5 * v9; return v10; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T066","log",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=opt::log1p(v2); return v3; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=1.0 + v1; const Real v6=1.0 / v5; const Real v7=t + t; const Real v8=v6 * v7; const Real v9=v4 * v8; return v9; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T067","log",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=opt::pow(v2,2.0); return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=2.0 * v2; const Real v4=1.0 + v1; const Real v5=1.0 / v4; const Real v6=t + t; const Real v7=v5 * v6; const Real v8=v3 * v7; return v8; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T068","log",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=t * t; const Real v3=opt::log1p(v2); const Real v4=v1 * v3; const Real v5=1.0 + v2; const Real v6=1.0 / v5; const Real v7=v6 * v1; const Real v8=v2 * v7; const Real v9=v4 + v8; return v9; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T069","log",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=opt::pow(t,6.0); const Real v3=opt::log1p(v2); const Real v4=v1 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=opt::pow(t,6.0); const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=opt::pow(t,5.0); const Real v6=6.0 * v5; const Real v7=v4 * v6; const Real v8=v1 + v7; return v8; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T070","log",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=opt::log1p(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=t + t; const Real v7=v6 * v2; const Real v8=v1 * v6; const Real v9=v7 - v8; const Real v10=v2 * v2; const Real v11=v9 / v10; const Real v12=v5 * v11; return v12; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T071","log",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::exp(v1); const Real v3=v1 * v2; const Real v4=opt::log1p(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::exp(v1); const Real v3=v1 * v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=t + t; const Real v7=v6 * v2; const Real v8=v2 * v6; const Real v9=v1 * v8; const Real v10=v7 + v9; const Real v11=v5 * v10; return v11; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T072","log",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,4.0); const Real v2=opt::log1p(v1); const Real v3=opt::pow(v2,3.0); return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::pow(t,4.0); const Real v2=opt::log1p(v1); const Real v3=opt::pow(v2,2.0); const Real v4=3.0 * v3; const Real v5=1.0 + v1; const Real v6=1.0 / v5; const Real v7=opt::pow(t,3.0); const Real v8=4.0 * v7; const Real v9=v6 * v8; const Real v10=v4 * v9; return v10; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T073","hyperbolic",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sinh(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sinh(t); const Real v2=2.0 * v1; const Real v3=opt::cosh(t); const Real v4=v2 * v3; return v4; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T074","hyperbolic",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::cosh(t); const Real v2=v1 - 1.0; return v2; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::sinh(t); return v1; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T075","hyperbolic",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::tanh(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::tanh(t); const Real v2=2.0 * v1; const Real v3=v1 * v1; const Real v4=1.0 - v3; const Real v5=v2 * v4; return v5; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T076","hyperbolic",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::asinh(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::asinh(t); const Real v2=2.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=opt::sqrt(v4); const Real v6=1.0 / v5; const Real v7=v2 * v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T077","hyperbolic",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=opt::cosh(t); const Real v3=t * v2; const Real v4=v1 + v3; return v4; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T078","hyperbolic",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::tanh(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::tanh(t); const Real v2=v1 * v1; const Real v3=1.0 - v2; const Real v4=t * v3; const Real v5=v1 + v4; return v5; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T079","hyperbolic",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::asinh(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::asinh(t); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=opt::sqrt(v3); const Real v5=1.0 / v4; const Real v6=t * v5; const Real v7=v1 + v6; return v7; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T080","hyperbolic",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::tanh(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::tanh(v1); const Real v3=v2 * v2; const Real v4=1.0 - v3; const Real v5=t + t; const Real v6=v4 * v5; return v6; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T081","hyperbolic",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::sinh(v1); const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::cosh(v1); const Real v3=t + t; const Real v4=v2 * v3; const Real v5=opt::pow(t,3.0); const Real v6=4.0 * v5; const Real v7=v4 + v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T082","hyperbolic",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::cosh(t); const Real v2=opt::log(v1); return v2; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::cosh(t); const Real v2=1.0 / v1; const Real v3=opt::sinh(t); const Real v4=v2 * v3; return v4; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T083","trig",-0.625,2.0,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sin(t); const Real v2=2.0 * v1; const Real v3=opt::cos(t); const Real v4=v2 * v3; return v4; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T084","trig",-1.5,1.125,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::tan(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::tan(t); const Real v2=2.0 * v1; const Real v3=v1 * v1; const Real v4=1.0 + v3; const Real v5=v2 * v4; return v5; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T085","trig",-0.375,2.25,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::cos(t); const Real v2=1.0 - v1; return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::sin(t); const Real v2=0.0 - v1; const Real v3=0.0 - v2; return v3; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T086","trig",-1.125,1.5,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::sin(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::sin(t); const Real v2=opt::cos(t); const Real v3=t * v2; const Real v4=v1 + v3; return v4; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T087","trig",-1.625,1.0,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::tan(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::tan(t); const Real v2=v1 * v1; const Real v3=1.0 + v2; const Real v4=t * v3; const Real v5=v1 + v4; return v5; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T088","trig",-0.625,2.0,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,4.0); const Real v3=t * t; const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,3.0); const Real v3=4.0 * v2; const Real v4=opt::cos(t); const Real v5=v3 * v4; const Real v6=t + t; const Real v7=v5 + v6; return v7; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T089","trig",-1.5,1.125,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::sin(t); const Real v2=opt::tan(t); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::cos(t); const Real v2=opt::tan(t); const Real v3=v1 * v2; const Real v4=opt::sin(t); const Real v5=v2 * v2; const Real v6=1.0 + v5; const Real v7=v4 * v6; const Real v8=v3 + v7; return v8; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T090","trig",-0.375,2.25,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,2.0); const Real v3=opt::cos(t); const Real v4=opt::pow(v3,2.0); const Real v5=1.0 + v4; const Real v6=v2 / v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::sin(t); const Real v2=2.0 * v1; const Real v3=opt::cos(t); const Real v4=v2 * v3; const Real v5=opt::pow(v3,2.0); const Real v6=1.0 + v5; const Real v7=v4 * v6; const Real v8=opt::pow(v1,2.0); const Real v9=2.0 * v3; const Real v10=0.0 - v1; const Real v11=v9 * v10; const Real v12=v8 * v11; const Real v13=v7 - v12; const Real v14=v6 * v6; const Real v15=v13 / v14; return v15; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T091","trig",-1.125,1.5,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=opt::cos(t); const Real v3=1.0 - v2; const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=opt::cos(t); const Real v3=1.0 - v2; const Real v4=v1 * v3; const Real v5=t * t; const Real v6=opt::sin(t); const Real v7=0.0 - v6; const Real v8=0.0 - v7; const Real v9=v5 * v8; const Real v10=v4 + v9; return v10; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T092","trig",-1.625,1.0,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,2.0); const Real v3=opt::expm1(v2); return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sin(t); const Real v2=opt::pow(v1,2.0); const Real v3=opt::exp(v2); const Real v4=2.0 * v1; const Real v5=opt::cos(t); const Real v6=v4 * v5; const Real v7=v3 * v6; return v7; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T093","inverse",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::atan(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::atan(t); const Real v2=2.0 * v1; const Real v3=t * t; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=v2 * v5; return v6; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T094","inverse",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::atan(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::atan(t); const Real v2=t * t; const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=t * v4; const Real v6=v1 + v5; return v6; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T095","inverse",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=opt::atan(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=v1 * v1; const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=t + t; const Real v6=v4 * v5; return v6; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T096","inverse",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,4.0); const Real v2=opt::atan(v1); return v2; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::pow(t,4.0); const Real v2=v1 * v1; const Real v3=1.0 + v2; const Real v4=1.0 / v3; const Real v5=opt::pow(t,3.0); const Real v6=4.0 * v5; const Real v7=v4 * v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T097","inverse",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::atan(t); const Real v2=opt::pow(v1,4.0); const Real v3=opt::pow(t,6.0); const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::atan(t); const Real v2=opt::pow(v1,3.0); const Real v3=4.0 * v2; const Real v4=t * t; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=v3 * v6; const Real v8=opt::pow(t,5.0); const Real v9=6.0 * v8; const Real v10=v7 + v9; return v10; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T098","inverse",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=opt::atan(v2); return v3; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=opt::log1p(v1); const Real v3=v2 * v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=1.0 + v1; const Real v7=1.0 / v6; const Real v8=t + t; const Real v9=v7 * v8; const Real v10=v5 * v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T099","inverse",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t * t; const Real v2=opt::atan(v1); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=t + t; const Real v2=t * t; const Real v3=opt::atan(v2); const Real v4=v1 * v3; const Real v5=v2 * v2; const Real v6=1.0 + v5; const Real v7=1.0 / v6; const Real v8=v7 * v1; const Real v9=v2 * v8; const Real v10=v4 + v9; return v10; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T100","inverse",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=opt::atan(v3); return v4; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=t * t; const Real v2=1.0 + v1; const Real v3=v1 / v2; const Real v4=v3 * v3; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=t + t; const Real v8=v7 * v2; const Real v9=v1 * v7; const Real v10=v8 - v9; const Real v11=v2 * v2; const Real v12=v10 / v11; const Real v13=v6 * v12; return v13; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T101","inverse",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::atan(t); const Real v2=opt::asinh(v1); const Real v3=opt::pow(v2,2.0); return v3; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::atan(t); const Real v2=opt::asinh(v1); const Real v3=2.0 * v2; const Real v4=v1 * v1; const Real v5=1.0 + v4; const Real v6=opt::sqrt(v5); const Real v7=1.0 / v6; const Real v8=t * t; const Real v9=1.0 + v8; const Real v10=1.0 / v9; const Real v11=v7 * v10; const Real v12=v3 * v11; return v12; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T102","inverse",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=opt::atan(v1); const Real v3=opt::pow(v2,2.0); return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::sinh(t); const Real v2=opt::atan(v1); const Real v3=2.0 * v2; const Real v4=v1 * v1; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=opt::cosh(t); const Real v8=v6 * v7; const Real v9=v3 * v8; return v9; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T103","narrow",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=10000.0 * t; const Real v2=v1 * t; const Real v3=1.0 + v2; const Real v4=opt::sqrt(v3); const Real v5=v4 - 1.0; return v5; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=10000.0 * t; const Real v2=v1 * t; const Real v3=1.0 + v2; const Real v4=opt::sqrt(v3); const Real v5=0.5 / v4; const Real v6=v1 + v1; const Real v7=v5 * v6; return v7; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T104","narrow",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=1000000.0 * t; const Real v2=v1 * t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=opt::log1p(v4); return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=1000000.0 * t; const Real v2=v1 * t; const Real v3=opt::pow(t,4.0); const Real v4=v2 + v3; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=v1 + v1; const Real v8=opt::pow(t,3.0); const Real v9=4.0 * v8; const Real v10=v7 + v9; const Real v11=v6 * v10; return v11; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T105","narrow",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=100000.0 * t; const Real v2=v1 * t; const Real v3=opt::atan(v2); const Real v4=t * t; const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=100000.0 * t; const Real v2=v1 * t; const Real v3=v2 * v2; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=v1 + v1; const Real v7=v5 * v6; const Real v8=t + t; const Real v9=v7 + v8; return v9; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T106","narrow",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=10000.0 * t; const Real v2=v1 * t; const Real v3=t * t; const Real v4=opt::expm1(v3); const Real v5=v2 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=10000.0 * t; const Real v2=v1 + v1; const Real v3=t * t; const Real v4=opt::exp(v3); const Real v5=t + t; const Real v6=v4 * v5; const Real v7=v2 + v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T107","narrow",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=v1 + 1e-12; const Real v3=opt::sqrt(v2); const Real v4=v1 + v3; const Real v5=v4 - 1e-06; return v5; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=t * t; const Real v3=v2 + 1e-12; const Real v4=opt::sqrt(v3); const Real v5=0.5 / v4; const Real v6=v5 * v1; const Real v7=v1 + v6; return v7; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T108","narrow",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,4.0); const Real v2=opt::pow(t,6.0); const Real v3=10000.0 * v2; const Real v4=opt::log1p(v3); const Real v5=v1 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=opt::pow(t,6.0); const Real v4=10000.0 * v3; const Real v5=1.0 + v4; const Real v6=1.0 / v5; const Real v7=opt::pow(t,5.0); const Real v8=6.0 * v7; const Real v9=10000.0 * v8; const Real v10=v6 * v9; const Real v11=v2 + v10; return v11; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T109","narrow",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=100.0 * t; const Real v2=opt::tanh(v1); const Real v3=opt::pow(v2,2.0); const Real v4=t * t; const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=100.0 * t; const Real v2=opt::tanh(v1); const Real v3=2.0 * v2; const Real v4=v2 * v2; const Real v5=1.0 - v4; const Real v6=v5 * 100.0; const Real v7=v3 * v6; const Real v8=t + t; const Real v9=v7 + v8; return v9; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T110","narrow",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=10000.0 * t; const Real v2=v1 * t; const Real v3=opt::log1p(v2); const Real v4=opt::pow(v3,2.0); const Real v5=opt::pow(t,6.0); const Real v6=v4 + v5; return v6; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=10000.0 * t; const Real v2=v1 * t; const Real v3=opt::log1p(v2); const Real v4=2.0 * v3; const Real v5=1.0 + v2; const Real v6=1.0 / v5; const Real v7=v1 + v1; const Real v8=v6 * v7; const Real v9=v4 * v8; const Real v10=opt::pow(t,5.0); const Real v11=6.0 * v10; const Real v12=v9 + v11; return v12; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T111","narrow",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=100000.0 * t; const Real v2=opt::atan(v1); const Real v3=t * v2; const Real v4=opt::pow(t,4.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=100000.0 * t; const Real v2=opt::atan(v1); const Real v3=v1 * v1; const Real v4=1.0 + v3; const Real v5=1.0 / v4; const Real v6=v5 * 100000.0; const Real v7=t * v6; const Real v8=v2 + v7; const Real v9=opt::pow(t,3.0); const Real v10=4.0 * v9; const Real v11=v8 + v10; return v11; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T112","narrow",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=1e-10 + v1; const Real v3=v1 / v2; const Real v4=opt::pow(t,4.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=t * t; const Real v3=1e-10 + v2; const Real v4=v1 * v3; const Real v5=v2 * v1; const Real v6=v4 - v5; const Real v7=v3 * v3; const Real v8=v6 / v7; const Real v9=opt::pow(t,3.0); const Real v10=4.0 * v9; const Real v11=v8 + v10; return v11; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T113","asymmetric",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::expm1(t); const Real v2=v1 - t; return v2; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::exp(t); const Real v2=v1 - 1.0; return v2; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T114","asymmetric",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=0.0 - t; const Real v2=opt::expm1(v1); const Real v3=v2 + t; return v3; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=0.0 - t; const Real v2=opt::exp(v1); const Real v3=0.0 - 1.0; const Real v4=v2 * v3; const Real v5=v4 + 1.0; return v5; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T115","asymmetric",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::expm1(t); const Real v2=t * v1; return v2; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::expm1(t); const Real v2=opt::exp(t); const Real v3=t * v2; const Real v4=v1 + v3; return v4; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T116","asymmetric",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::expm1(t); const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::expm1(t); const Real v2=2.0 * v1; const Real v3=opt::exp(t); const Real v4=v2 * v3; return v4; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T117","asymmetric",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::expm1(t); const Real v2=opt::pow(v1,4.0); const Real v3=t * t; const Real v4=v2 + v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::expm1(t); const Real v2=opt::pow(v1,3.0); const Real v3=4.0 * v2; const Real v4=opt::exp(t); const Real v5=v3 * v4; const Real v6=t + t; const Real v7=v5 + v6; return v7; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T118","asymmetric",-0.875,2.625,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t * t; const Real v2=t / 2.0; const Real v3=opt::exp(v2); const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=t + t; const Real v2=t / 2.0; const Real v3=opt::exp(v2); const Real v4=v1 * v3; const Real v5=t * t; const Real v6=2.0 * 2.0; const Real v7=2.0 / v6; const Real v8=v3 * v7; const Real v9=v5 * v8; const Real v10=v4 + v9; return v10; },
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T119","asymmetric",-1.75,1.75,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,4.0); const Real v2=0.0 - t; const Real v3=opt::exp(v2); const Real v4=v1 * v3; return v4; },
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::pow(t,3.0); const Real v2=4.0 * v1; const Real v3=0.0 - t; const Real v4=opt::exp(v3); const Real v5=v2 * v4; const Real v6=opt::pow(t,4.0); const Real v7=0.0 - 1.0; const Real v8=v4 * v7; const Real v9=v6 * v8; const Real v10=v5 + v9; return v10; },
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T120","asymmetric",-0.625,2.875,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,6.0); const Real v2=opt::exp(t); const Real v3=v1 * v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::pow(t,5.0); const Real v2=6.0 * v1; const Real v3=opt::exp(t); const Real v4=v2 * v3; const Real v5=opt::pow(t,6.0); const Real v6=v5 * v3; const Real v7=v4 + v6; return v7; },
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T121","asymmetric",-1.375,2.125,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t * t; const Real v2=3.0 + t; const Real v3=v1 / v2; return v3; },
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=t + t; const Real v2=3.0 + t; const Real v3=v1 * v2; const Real v4=t * t; const Real v5=v3 - v4; const Real v6=v2 * v2; const Real v7=v5 / v6; return v7; },
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T122","asymmetric",-1.875,1.625,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t * t; const Real v2=3.0 - t; const Real v3=v1 / v2; return v3; },
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=t + t; const Real v2=3.0 - t; const Real v3=v1 * v2; const Real v4=t * t; const Real v5=0.0 - 1.0; const Real v6=v4 * v5; const Real v7=v3 - v6; const Real v8=v2 * v2; const Real v9=v7 / v8; return v9; },
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T123","kink",-0.375,1.875,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::abs(t); return v1; },
        nullptr,
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T124","kink",-1.25,1.0,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::abs(t); const Real v2=t * t; const Real v3=v1 + v2; return v3; },
        nullptr,
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T125","kink",-0.125,2.125,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::abs(t); const Real v2=opt::pow(t,4.0); const Real v3=v1 + v2; return v3; },
        nullptr,
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T126","kink",-0.875,1.375,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::abs(t); const Real v2=t / 2.0; const Real v3=v1 + v2; return v3; },
        nullptr,
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T127","kink",-1.375,0.875,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::abs(t); const Real v2=opt::sin(t); const Real v3=opt::pow(v2,2.0); const Real v4=v1 + v3; return v4; },
        nullptr,
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T128","kink",-0.375,1.875,
        [](Real x)->Real { const Real t=x-(0.625); const Real v1=opt::abs(t); const Real v2=opt::log1p(v1); return v2; },
        nullptr,
        {{0.625,0.625}},0.0,{},true});
    out.push_back(Problem{"T129","kink",-1.25,1.0,
        [](Real x)->Real { const Real t=x-(-0.25); const Real v1=opt::abs(t); const Real v2=opt::sqrt(v1); return v2; },
        nullptr,
        {{-0.25,-0.25}},0.0,{},true});
    out.push_back(Problem{"T130","kink",-0.125,2.125,
        [](Real x)->Real { const Real t=x-(0.875); const Real v1=opt::abs(t); const Real v2=opt::expm1(v1); return v2; },
        nullptr,
        {{0.875,0.875}},0.0,{},true});
    out.push_back(Problem{"T131","kink",-0.875,1.375,
        [](Real x)->Real { const Real t=x-(0.125); const Real v1=opt::abs(t); const Real v2=1.0 + v1; const Real v3=v1 / v2; return v3; },
        nullptr,
        {{0.125,0.125}},0.0,{},true});
    out.push_back(Problem{"T132","kink",-1.375,0.875,
        [](Real x)->Real { const Real t=x-(-0.375); const Real v1=opt::abs(t); const Real v2=2.0 + t; const Real v3=t * t; const Real v4=v2 + v3; const Real v5=v1 * v4; return v5; },
        nullptr,
        {{-0.375,-0.375}},0.0,{},true});
    out.push_back(Problem{"T133","edge",0.0,3.0,
        [](Real x)->Real {  return x; },
        [](Real)->Real {  return 1.0; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T134","edge",-2.0,1.0,
        [](Real x)->Real { const Real v0=0.0 - x; return v0; },
        [](Real)->Real { const Real v0=0.0 - 1.0; return v0; },
        {{1.0,1.0}},-1,{},true});
    out.push_back(Problem{"T135","edge",-1.0,2.0,
        [](Real x)->Real { const Real v0=opt::exp(x); return v0; },
        [](Real x)->Real { const Real v0=opt::exp(x); return v0; },
        {{-1.0,-1.0}},0.36787944117144233,{},true});
    out.push_back(Problem{"T136","edge",0.5,4.0,
        [](Real x)->Real { const Real v0=opt::log(x); return v0; },
        [](Real x)->Real { const Real v0=1.0 / x; return v0; },
        {{0.5,0.5}},-0.6931471805599453,{},true});
    out.push_back(Problem{"T137","edge",1.0,4.0,
        [](Real x)->Real { const Real v0=1.0 / x; return v0; },
        [](Real x)->Real { const Real v0=0.0 - 1.0; const Real v1=x * x; const Real v2=v0 / v1; return v2; },
        {{4.0,4.0}},0.25,{},true});
    out.push_back(Problem{"T138","edge",0.25,2.0,
        [](Real x)->Real { const Real v0=opt::sqrt(x); return v0; },
        [](Real x)->Real { const Real v0=opt::sqrt(x); const Real v1=0.5 / v0; return v1; },
        {{0.25,0.25}},0.5,{},true});
    out.push_back(Problem{"T139","edge",-2.0,1.0,
        [](Real x)->Real { const Real v0=opt::pow(x,3.0); return v0; },
        [](Real x)->Real { const Real v0=opt::pow(x,2.0); const Real v1=3.0 * v0; return v1; },
        {{-2.0,-2.0}},-8,{},true});
    out.push_back(Problem{"T140","edge",-1.0,2.0,
        [](Real x)->Real { const Real v0=opt::pow(x,5.0); const Real v1=0.0 - v0; return v1; },
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=5.0 * v0; const Real v2=0.0 - v1; return v2; },
        {{2.0,2.0}},-32,{},true});
    out.push_back(Problem{"T141","edge",-1.0,2.0,
        [](Real x)->Real { const Real v0=opt::atan(x); return v0; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=1.0 + v0; const Real v2=1.0 / v1; return v2; },
        {{-1.0,-1.0}},-0.7853981633974483,{},true});
    out.push_back(Problem{"T142","edge",-2.0,1.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=x + v0; return v1; },
        [](Real x)->Real { const Real v0=opt::cos(x); const Real v1=1.0 + v0; return v1; },
        {{-2.0,-2.0}},-2.909297426825682,{},true});
    out.push_back(Problem{"T143","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=1000000000000.0 + v0; return v1; },
        [](Real x)->Real { const Real v0=x + x; return v0; },
        {{0.0,0.0}},1000000000000.0,{},true});
    out.push_back(Problem{"T144","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=opt::expm1(v0); const Real v2=1000000000.0 + v1; return v2; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=opt::exp(v0); const Real v2=x + x; const Real v3=v1 * v2; return v3; },
        {{0.0,0.0}},1000000000.0,{},true});
    out.push_back(Problem{"T145","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=opt::log1p(v0); const Real v2=100000000.0 + v1; return v2; },
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=1.0 + v0; const Real v2=1.0 / v1; const Real v3=opt::pow(x,3.0); const Real v4=4.0 * v3; const Real v5=v2 * v4; return v5; },
        {{0.0,0.0}},100000000.0,{},true});
    out.push_back(Problem{"T146","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=1e-18 * x; const Real v1=v0 * x; const Real v2=opt::pow(x,8.0); const Real v3=v1 + v2; const Real v4=opt::pow(x,12.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real v0=1e-18 * x; const Real v1=v0 + v0; const Real v2=opt::pow(x,7.0); const Real v3=8.0 * v2; const Real v4=v1 + v3; const Real v5=opt::pow(x,11.0); const Real v6=12.0 * v5; const Real v7=v4 + v6; return v7; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T147","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=1e-12 * x; const Real v1=v0 * x; const Real v2=opt::pow(x,6.0); const Real v3=1.0 + v2; const Real v4=x * x; const Real v5=opt::atan(v4); const Real v6=v3 + v5; const Real v7=v1 * v6; return v7; },
        [](Real x)->Real { const Real v0=1e-12 * x; const Real v1=v0 + v0; const Real v2=opt::pow(x,6.0); const Real v3=1.0 + v2; const Real v4=x * x; const Real v5=opt::atan(v4); const Real v6=v3 + v5; const Real v7=v1 * v6; const Real v8=v0 * x; const Real v9=opt::pow(x,5.0); const Real v10=6.0 * v9; const Real v11=v4 * v4; const Real v12=1.0 + v11; const Real v13=1.0 / v12; const Real v14=x + x; const Real v15=v13 * v14; const Real v16=v10 + v15; const Real v17=v8 * v16; const Real v18=v7 + v17; return v18; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T148","scale",-1.5,2.0,
        [](Real x)->Real { const Real v0=1000000000000.0 * x; const Real v1=v0 * x; const Real v2=opt::pow(x,4.0); const Real v3=v1 + v2; const Real v4=opt::pow(x,14.0); const Real v5=v3 + v4; return v5; },
        [](Real x)->Real { const Real v0=1000000000000.0 * x; const Real v1=v0 + v0; const Real v2=opt::pow(x,3.0); const Real v3=4.0 * v2; const Real v4=v1 + v3; const Real v5=opt::pow(x,13.0); const Real v6=14.0 * v5; const Real v7=v4 + v6; return v7; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T149","plateau",-2.0,1.5,
        [](Real x)->Real { const Real v0=x - 0.25; const Real v1=opt::abs(v0); const Real v2=x + 0.25; const Real v3=opt::abs(v2); const Real v4=v1 + v3; const Real v5=v4 - 0.5; const Real v6=opt::pow(v5,2.0); return v6; },
        nullptr,
        {{-0.25,0.25}},0,{},true});
    out.push_back(Problem{"T150","plateau",-1.0,3.0,
        [](Real x)->Real { const Real v0=opt::abs(x); const Real v1=x - 1.0; const Real v2=opt::abs(v1); const Real v3=v0 + v2; return v3; },
        nullptr,
        {{0.0,1.0}},1,{},true});
    out.push_back(Problem{"T151","multiple",0.0,12.566370614359172,
        [](Real x)->Real { const Real v0=opt::sin(x); return v0; },
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        {{4.71238898038469,4.71238898038469},{10.995574287564276,10.995574287564276}},-1,{0.0},false});
    out.push_back(Problem{"T152","isolated",3.141592653589793,6.283185307179586,
        [](Real x)->Real { const Real v0=opt::sin(x); return v0; },
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        {{4.71238898038469,4.71238898038469}},-1,{},true});
    out.push_back(Problem{"T153","isolated",9.42477796076938,12.566370614359172,
        [](Real x)->Real { const Real v0=opt::sin(x); return v0; },
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        {{10.995574287564276,10.995574287564276}},-1,{},true});
    out.push_back(Problem{"T154","multiple",-2.0,3.0,
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=v0 / 4.0; const Real v2=opt::pow(x,3.0); const Real v3=v2 / 3.0; const Real v4=v1 - v3; const Real v5=x * x; const Real v6=v4 - v5; return v6; },
        [](Real x)->Real { const Real v0=opt::pow(x,3.0); const Real v1=4.0 * v0; const Real v2=v1 * 4.0; const Real v3=4.0 * 4.0; const Real v4=v2 / v3; const Real v5=opt::pow(x,2.0); const Real v6=3.0 * v5; const Real v7=v6 * 3.0; const Real v8=3.0 * 3.0; const Real v9=v7 / v8; const Real v10=v4 - v9; const Real v11=x + x; const Real v12=v10 - v11; return v12; },
        {{2.0,2.0}},-2.6666666666666665,{-1.0},false});
    out.push_back(Problem{"T155","isolated",-2.0,0.0,
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=v0 / 4.0; const Real v2=opt::pow(x,3.0); const Real v3=v2 / 3.0; const Real v4=v1 - v3; const Real v5=x * x; const Real v6=v4 - v5; return v6; },
        [](Real x)->Real { const Real v0=opt::pow(x,3.0); const Real v1=4.0 * v0; const Real v2=v1 * 4.0; const Real v3=4.0 * 4.0; const Real v4=v2 / v3; const Real v5=opt::pow(x,2.0); const Real v6=3.0 * v5; const Real v7=v6 * 3.0; const Real v8=3.0 * 3.0; const Real v9=v7 / v8; const Real v10=v4 - v9; const Real v11=x + x; const Real v12=v10 - v11; return v12; },
        {{-1.0,-1.0}},-0.4166666666666667,{},true});
    out.push_back(Problem{"T156","isolated",0.0,3.0,
        [](Real x)->Real { const Real v0=opt::pow(x,4.0); const Real v1=v0 / 4.0; const Real v2=opt::pow(x,3.0); const Real v3=v2 / 3.0; const Real v4=v1 - v3; const Real v5=x * x; const Real v6=v4 - v5; return v6; },
        [](Real x)->Real { const Real v0=opt::pow(x,3.0); const Real v1=4.0 * v0; const Real v2=v1 * 4.0; const Real v3=4.0 * 4.0; const Real v4=v2 / v3; const Real v5=opt::pow(x,2.0); const Real v6=3.0 * v5; const Real v7=v6 * 3.0; const Real v8=3.0 * 3.0; const Real v9=v7 / v8; const Real v10=v4 - v9; const Real v11=x + x; const Real v12=v10 - v11; return v12; },
        {{2.0,2.0}},-2.6666666666666665,{},true});
    out.push_back(Problem{"T157","multiple",-2.0,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; return v4; },
        {{-1.0,-1.0},{1.0,1.0}},0,{},false});
    out.push_back(Problem{"T158","isolated",-2.0,0.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; return v4; },
        {{-1.0,-1.0}},0,{},true});
    out.push_back(Problem{"T159","isolated",0.0,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=opt::pow(v1,2.0); return v2; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 1.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; return v4; },
        {{1.0,1.0}},0,{},true});
    out.push_back(Problem{"T160","multiple",-6.283185307179586,6.283185307179586,
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=0.0 - v0; return v1; },
        {{-3.141592653589793,-3.141592653589793},{3.141592653589793,3.141592653589793}},-1,{},false});
    out.push_back(Problem{"T161","isolated",-6.283185307179586,0.0,
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=0.0 - v0; return v1; },
        {{-3.141592653589793,-3.141592653589793}},-1,{},true});
    out.push_back(Problem{"T162","isolated",0.0,6.283185307179586,
        [](Real x)->Real { const Real v0=opt::cos(x); return v0; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=0.0 - v0; return v1; },
        {{3.141592653589793,3.141592653589793}},-1,{},true});
    out.push_back(Problem{"T163","multiple",-4.0,4.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::pow(v0,2.0); return v1; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=2.0 * v0; const Real v2=opt::cos(x); const Real v3=v1 * v2; return v3; },
        {{-3.141592653589793,-3.141592653589793},{0.0,0.0},{3.141592653589793,3.141592653589793}},0,{},false});
    out.push_back(Problem{"T164","isolated",-4.0,-2.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::pow(v0,2.0); return v1; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=2.0 * v0; const Real v2=opt::cos(x); const Real v3=v1 * v2; return v3; },
        {{-3.141592653589793,-3.141592653589793}},0,{},true});
    out.push_back(Problem{"T165","isolated",-1.0,1.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::pow(v0,2.0); return v1; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=2.0 * v0; const Real v2=opt::cos(x); const Real v3=v1 * v2; return v3; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T166","isolated",2.0,4.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::pow(v0,2.0); return v1; },
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=2.0 * v0; const Real v2=opt::cos(x); const Real v3=v1 * v2; return v3; },
        {{3.141592653589793,3.141592653589793}},0,{},true});
    out.push_back(Problem{"T167","multiple",-3.0,3.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=opt::pow(v1,2.0); const Real v3=v2 * x; const Real v4=v3 * x; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=v4 * x; const Real v6=opt::pow(v1,2.0); const Real v7=v5 + v6; const Real v8=v7 * x; const Real v9=v6 * x; const Real v10=v8 + v9; return v10; },
        {{-2.0,-2.0},{0.0,0.0},{2.0,2.0}},0,{},false});
    out.push_back(Problem{"T168","isolated",-3.0,-1.5,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=opt::pow(v1,2.0); const Real v3=v2 * x; const Real v4=v3 * x; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=v4 * x; const Real v6=opt::pow(v1,2.0); const Real v7=v5 + v6; const Real v8=v7 * x; const Real v9=v6 * x; const Real v10=v8 + v9; return v10; },
        {{-2.0,-2.0}},0,{},true});
    out.push_back(Problem{"T169","isolated",-1.0,1.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=opt::pow(v1,2.0); const Real v3=v2 * x; const Real v4=v3 * x; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=v4 * x; const Real v6=opt::pow(v1,2.0); const Real v7=v5 + v6; const Real v8=v7 * x; const Real v9=v6 * x; const Real v10=v8 + v9; return v10; },
        {{0.0,0.0}},0,{},true});
    out.push_back(Problem{"T170","isolated",1.5,3.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=opt::pow(v1,2.0); const Real v3=v2 * x; const Real v4=v3 * x; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 4.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=v4 * x; const Real v6=opt::pow(v1,2.0); const Real v7=v5 + v6; const Real v8=v7 * x; const Real v9=v6 * x; const Real v10=v8 + v9; return v10; },
        {{2.0,2.0}},0,{},true});
    out.push_back(Problem{"T171","multiple",-2.0,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=opt::pow(v1,2.0); const Real v3=1.0 + v0; const Real v4=v2 * v3; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=1.0 + v0; const Real v6=v4 * v5; const Real v7=opt::pow(v1,2.0); const Real v8=v7 * v3; const Real v9=v6 + v8; return v9; },
        {{-1.4142135623730951,-1.4142135623730951},{1.4142135623730951,1.4142135623730951}},0,{},false});
    out.push_back(Problem{"T172","isolated",-2.0,0.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=opt::pow(v1,2.0); const Real v3=1.0 + v0; const Real v4=v2 * v3; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=1.0 + v0; const Real v6=v4 * v5; const Real v7=opt::pow(v1,2.0); const Real v8=v7 * v3; const Real v9=v6 + v8; return v9; },
        {{-1.4142135623730951,-1.4142135623730951}},0,{},true});
    out.push_back(Problem{"T173","isolated",0.0,2.0,
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=opt::pow(v1,2.0); const Real v3=1.0 + v0; const Real v4=v2 * v3; return v4; },
        [](Real x)->Real { const Real v0=x * x; const Real v1=v0 - 2.0; const Real v2=2.0 * v1; const Real v3=x + x; const Real v4=v2 * v3; const Real v5=1.0 + v0; const Real v6=v4 * v5; const Real v7=opt::pow(v1,2.0); const Real v8=v7 * v3; const Real v9=v6 + v8; return v9; },
        {{1.4142135623730951,1.4142135623730951}},0,{},true});
    out.push_back(Problem{"T174","multiple",-3.141592653589793,3.141592653589793,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::cos(x); const Real v2=v0 * v1; const Real v3=1.0 + v2; return v3; },
        [](Real x)->Real { const Real v0=opt::cos(x); const Real v1=v0 * v0; const Real v2=opt::sin(x); const Real v3=0.0 - v2; const Real v4=v2 * v3; const Real v5=v1 + v4; return v5; },
        {{-0.7853981633974483,-0.7853981633974483},{2.356194490192345,2.356194490192345}},0.5,{-3.141592653589793},false});
    out.push_back(Problem{"T175","isolated",-1.5707963267948966,0.0,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::cos(x); const Real v2=v0 * v1; const Real v3=1.0 + v2; return v3; },
        [](Real x)->Real { const Real v0=opt::cos(x); const Real v1=v0 * v0; const Real v2=opt::sin(x); const Real v3=0.0 - v2; const Real v4=v2 * v3; const Real v5=v1 + v4; return v5; },
        {{-0.7853981633974483,-0.7853981633974483}},0.5,{},true});
    out.push_back(Problem{"T176","isolated",1.5707963267948966,3.141592653589793,
        [](Real x)->Real { const Real v0=opt::sin(x); const Real v1=opt::cos(x); const Real v2=v0 * v1; const Real v3=1.0 + v2; return v3; },
        [](Real x)->Real { const Real v0=opt::cos(x); const Real v1=v0 * v0; const Real v2=opt::sin(x); const Real v3=0.0 - v2; const Real v4=v2 * v3; const Real v5=v1 + v4; return v5; },
        {{2.356194490192345,2.356194490192345}},0.5,{},true});
    return out;
}
} // пространство имён opt
