// SPDX-License-Identifier: GPL-3.0-or-later
// Independent consumer of the shipped ABI. No production headers.
#include "reference.hpp"
#include <infiltratr/temporal_clock_resource.h>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace {
#define CHECK(x) do { if (!(x)) { \
    std::fprintf(stderr,"contract failure, line %d (%s)\n",__LINE__,#x); \
    std::exit(1); } } while (false)
using Module = InfiltratrTemporalClockModule;
using Provider = InfiltratrTemporalClockProvider;
using Instant = std::int64_t;
using Offset = std::int32_t;
constexpr Instant day = 86'400'000'000;
struct Test {
    const Module *module;
    const Provider *p;
    unsigned formats{}, ticks{}, preserved{}, differences{};

    bool matches(Instant us, Offset offset, bool fine, bool vertical, double lon,
                 const std::string &expected) const
    {
        char text[64]{};
        std::size_t n = SIZE_MAX;
        const bool ok = infiltratr_temporal_clock_format(module,vertical?"ja_JP":"en_AU",
            us,offset,fine,vertical,vertical?45.0:-36.4,lon,text,sizeof text,&n);
        return ok && n == expected.size() && n < sizeof text && !text[n] && expected == text;
    }

    void verify(Instant us, Offset offset, double lon)
    {
        for (bool fine : {false,true}) {
            const auto ref = reference::observe(us,fine,lon);
            for (bool vertical : {false,true}) {
                const auto expected = reference::display(ref,fine,vertical);
                if (!matches(us,offset,fine,vertical,lon,expected)) {
                    std::fprintf(stderr,"At %lld lon %.17g expected [%s]\n",
                                 static_cast<long long>(us),lon,expected.c_str());
                    std::exit(1);
                }
                ++formats;
            }
            std::uint32_t ms = 123456789;
            const bool ok = infiltratr_temporal_clock_next_tick(
                module,us,offset,fine,-36.4,lon,&ms);
            CHECK(ok && ms == ref.delay);
            ++ticks;
        }
    }

    void buffers(Instant us, double lon)
    {
        std::array<char,64> untouched;
        untouched.fill('X');
        for (bool fine : {false,true})
            for (bool vertical : {false,true}) {
                const auto ref = reference::display(reference::observe(us,fine,lon),fine,vertical);
                CHECK(ref.size()+1 < untouched.size());
                for (bool direct : {false,true})
                    for (std::size_t cap=0; cap<=ref.size()+1; ++cap) {
                        auto b=untouched;
                        std::size_t n=SIZE_MAX;
                        const bool ok=direct
                            ? p->format(p,nullptr,us,0,fine,vertical,0,lon,b.data(),cap,&n)
                            : infiltratr_temporal_clock_format(module,nullptr,us,0,fine,
                                vertical,0,lon,b.data(),cap,&n);
                        if (cap<=ref.size()) {
                            CHECK(!ok && n==SIZE_MAX && b==untouched);
                            ++preserved;
                        } else {
                            CHECK(ok && n==ref.size() && !b[n] && ref==b.data());
                            CHECK(!std::memcmp(b.data()+cap,untouched.data()+cap,b.size()-cap));
                        }
                    }
            }
    }

    void contracts(bool strict)
    {
        const auto *meta = infiltratr_temporal_clock_module_metadata(module);
        CHECK(meta && !std::strcmp(meta->id,reference::id) && !std::strcmp(meta->name,reference::title));
        CHECK(meta->supports_seconds && !meta->requires_latitude);
        CHECK(meta->requires_longitude == reference::needs_longitude);
        CHECK(p && !std::strcmp(p->clock_id,reference::id));
        buffers(0,0); buffers(reference::origin-1,145.4);
        buffers(INT64_MIN,-180); buffers(INT64_MAX,180);
        std::size_t n=777;
        std::uint32_t ms=999;
        char b[64]="keep";
        CHECK(!p->format(p,nullptr,0,0,0,0,0,0,nullptr,10,&n));
        CHECK(!p->next_tick(p,0,0,0,0,0,nullptr));
        CHECK(!infiltratr_temporal_clock_format(module,nullptr,0,0,0,0,NAN,0,b,sizeof b,&n));
        CHECK(!infiltratr_temporal_clock_next_tick(module,0,0,0,0,INFINITY,&ms));
        if (strict) {
            CHECK(!p->format(nullptr,nullptr,0,0,0,0,0,0,b,sizeof b,&n));
            CHECK(!p->next_tick(nullptr,0,0,0,0,0,&ms));
            CHECK(!p->format(p,nullptr,0,0,0,0,0,NAN,b,sizeof b,&n));
            CHECK(!p->next_tick(p,0,0,0,INFINITY,0,&ms));
        }
        CHECK(n==777 && ms==999 && !std::strcmp(b,"keep"));
        CHECK(p->format(p,nullptr,0,0,true,false,0,0,b,sizeof b,nullptr));
        CHECK(reference::display(reference::observe(0,true,0),true,false)==b);
        std::printf("Output preserved on %u short buffers\n",preserved);
    }

    void concurrent() const
    {
        std::atomic<bool> passed{true};
        std::vector<std::thread> jobs;
        for (int i=0;i<8;++i)
            jobs.emplace_back([&,i] {
                const double lon = i*45-180;
                const auto us = reference::origin + (i-4)*day;
                const auto want = reference::display(reference::observe(us,i&1,lon),i&1,i&2);
                std::uint32_t expected=0;
                if (!infiltratr_temporal_clock_next_tick(module,us,0,i&1,0,lon,&expected))
                    passed=false;
                for (int j=0; j<10000; ++j) {
                    std::uint32_t ms=0;
                    if (!matches(us,j,i&1,i&2,lon,want) ||
                        !infiltratr_temporal_clock_next_tick(module,us,j,i&1,0,lon,&ms) ||
                        ms!=expected) passed=false;
                }
            });
        for (auto &job : jobs) job.join();
        CHECK(passed);
        std::puts("160000 calls on 8 threads passed");
    }

    void basic(bool strict)
    {
        contracts(strict);
        constexpr Offset offsets[]{INT32_MIN,-43200,-37,0,1,19800,39600,50400,INT32_MAX};
        constexpr Instant dates[]{INT64_MIN,INT64_MIN+1,-day-1,-day,-day+1,
            -1000001,-1000,-1,0,1,999,1000,1001,day-1,day,day+1,
            946728000000000LL,reference::origin-1,reference::origin,
            reference::origin+1,INT64_MAX-1,INT64_MAX};
        for (auto offset : offsets)
            for (Instant us : dates) verify(us,offset,145.4);
        for (Instant s=0; s<86400; ++s)
            verify(1704067200000000LL + s*1000000 + (s*104729)%1000000,39600,145.4);
        concurrent();
    }

    void model()
    {
        // One microsecond before, on and after every five-place boundary
        // over two days spanning MJD zero. This also covers all thousandths.
        for (Instant i=-100000; i<100000; ++i)
            for (int d : {-1,0,1})
                verify(reference::origin + i*864000+d, -12600, -180);
        CHECK(formats==2400000 && ticks==1200000);
    }
};
} // namespace

int main(int argc,char **argv)
{
    bool model=false,strict=true;
    if (argc<2 || argc>4) return 2;
    for (int i=2;i<argc;++i) {
        if (!std::strcmp(argv[i],"--model")) model=true;
        else if (!std::strcmp(argv[i],"--baseline")) strict=false;
        else return 2;
    }
    using Handle=std::unique_ptr<Module,decltype(&infiltratr_temporal_clock_module_free)>;
    const Handle m(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    CHECK(m);
    auto *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    CHECK(lib);
    auto *sym=dlsym(lib,INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL);
    InfiltratrTemporalClockProviderEntry entry=nullptr;
    static_assert(sizeof entry == sizeof sym);
    CHECK(sym);
    std::memcpy(&entry,&sym,sizeof entry);
    Test t{m.get(),entry()};
    if (model) t.model();
    else t.basic(strict);
    std::printf("%s comparison, %u displays, %u timers, %u additional differences\n",
                model?"Model":"Daily",t.formats,t.ticks,t.differences);
    CHECK(t.formats && t.ticks && dlclose(lib)==0);
    return t.differences ? 1 : 0;
}
