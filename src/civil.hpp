// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "core.hpp"

namespace calendar {
// March starts a year of five-month blocks. A possible leap day is then
// always the final day of the final block, including for negative years.
template<bool gregorian = true>
constexpr Day civil(Day y, int m, int d = 1) {
    y -= m < 3;
    const int march = m < 3 ? m + 9 : m - 3;
    const Day common = 365*y + quotient(y,4) + (153*march+2)/5 + d - 1;
    if constexpr (gregorian)
        return 1721120 + common - quotient(y,100) + quotient(y,400);
    return 1721118 + common;
}
constexpr Date marchDate(Day y, int ordinal) {
    const int block = (5*ordinal + 2)/153;
    const int day = ordinal + 1 - (153*block+2)/5;
    const int m = block < 10 ? block + 3 : block - 9;
    return {y + (m<3),m,day,0,false};
}
template<bool gregorian = true>
constexpr Date split(Day j) {
    // Each valid input is bounded before this inverse is evaluated.
    constexpr int span = gregorian ? 146097 : 1461;
    const Day offset = j - (gregorian ? 1721120 : 1721118);
    Day y = quotient(offset,span) * (gregorian ? 400 : 4);
    int r = wrap(offset,span);
    if constexpr (gregorian) {
        const int century = lesser(3,r/36524);
        y += century * 100;
        r -= century * 36524;
        y += (r/1461) * 4;
        r %= 1461;
    }
    const int year = lesser(3,r/365);
    return marchDate(y + year,r - 365*year);
}
constexpr bool leap(Day y) {
    return y%4==0 && (y%100!=0 || y%400==0);
}
constexpr int monthDays(int m, bool intercalate) {
    if (m==2) return 28+intercalate;
    return 30+((m+(m>7))&1);
}
static_assert(civil(1970,1)==2440588 && civil<false>(1582,10,4)+1==civil(1582,10,15));
static_assert(split(civil(-400,2,29)).day==29 && split<false>(civil<false>(0,2,29)).year==0);
} // namespace calendar
