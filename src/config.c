#include "config.h"

Config config_default(void) {
    Config cfg;
    cfg.alu_latency = 1u;
    cfg.mem_hit_latency = 4u;
    cfg.mem_miss_latency = 100u;
    cfg.cache_lines = 64u;
    cfg.line_size = 64u;
    cfg.rob_window_size = 16u;
    cfg.mitigation = MITIGATION_NONE;
    cfg.max_cycles = 1000000ul;
    return cfg;
}