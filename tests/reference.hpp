// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cmath>
#include <chrono>
#include <numbers>
#include <bitset>
#include <string>
#include <cstdint>
using S=std::string;
using Time=std::int64_t;
struct Input { Time time; int offset; double north,east; bool fine,vertical; };
constexpr Time day=86400000000LL, second=1000000;
Time mod(Time t,Time unit) {return (t%unit+unit)%unit;}
Time floor_div(Time t,Time unit) {return t/unit-(t%unit<0);}
S pad(Time n,int width=2){
    auto t=std::to_string(n);
    while(int(t.size())<width) t.insert(t.begin(),'0');
    return t;
}
S hms(Time s,Input x) {
    const char sep=x.vertical?'\n':':';
    return pad(s/3600)+sep+pad(s/60%60)+(x.fine?sep+pad(s%60):"");
}

S reading(Input x) {
    [[maybe_unused]] const S gap=x.vertical?"\n":" ",dot=x.vertical?"\n":" · ",sep=x.vertical?"\n":":";
    [[maybe_unused]] const Time local=mod(x.time%day+second*x.offset,day);
    Time scale=x.fine?100000:1000;
    Time n=40587*scale+floor_div(x.time,day/scale);
    Time a=std::abs(n);
    return "MJD"+gap+(n<0?"-":"")+std::to_string(a/scale)+"."+pad(a%scale,x.fine?5:3);
}
