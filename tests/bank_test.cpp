// Exercise the engine's private loader and pager without booting a ROM.
#include "../src/dsp/virus_plugin.cpp"
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>

static void check(bool ok, const std::string& label) {
    if (!ok) throw std::runtime_error(label);
}

static std::string label(int number) {
    char name[16];
    snprintf(name, sizeof name, "Test%04d", number);
    return name;
}

static void fixture(const char* dir, int number) {
    // Format 0, one track, one 266-byte Virus SysEx payload + end of track.
    std::vector<uint8_t> data = {'M','T','h','d',0,0,0,6,0,0,0,1,0,96,
        'M','T','r','k',0,0,1,18,0,0xf0,0x82,10,0,32,51,1,0,16,1,0};
    data.push_back(number >> 7);
    data.push_back(number & 127);
    data.resize(data.size()+254, 0);
    data.push_back((17 + (number >> 7) + number) & 127);
    data.insert(data.end(), {0xf7,0,0xff,47,0});
    std::ofstream out(std::filesystem::path(dir)/(label(number)+".mid"), std::ios::binary);
    check(bool(out.write(reinterpret_cast<const char*>(data.data()), data.size())), "write MIDI");
}

int main() {
    char path[] = "/tmp/osirus-banks-XXXXXX";
    if (!mkdtemp(path)) return 2;
    auto state = std::make_unique<virus_shm_t>();
    auto& s = *state;
    t_shm = &s;
    virus_instance_t inst{};
    inst.shm = &s;
    s.rom_bank_count = 8;
    s.preset_count = 128;
    s.child_ready = s.loading_complete = 1;
    for (int n=9; n<=1025; ++n) fixture(path,n);
    s.bank_count = 8 + child_load_user_banks(path);
    std::filesystem::remove_all(path);
    printf("loaded %d banks\n", s.bank_count);
    check(s.bank_count == 1024, "expected 1024 banks");
    auto get = [&](std::string key) {
        char buf[64]{};
        v2_get_param(&inst,key.c_str(),buf,sizeof buf);
        return std::string(buf);
    };
    int16_t out[256]{};
    v2_render_block(&inst,out,128); // deliberately empty
    s.ring_write = 512;
    v2_render_block(&inst,out,128);
    check(get("engine_stats")=="D1 0% C-1M0 R0T0", "remember zero reserve after refill");
    check(get("prof_reset")=="reset", "reset counters");
    v2_render_block(&inst,out,128);
    check(get("engine_stats")=="D0 0% C-1M0 R256T0", "remaining frames after read");
    for (int core : {3,3,-1,5,3}) s.observe_core(core);
    check(s.dsp_core==3 && s.dsp_moves==2,"ignore duplicates and failed CPU samples");
    s.underrun_count=1000; s.dsp_cpu_pct=100; s.dsp_moves=1000; s.prof_process_max_us=10000;
    s.stats_cache[0]=0;
    check(get("engine_stats")=="D999+ 100% C3M999+ R256T9999+", "bounded host text");
    get("prof_reset");
    check(s.dsp_core==-1 && !s.dsp_moves && !s.prof_process_max_us,"reset core and timing");
    for (int n=1; n<=1024; ++n) {
        if (n>64 && n!=65 && n!=127 && n!=128 && n!=1024) continue;
        while (inst.bank_page < (n-1)/12) {
            int before = inst.bank_page;
            v2_set_param(&inst,"bank_page_next","1");
            check(inst.bank_page == before+1, "page advance");
        }
        auto key = "bank_slot_" + std::to_string((n-1)%12+1);
        check(get(key) == (n<=8 ? std::string("BANK ")+char('A'+n-1) : label(n)), label(n)+" display");
        s.midi_read = s.midi_write = 0;
        v2_set_param(&inst,key.c_str(),"1");
        int bank = s.current_bank, preset = s.current_preset;
        bool pc = false;
        for (int i=0; i<s.midi_write;) {
            int len = s.midi_buf[i++];
            pc |= s.midi_buf[i] == 0xc0;
            apply_program_selection_midi(s.midi_buf+i,len,s.bank_count,128,&bank,&preset);
            i += len;
        }
        check(bank == n-1 && (n==1 || pc), label(n)+" selection");
        if (n>8) {
            virusLib::ROMFile::TPreset sound{};
            check(child_get_single_preset(nullptr,nullptr,bank,preset,&sound) &&
                sound[0]*128 + sound[1] == n, label(n)+" patch");
        }
    }
    check(get("bank_page_text")=="86 / 86" && get("bank_slot_5").empty(), "last page");
    v2_set_param(&inst,"bank_slot_5","1");
    check(s.current_bank==1023, "reject 1025");
    puts("OK");
}
