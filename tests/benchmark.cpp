// SPDX-License-Identifier: GPL-3.0-or-later
#include "module.hpp"
#include <algorithm>
#include <array>
#include <ctime>
#include <iomanip>

constexpr int count=4096;
using Timings=std::array<double,7>;
static int64_t now() {
    timespec ts{};
    CHECK(!clock_gettime(CLOCK_THREAD_CPUTIME_ID,&ts));
    return ts.tv_sec*INT64_C(1000000000)+ts.tv_nsec;
}
static double run(const API* p,int op) {
    Fields fields{};
    char text[512];
    int64_t result=0;
    size_t size=0;
    const auto begin=now();
    for (int i=0;i<count;++i) {
        const int64_t j=2440588+(i*73)%30000;
        const int amount=i%25-12;
        bool ok=false;
        switch (op) {
            case 0: ok=p->fields_from_jdn(p,j,&fields); break;
            case 1: ok=p->period_start(p,j,&result); break;
            case 2: ok=p->add_periods(p,j,amount,&result); break;
            case 3: ok=p->add_years(p,j,amount,&result); break;
            case 4: ok=p->format(p,j,Part(5),text,sizeof text,&size); break;
        }
        CHECK(ok);
    }
    return static_cast<double>(now()-begin)/count;
}
int main(int argc,char** argv) {
    CHECK(argc==3 && !setenv("LANGUAGE","en_AU",1));
    Module old(argv[1],"international-fixed","International Fixed Calendar"), current(argv[2],"international-fixed","International Fixed Calendar");
    const char* names[]={"fields","start","periods","years","full"};
    std::cout<<std::fixed<<std::setprecision(3);
    for (int op=0;op<5;++op) {
        Timings times[2]{};
        const API* api[]={old.p,current.p};
        for (auto p:api) (void)run(p,op);
        for (int i=0;i<7;++i) {
            const int a=i%2;
            times[a][i]=run(api[a],op);
            times[1-a][i]=run(api[1-a],op);
        }
        for (auto& group:times) std::sort(group.begin(),group.end());
        std::cout<<names[op]<<' '<<times[0][3]<<' '<<times[1][3]<<" ns/call "
                 <<times[0][3]/times[1][3]<<"x\n";
    }
}
