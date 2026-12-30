// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/temporal_calendar.h>
#include <cstdlib>
extern "C" const InfiltratrTemporalCalendarProvider* infiltratr_temporal_calendar_provider_v1() noexcept;
int main() {
    const auto* p=infiltratr_temporal_calendar_provider_v1();
    const char* languages[]={"en_AU","ko","zh","ar","am","he","fa","hi","th","de_DE.UTF-8","es_MX","fr","it","ja_JP","pt_BR","ru"};
    for(auto lang:languages) {
        if(setenv("LANGUAGE",lang,1))return 1;
        for(int i=0;i<350;++i) {
            const int64_t j=2440588+(i*73)%30000;
            char text[512];size_t n{};int64_t r{};InfiltratrTemporalCalendarFields fields{};
            if(!p->fields_from_jdn(p,j,&fields)||!p->period_start(p,j,&r)||
               !p->add_periods(p,j,i%25-12,&r)||!p->add_years(p,j,i%3-1,&r))return 1;
            for(int k=1;k<=5;k++)
                if(!p->format(p,j,InfiltratrTemporalCalendarDatePart(k),text,sizeof(text),&n)||!n)return 1;
        }
    }
    return 0;
}
