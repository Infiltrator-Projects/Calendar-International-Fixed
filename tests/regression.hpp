// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 1882, 12, 7, 0, false},
        {2408762, true, 1882, 12, 8, 0, false},
        {2440588, true, 1970, 1, 1, 0, false},
        {2451545, true, 2000, 1, 1, 0, false},
        {2460311, true, 2024, 1, 1, 0, false},
        {2518000, true, 2181, 13, 10, 0, false},
        {2518001, true, 2181, 13, 11, 0, false},
        {260090, true, -4000, 1, 1, 0, false},
        {594571, true, -3085, 11, 5, 0, false},
        {1244983, true, -1304, 8, 3, 0, false},
        {1721269, true, 0, 8, 13, 0, false},
        {2073154, true, 964, 1, 1, 0, false},
        {2337169, true, 1686, 12, 2, 0, false},
        {2415084, true, 1900, 3, 8, 0, false},
        {2416293, true, 1903, 7, 10, 0, false},
        {2417556, true, 1906, 13, 9, 0, false},
        {2418189, true, 1908, 9, 23, 0, false},
        {2419449, true, 1912, 2, 19, 0, false},
        {2420712, true, 1915, 8, 18, 0, false},
        {2421975, true, 1919, 1, 16, 0, false},
        {2422608, true, 1920, 11, 3, 0, false},
        {2423871, true, 1924, 4, 2, 0, false},
        {2425131, true, 1927, 9, 26, 0, false},
        {2426391, true, 1931, 2, 21, 0, false},
        {2427021, true, 1932, 12, 5, 0, false},
        {2428278, true, 1936, 4, 26, 0, false},
        {2429541, true, 1939, 10, 25, 0, false},
        {2430801, true, 1943, 3, 20, 0, false},
        {2431431, true, 1944, 13, 4, 0, false},
        {2432694, true, 1948, 6, 3, 0, false},
        {2433957, true, 1951, 12, 2, 0, false},
        {2435220, true, 1955, 4, 28, 0, false},
        {2435853, true, 1957, 1, 14, 0, false},
        {2437116, true, 1960, 7, 13, 0, false},
        {2438373, true, 1963, 13, 7, 0, false},
        {2439636, true, 1967, 6, 5, 0, false},
        {2440896, true, 1970, 12, 1, 0, false},
        {2441526, true, 1972, 8, 12, 0, false},
        {2442789, true, 1976, 1, 11, 0, false},
        {2444049, true, 1979, 7, 7, 0, false},
        {2445309, true, 1982, 13, 3, 0, false},
        {2445939, true, 1984, 9, 14, 0, false},
        {2447202, true, 1988, 2, 13, 0, false},
        {2448465, true, 1991, 8, 12, 0, false},
        {2449725, true, 1995, 1, 7, 0, false},
        {2450349, true, 1996, 10, 13, 0, false},
        {2451323, true, 1999, 6, 4, 0, false},
        {2451744, true, 2000, 8, 3, 0, false},
        {2452165, true, 2001, 10, 3, 0, false},
        {2452578, true, 2002, 11, 23, 0, false},
        {2453838, true, 2006, 4, 18, 0, false},
        {2455101, true, 2009, 10, 17, 0, false},
        {2456361, true, 2013, 3, 12, 0, false},
        {2456994, true, 2014, 12, 28, 0, false},
        {2458257, true, 2018, 5, 26, 0, false},
        {2459517, true, 2021, 11, 22, 0, false},
        {2460780, true, 2025, 4, 20, 0, false},
        {2461410, true, 2027, 1, 4, 0, false},
        {2462670, true, 2030, 6, 28, 0, false},
        {2463933, true, 2033, 12, 27, 0, false},
        {2465193, true, 2037, 5, 22, 0, false},
        {2466456, true, 2040, 11, 21, 0, false},
        {2467083, true, 2042, 8, 2, 0, false},
        {2468343, true, 2045, 13, 26, 0, false},
        {2469603, true, 2049, 6, 21, 0, false},
        {2470863, true, 2052, 12, 17, 0, false},
        {2471496, true, 2054, 9, 4, 0, false},
        {2472759, true, 2058, 2, 2, 0, false},
        {2474007, true, 2061, 7, 14, 0, false},
        {2475267, true, 2064, 13, 10, 0, false},
        {2475900, true, 2066, 9, 25, 0, false},
        {2477160, true, 2070, 2, 20, 0, false},
        {2478423, true, 2073, 8, 19, 0, false},
        {2479686, true, 2077, 1, 17, 0, false},
        {2480313, true, 2078, 10, 27, 0, false},
        {2481576, true, 2082, 3, 25, 0, false},
        {2482839, true, 2085, 9, 24, 0, false},
        {2484102, true, 2089, 2, 22, 0, false},
        {2484732, true, 2090, 12, 7, 0, false},
        {2485992, true, 2094, 5, 2, 0, false},
        {2487255, true, 2097, 11, 1, 0, false},
        {2494723, true, 2118, 3, 24, 0, false},
        {2742006, true, 2795, 4, 10, 0, false},
        {3236475, true, 4149, 1, 24, 0, false},
        {3949153, true, 6100, 5, 2, 0, false},
        {4678466, true, 8097, 2, 9, 0, false},
        {5373481, true, 9999, 13, 26, 0, false},
        {0, true, -4713, 12, 20, 0, false},
        {2415080, true, 1900, 3, 4, 0, false},
        {2451604, true, 2000, 3, 4, 0, false},
        {2460676, true, 2024, 13, 29, 0, true},
        {2460479, true, 2024, 6, 29, 0, true},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408755},
        {2408761, 1, -25, true, 2408059},
        {2408761, 1, -1, true, 2408733},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408789},
        {2408761, 1, 25, true, 2409464},
        {2408761, 2, -25, true, 2399630},
        {2408761, 2, -1, true, 2408396},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409126},
        {2408761, 2, 25, true, 2417891},
        {2408762, 0, 0, true, 2408755},
        {2408762, 1, -25, true, 2408060},
        {2408762, 1, -1, true, 2408734},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408790},
        {2408762, 1, 25, true, 2409465},
        {2408762, 2, -25, true, 2399631},
        {2408762, 2, -1, true, 2408397},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409127},
        {2408762, 2, 25, true, 2417892},
        {2440588, 0, 0, true, 2440588},
        {2440588, 1, -25, true, 2439885},
        {2440588, 1, -1, true, 2440559},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440616},
        {2440588, 1, 25, true, 2441289},
        {2440588, 2, -25, true, 2431457},
        {2440588, 2, -1, true, 2440223},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440953},
        {2440588, 2, 25, true, 2449719},
        {2451545, 0, 0, true, 2451545},
        {2451545, 1, -25, true, 2450843},
        {2451545, 1, -1, true, 2451516},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451573},
        {2451545, 1, 25, true, 2452247},
        {2451545, 2, -25, true, 2442414},
        {2451545, 2, -1, true, 2451180},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451911},
        {2451545, 2, 25, true, 2460677},
        {2460311, 0, 0, true, 2460311},
        {2460311, 1, -25, true, 2459609},
        {2460311, 1, -1, true, 2460282},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460339},
        {2460311, 1, 25, true, 2461013},
        {2460311, 2, -25, true, 2451180},
        {2460311, 2, -1, true, 2459946},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460677},
        {2460311, 2, 25, true, 2469443},
        {2518000, 0, 0, true, 2517991},
        {2518000, 1, -25, true, 2517298},
        {2518000, 1, -1, true, 2517972},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518029},
        {2518000, 1, 25, true, 2518702},
        {2518000, 2, -25, true, 2508869},
        {2518000, 2, -1, true, 2517635},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518365},
        {2518000, 2, 25, true, 2527130},
        {2518001, 0, 0, true, 2517991},
        {2518001, 1, -25, true, 2517299},
        {2518001, 1, -1, true, 2517973},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518030},
        {2518001, 1, 25, true, 2518703},
        {2518001, 2, -25, true, 2508870},
        {2518001, 2, -1, true, 2517636},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518366},
        {2518001, 2, 25, true, 2527131},
        {2460311, 1, -1, true, 2460282},
        {2460345, 0, 0, true, 2460339},
        {2460379, 2, 1, true, 2460745},
        {2460430, 1, 1, true, 2460458},
        {2460464, 2, 1, true, 2460830},
        {2460515, 1, 1, true, 2460543},
        {2460549, 2, -1, true, 2460183},
        {2460600, 1, -1, true, 2460572},
        {2460634, 2, -1, true, 2460268},
        {2460685, 1, -1, true, 2460656},
        {2460719, 0, 0, true, 2460705},
        {2460753, 2, 1, true, 2461118},
        {2460804, 0, 0, true, 2460789},
        {2460838, 2, 1, true, 2461203},
        {2460889, 1, 1, true, 2460917},
        {2460923, 2, -1, true, 2460558},
        {2460974, 1, 1, true, 2461002},
        {2461008, 2, -1, true, 2460643},
        {2461059, 1, -1, true, 2461030},
        {2461093, 0, 0, true, 2461070},
        {2461144, 1, -1, true, 2461116},
        {2461178, 0, 0, true, 2461154},
        {2461212, 2, 1, true, 2461577},
        {2461263, 1, 1, true, 2461291},
        {2461297, 2, 1, true, 2461662},
        {2461348, 1, 1, true, 2461376},
        {2461382, 2, -1, true, 2461017},
        {2461433, 1, -1, true, 2461404},
        {2461467, 2, -1, true, 2461102},
        {2461518, 1, -1, true, 2461490},
        {2461552, 0, 0, true, 2461547},
        {2461586, 2, 1, true, 2461952},
        {2461637, 0, 0, true, 2461631},
        {2461671, 2, 1, true, 2462037},
        {2461722, 1, 1, true, 2461750},
        {2461756, 2, 1, true, 2462122},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en_AU", 0, 5, "20 November -4713"},
        {"en_AU", 2415080, 5, "4 March 1900"},
        {"en_AU", 2451604, 5, "4 March 2000"},
        {"en_AU", 2460676, 5, "Year Day, 2024"},
        {"en_AU", 2460479, 5, "Leap Day, 2024"},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 200 fixed cases and calendar boundary checks");
}
