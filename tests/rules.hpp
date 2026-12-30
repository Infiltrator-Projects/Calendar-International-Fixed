// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/reference for epochs and sources.

template<class Append> void construct(Append add) {
    for(int y=1800;y<2200;++y){
        I cursor=civil(y,1,1);
        for(int m=1;m<=13;++m){
            int length=28+(m==13 || (m==6 && leap(y)));
            add(cursor,y,m,length);
            cursor+=length;
        }
        REQUIRE(cursor==civil(y+1,1,1));
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};
    f.special=f.day>28;
    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    return i+delta*13;
}
