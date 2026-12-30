// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD -106711404.168", 18},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD -106711404.168", 18},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD -106711404.168", 18},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n-106711404.168", 18},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n-106711404.168", 18},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n-106711404.168", 18},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD -106711404.16731", 20},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD -106711404.16731", 20},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD -106711404.16731", 20},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n-106711404.16731", 20},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n-106711404.16731", 20},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n-106711404.16731", 20},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 106792578.167", 17},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 106792578.167", 17},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 106792578.167", 17},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n106792578.167", 17},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n106792578.167", 17},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n106792578.167", 17},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 106792578.16730", 19},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 106792578.16730", 19},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 106792578.16730", 19},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n106792578.16730", 19},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n106792578.16730", 19},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n106792578.16730", 19},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40586.999", 13},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40586.999", 13},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40586.999", 13},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40586.999", 13},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40586.999", 13},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40586.999", 13},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40586.99999", 15},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40586.99999", 15},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40586.99999", 15},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40586.99999", 15},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40586.99999", 15},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40586.99999", 15},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40587.000", 13},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40587.000", 13},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 40587.000", 13},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40587.000", 13},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40587.000", 13},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n40587.000", 13},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40587.00000", 15},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40587.00000", 15},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 40587.00000", 15},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40587.00000", 15},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40587.00000", 15},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n40587.00000", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 51544.500", 13},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 51544.500", 13},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 51544.500", 13},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n51544.500", 13},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n51544.500", 13},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n51544.500", 13},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 51544.50000", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 51544.50000", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 51544.50000", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n51544.50000", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n51544.50000", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n51544.50000", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 61340.500", 13},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 61340.500", 13},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "MJD 61340.500", 13},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n61340.500", 13},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n61340.500", 13},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "MJD\n61340.500", 13},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 61340.50000", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 61340.50000", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "MJD 61340.50000", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n61340.50000", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n61340.50000", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "MJD\n61340.50000", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "MJD 15020.524", 13},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "MJD\n15020.524", 13},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "MJD 15020.52426", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "MJD\n15020.52426", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "MJD\n15365.307", 13},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "MJD 15365.30783", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "MJD\n15365.30783", 15},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "MJD\n24330.035", 13},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "MJD 24330.03530", 15},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "MJD\n24330.03530", 15},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "MJD\n31770.343", 13},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "MJD 31770.34334", 15},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "MJD\n31770.34334", 15},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "MJD 40741.493", 13},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "MJD 40741.49397", 15},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "MJD\n40741.49397", 15},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "MJD 49916.266", 13},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "MJD 49916.26613", 15},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "MJD\n49916.26613", 15},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "MJD 51452.524", 13},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "MJD 51452.52426", 15},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "MJD\n51452.52426", 15},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "MJD 51788.524", 13},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "MJD\n51788.524", 13},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "MJD\n51788.52426", 15},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "MJD 52149.524", 13},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "MJD\n52149.524", 13},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "MJD\n52149.52426", 15},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "MJD 55220.744", 13},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "MJD\n55220.744", 13},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "MJD\n55220.74476", 15},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "MJD 60401.524", 13},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "MJD\n60401.524", 13},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "MJD\n60401.52426", 15},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "MJD 60762.524", 13},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "MJD\n60762.524", 13},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "MJD 60762.52426", 15},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "MJD 61099.524", 13},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "MJD\n61099.524", 13},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "MJD 61099.52426", 15},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "MJD 61802.524", 13},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "MJD\n61802.524", 13},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "MJD 61802.52426", 15},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "MJD 62355.890", 13},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "MJD\n62355.890", 13},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "MJD 62355.89010", 15},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "MJD\n62355.89010", 15},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "MJD\n69893.524", 13},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "MJD 69893.52426", 15},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "MJD\n69893.52426", 15},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "MJD\n71508.434", 13},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "MJD 71508.43424", 15},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "MJD\n71508.43424", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "MJD\n79957.286", 13},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "MJD 79957.28617", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "MJD\n79957.28617", 15},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "MJD\n87748.041", 13},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "MJD 87748.04179", 15},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "MJD\n87748.04179", 15},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "MJD 88096.524", 13},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "MJD 88096.52426", 15},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "MJD\n88096.52426", 15},
        {{INT64_MIN, 19800, 65, 20, false, false}, nullptr, 512, true, "MJD -106711404.168", 18},
        {{INT64_MIN, 19800, 65, 20, true, false}, nullptr, 512, true, "MJD -106711404.16731", 20},
        {{INT64_MIN, 19800, 65, 20, true, true}, nullptr, 512, true, "MJD\n-106711404.16731", 20},
        {{INT64_MAX, 19800, -65, -20, false, false}, nullptr, 512, true, "MJD 106792578.167", 17},
        {{INT64_MAX, 19800, -65, -20, true, false}, nullptr, 512, true, "MJD 106792578.16730", 19},
        {{INT64_MAX, 19800, -65, -20, true, true}, nullptr, 512, true, "MJD\n106792578.16730", 19},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, nullptr, 512, true, "MJD -2400001.000", 16},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, nullptr, 512, true, "MJD\n-2400001.000", 16},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, nullptr, 512, true, "MJD\n-2400001.00000", 18},
        {{-210866760000000001LL, 0, -90, -180, false, false}, nullptr, 512, true, "MJD -2400000.501", 16},
        {{-210866760000000001LL, 0, -90, -180, false, true}, nullptr, 512, true, "MJD\n-2400000.501", 16},
        {{-210866760000000001LL, 0, -90, -180, true, true}, nullptr, 512, true, "MJD\n-2400000.50001", 18},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, nullptr, 512, true, "MJD -0.500", 10},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, nullptr, 512, true, "MJD\n-0.500", 10},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, nullptr, 512, true, "MJD\n-0.50000", 12},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "MJD -0.001", 10},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "MJD\n-0.001", 10},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "MJD\n-0.00001", 12},
        {{-3506760000000000LL, 0, 0, 0, true, false}, nullptr, 512, true, "MJD -0.50000", 12},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 25976},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 56},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 60425},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 809},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 1},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{0, 39600, -36.4, 145.4, true, false}, true, 864},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 864},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 86400},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 864},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    constexpr I origin=-3506716800000000LL;
    auto both=[&](Time u,int zone,double lon) {
        for(bool fine:{false,true}) {
            Input x{u,zone,0,lon,fine,false};
            expect(p,x);x.vertical=true;expect(p,x);
            I step=fine?864000:86400000;
            REQUIRE(wait(p,x)==(step-mod(u,step)+999)/1000);
        }
    };
    const I moments[]={INT64_MIN,INT64_MIN+1,-day-1,-day,-day+1,-1000001,-1000,-1,0,1,
        999,1000,1001,day-1,day,day+1,946728000000000LL,origin-1,origin,origin+1,INT64_MAX-1,INT64_MAX};
    for(int offset : {INT32_MIN,-43200,-37,0,1,19800,39600,50400,INT32_MAX})
        for(auto t:moments) both(t,offset,145.4);
    for(I s=0;s<86400;++s) both(epoch+s*second+(s*104729)%second,39600,145.4);
    for (bool fine:{false,true}) for(bool v:{false,true})
        for(auto x:{Input{INT64_MIN,0,0,-180,fine,v},Input{INT64_MAX,0,0,180,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    if(extended) for(I i=-100000;i<100000;++i) for(int d:{-1,0,1}) both(origin+864000*i+d,-12600,-180);

}
