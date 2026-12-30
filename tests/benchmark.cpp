// SPDX-License-Identifier: GPL-3.0-or-later
#include "loader.hpp"
#include <ctime>
static uint64_t exercise(const API *p,int i) {
    char buf[512];
    size_t n=0;
    I j=2440588+(i*199)%35000, a=0;
    InfiltratrTemporalCalendarFields f{};
    if (!p->fields_from_jdn(p,j,&f) || !p->period_start(p,j,&a)
        || !p->format(p,j,InfiltratrTemporalCalendarDatePart(1+i%5),buf,sizeof buf,&n)) return 0;
    if (!p->add_periods(p,j,i%13-6,&a) || !p->add_years(p,a,i%3-1,&a)) return 0;
    return n+static_cast<unsigned>(f.day)+a+static_cast<unsigned char>(buf[0]);
}
static I now() {
    timespec ts;
    REQUIRE(!clock_gettime(CLOCK_THREAD_CPUTIME_ID,&ts));
    return ts.tv_sec*1000000000LL+ts.tv_nsec;
}
int main(int argc,char **argv){
    REQUIRE(argc==3);
    Plugin a(argv[1]),b(argv[2]);
    const API *impl[]={a.api,b.api};
    std::array<I,7> times[2]{};
    for (int r=0;r<8;++r) for (int i=0;i<2;++i) {
        int k=(i+r)%2;
        auto start=now();
        for(int j=0;j<4096;++j) REQUIRE(exercise(impl[k],j));
        if (r) times[k][r-1]=now()-start;
    }
    for(auto &row:times) std::sort(row.begin(),row.end());
    std::printf("Median thread ns per sample, baseline %.1f, candidate %.1f\n",
                times[0][3]/4096.,times[1][3]/4096.);
}
