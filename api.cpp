#include "include/api/refcpu_api.h"
#include "include/ref.h"
#include "include/spike_ref.h"
#include <cstring>
#include <iostream>

struct RefCpuContext {
    Ref_cpu core;
};

extern "C" {

RefCpuContext* refcpu_init(uint32_t reset_pc, const char* image_path, uint32_t mem_size) {
    RefCpuContext* ctx = new (std::nothrow) RefCpuContext();
    if (!ctx) return nullptr;

    try {
        ctx->core.init(reset_pc, image_path, mem_size);
    } catch (...) {
        delete ctx;
        return nullptr;
    }
    return ctx;
}

void refcpu_destroy(RefCpuContext* ctx) {
    if (ctx) {
        delete ctx;
    }
}

void refcpu_reset(RefCpuContext* ctx, uint32_t reset_pc) {
    if (ctx) {
        // Simple internal reset mapping
        std::memset(&ctx->core.state, 0, sizeof(CPU_state));
        ctx->core.state.pc = reset_pc;
        ctx->core.privilege = RISCV_MODE_M;
        ctx->core.sim_time = 0;
        ctx->core.sim_end = false;
    }
}

uint64_t refcpu_step(RefCpuContext* ctx, uint64_t n) {
    if (!ctx) return 0;
    
    uint64_t count = 0;
    for (uint64_t i = 0; i < n && !ctx->core.sim_end; ++i) {
        // Execute one instruction
        // We'll call the RISCV() loop inner step directly, simulating basic loop
        // Normally exec() handles the loop, but for step() we just invoke RISCV()
        ctx->core.is_io = false;
        ctx->core.is_csr = false;
        ctx->core.RISCV();
        
        ctx->core.sim_time++;
        count++;
    }
    return count;
}

void refcpu_get_state(RefCpuContext* ctx, RefCpuState* state) {
    if (!ctx || !state) return;
    std::memcpy(state->gpr, ctx->core.state.gpr, sizeof(state->gpr));
    std::memcpy(state->csr, ctx->core.state.csr, sizeof(state->csr));
    state->pc = ctx->core.state.pc;
    state->privilege = ctx->core.privilege;

    // DiffTest 扩展字段同步
    state->instruction = ctx->core.Instruction;
    state->page_fault_inst = ctx->core.page_fault_inst;
    state->page_fault_load = ctx->core.page_fault_load;
    state->page_fault_store = ctx->core.page_fault_store;
    
    state->store = ctx->core.state.store;
    state->store_addr = ctx->core.state.store_addr;
    state->store_data = ctx->core.state.store_data;
}

void refcpu_set_state(RefCpuContext* ctx, const RefCpuState* state) {
    if (!ctx || !state) return;
    std::memcpy(ctx->core.state.gpr, state->gpr, sizeof(state->gpr));
    std::memcpy(ctx->core.state.csr, state->csr, sizeof(state->csr));
    ctx->core.state.pc = state->pc;
    ctx->core.privilege = state->privilege;
}

bool refcpu_load_image(RefCpuContext* ctx, const char* path) {
    if (!ctx || !path) return false;
    // Call the original init using current pc and memory size, but new image
    try {
        ctx->core.init(ctx->core.state.pc, path, ctx->core.ram_size);
        return true;
    } catch (...) {
        return false;
    }
}

bool refcpu_restore_checkpoint(RefCpuContext* ctx, const char* path) {
    if(!ctx || !path) return false;
    ctx->core.restore_checkpoint(path);
    return true;
}

uint32_t* refcpu_get_ram_ptr(RefCpuContext* ctx) {
    if(!ctx || !ctx->core.memory) return nullptr;
    // Assuming context's core memory is a pointer to the simulated RAM
    return (uint32_t*)ctx->core.memory;
}

uint32_t refcpu_get_io_word(RefCpuContext* ctx, uint32_t addr) {
    if(!ctx) return 0;
    auto it = ctx->core.io_words.find(addr);
    if (it != ctx->core.io_words.end()) {
        return it->second;
    }
    return 0; // Or standard unmapped memory response
}

void refcpu_sync_ram_from_dut(RefCpuContext* ctx, const uint32_t* pmem_ram_ptr, int img_size) {
    if(!ctx || !pmem_ram_ptr || !ctx->core.memory || img_size <= 0) return;
    memcpy(ctx->core.memory, pmem_ram_ptr, img_size);
}

void refcpu_seed_ref_io_from_backing(RefCpuContext* ctx, uint32_t addr, uint32_t data) {
    if(!ctx) return;
    ctx->core.io_words[addr] = data;
}

} // extern "C"
