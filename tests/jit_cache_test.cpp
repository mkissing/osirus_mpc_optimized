// Standalone C++17 test. No DSP, ROM or host required.
#include "../src/gearmulator/dsp56300/dsp56kEmu/jitcacheentry.h"
#include <cstdio>
#include <stdexcept>
using namespace dsp56k;

static void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

int main() {
    JitCache cache;
    cache.resize(65536);
    check(cache.size()==65536 && !cache[65535].block && cache.allocatedPages()==0, "empty reads");
    auto& first = cache.edit(0);
    first.addSingleOp(12, nullptr);
    for (size_t pc : {255,256,65535}) cache.edit(pc).addSingleOp(pc,nullptr);
    cache.resize(262144);
    cache.edit(65536).addSingleOp(65536,nullptr);
    cache.edit(262143).addSingleOp(262143,nullptr);
    check(&first==&cache[0] && first.containsSingleOp(12), "stable entry across growth");
    for (size_t pc : {255,256,65535,65536,262143})
        check(cache[pc].containsSingleOp(pc), "page boundary");
    first.removeSingleOp(first.findSingleOp(12));
    check(!first.containsSingleOp(12) && cache[255].containsSingleOp(255),"independent removal");
    size_t hits=0;
    cache.forEachAllocated([&](JitCacheEntry& entry){ if (entry.singleOpCache) ++hits; });
    check(hits==6 && !cache[130000].singleOpCache && cache.allocatedPages()==5, "sparse iteration");
    std::puts("OK sparse JIT cache");
}
