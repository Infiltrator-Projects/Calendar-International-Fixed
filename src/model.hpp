// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "civil.hpp"

namespace calendar {
inline constexpr Day low = civil(INT32_MIN,1), high = civil(INT32_MAX,12,31);
constexpr bool valid(Day j) { return j>=low && j<=high; }
// Extra days are carried by the preceding month, outside the regular week.
constexpr int offset(Day y, int month) {
    return (month-1)*28 + (month>6 && leap(y));
}
inline bool readDate(Day j, Date& d) {
    const Day y = split(j).year;
    int n = static_cast<int>(j-civil(y,1));
    if (leap(y)) {
        if (n==168) { d={y,6,29,0,true}; return true; }
        n-=n>168;
    }
    const int m=lesser(n/28+1,13), day=n-(m-1)*28+1;
    d={y,m,day,0,day>28};
    return true;
}
inline bool move(Day j, Day amount, bool years, Day& out) {
    Date d{};
    readDate(j,d);
    Day y=d.year;
    if (years) y+=amount; else shift(y,d.month,13,amount);
    int a=offset(y,d.month);
    int end=d.month==13 ? 365+leap(y) : offset(y,d.month+1);
    out=civil(y,1)+a+lesser(d.day,end-a)-1;
    return true;
}

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
