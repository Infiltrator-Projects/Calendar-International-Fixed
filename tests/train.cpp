// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/temporal_calendar.h>
using API=InfiltratrTemporalCalendarProvider;
using I=int64_t;
extern "C" const API *infiltratr_temporal_calendar_provider_v1() noexcept;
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
int main(){
    const auto p=infiltratr_temporal_calendar_provider_v1();
    for (int i=0;i<8192;++i) if(!exercise(p,i)) return 1;
}
