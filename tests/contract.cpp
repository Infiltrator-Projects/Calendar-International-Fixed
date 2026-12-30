// SPDX-License-Identifier: GPL-3.0-or-later
// Forward construction of dates, with no access to the candidate's C++ model.
#include "loader.hpp"
#include <chrono>
#include <cmath>
#include <fstream>
using F = InfiltratrTemporalCalendarFields;
using Part = InfiltratrTemporalCalendarDatePart;
constexpr I low=-784350575245LL, high=784354017364LL;
constexpr int base=1;
I civil(int y,unsigned m,unsigned d) {
    using namespace std::chrono;
    return 2440588 + sys_days(year{y}/month{m}/day{d}).time_since_epoch().count();
}
bool leap(int y){return std::chrono::year(y).is_leap();}
struct Period {
    I start,year;
    int month,length,aux;
    bool special;
};
#include "rules.hpp"

std::string label(const API *p, I j,int part) {
    context=j;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,j,Part(part),b,cap,len);
    });
}
void compare(const API *p,I j,F expected) {
    context=j;
    F actual{};
    REQUIRE(p->fields_from_jdn(p,j,&actual));
    if (expected.year!=actual.year || expected.month!=actual.month ||
        expected.day!=actual.day || expected.auxiliary!=actual.auxiliary ||
        expected.special!=actual.special) {
        std::fprintf(stderr,"wanted %lld %d %d %d %d, received %lld %d %d %d %d\n",
          (long long)expected.year,expected.month,expected.day,expected.auxiliary,expected.special,
          (long long)actual.year,actual.month,actual.day,actual.auxiliary,actual.special);
        fail(__LINE__,"date fields");
    }
}
void boundaries(const API *p){
    for(I j:{low-1,high+1,INT64_MIN,INT64_MAX}){
        context=j;
        F f{41,42,43,44,true};
        I out=678;
        REQUIRE(!p->fields_from_jdn(p,j,&f) && f.year==41 && f.month==42 &&
                f.day==43 && f.auxiliary==44 && f.special);
        REQUIRE(!p->period_start(p,j,&out) && out==678);
        for(auto move:{p->add_periods,p->add_years})
            for(int amount:{INT32_MIN,0,INT32_MAX})
                REQUIRE(!move(p,j,amount,&out) && out==678);
        size_t n=8; char b='?';
        REQUIRE(!p->format(p,j,Part(5),&b,1,&n) && b=='?' && n==8);
    }
    for(I j:{low,high}){
        context=j;
        F f{};
        REQUIRE(p->fields_from_jdn(p,j,&f));
        REQUIRE(!p->fields_from_jdn(p,j,nullptr) && !p->period_start(p,j,nullptr));
        for(auto move:{p->add_periods,p->add_years}) {
            I out=1;
            REQUIRE(!move(p,j,0,nullptr));
            REQUIRE(move(p,j,0,&out) && out==j);
            REQUIRE(!move(p,j,j==low?-1:1,&out) && out==j);
        }
        for(int k=1;k<=5;++k) label(p,j,k);
        size_t n=7; char b='X';
        REQUIRE(!p->format(p,j,Part(0),&b,1,&n) && n==7 && b=='X');
    }
}
void run(const API *p,bool extended){
    std::vector<Period> rows;
    REQUIRE(label(p,2460676,5)=="Year Day, 2024");
    auto append=[&](I start,I year,int m,int len,int era=0,bool extra=false){
        REQUIRE(len>0 && len<=31);
        if (!rows.empty()) REQUIRE(start==rows.back().start+rows.back().length);
        rows.push_back({start,year,m,len,era,extra});
    };
    construct(append);
    REQUIRE(rows.size()>=12);
    I count=0;
    for(size_t i=0;i<rows.size();++i){
        auto a=rows[i];
        for(int d=0;d<a.length;++d) {
            I j=a.start+d;
            if(j<low || j>high) continue;
            F expected=fields(a,d);
            compare(p,j,expected);
            I b=0;
            REQUIRE(p->period_start(p,j,&b) && b==a.start);
            if (extended || !d || d+1==a.length) {
                for(int step:{-25,-13,-7,-1,0,1,7,13,25}){
                    I t=I(i)+step;
                    if(t<0 || t>=I(rows.size())) continue;
                    const auto &dest=rows[t];
                    I target=dest.start+std::min(d,dest.length-1);
                    if (target<low || target>high) continue;
                    REQUIRE(p->add_periods(p,j,step,&b) && b==target);
                }
                for(int delta:{-1,0,1}){
                    const auto t=year_target(rows,I(i),delta);
                    if(t<0 || t>=I(rows.size())) continue;
                    const auto &dest=rows[t];
                    I target=dest.start+std::min(d,dest.length-1);
                    if(target>=low && target<=high)
                        REQUIRE(p->add_years(p,j,delta,&b) && b==target);
                }
            }
            if (!d || (extended && d+1==a.length)){
                for(int k=1;k<=5;++k) label(p,j,k);
                if (!expected.special) REQUIRE(label(p,j,1)==std::to_string(expected.day));
            }
            ++count;
        }
    }
    REQUIRE(label(p,civil(2024,12,31),1)=="Y");
    REQUIRE(count>300);
    std::printf("international-fixed verified %lld calendar days in %zu periods, JDN %lld through %lld\n",
      (long long)count,rows.size(),(long long)rows.front().start,
      (long long)(rows.back().start+rows.back().length-1));
    if (extended) {
        concurrent([&](size_t i){
            auto a=rows[(i*17)%rows.size()];
            if(a.start>=low && a.start<=high) compare(p,a.start,fields(a,0));
        });
    }
}
#include "regression.hpp"

int main(int argc,char **argv){
    REQUIRE(argc==2 || (argc==3 && !std::strcmp(argv[2],"--model")));
    REQUIRE(!setenv("LANGUAGE","en",1));
    Plugin m(argv[1]);
    REQUIRE(m.info->kind==INFILTRATR_TEMPORAL_RESOURCE_CALENDAR);
    REQUIRE(!m.info->supports_seconds && !m.info->requires_latitude && !m.info->requires_longitude);
    REQUIRE(m.api->add_years && m.api->add_periods && m.api->period_start && m.api->fields_from_jdn);
    boundaries(m.api);
    regression(m.api);
    run(m.api,argc==3);
}
