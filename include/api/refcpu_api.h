#ifndef REFCPU_API_H
#define REFCPU_API_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Opaque context pointer
typedef struct RefCpuContext RefCpuContext;

// Initialize the reference CPU
// Returns a context pointer, or NULL on failure
RefCpuContext* refcpu_init(uint32_t reset_pc, const char* image_path, uint32_t mem_size);

// Destroy the reference CPU
void refcpu_destroy(RefCpuContext* ctx);

// Reset the CPU state
void refcpu_reset(RefCpuContext* ctx, uint32_t reset_pc);

// Step the CPU by 'n' instructions
// Returns the number of instructions actually executed
uint64_t refcpu_step(RefCpuContext* ctx, uint64_t n);

// CPU State structure for synchronization
typedef struct {
    uint32_t gpr[32];
    uint32_t csr[21]; // Simplified CSR array
    uint32_t pc;
    uint8_t privilege;

    // DiffTest 比对所需的扩展字段
    uint32_t instruction;
    bool page_fault_inst;
    bool page_fault_load;
    bool page_fault_store;

    bool store;
    uint32_t store_addr;
    uint32_t store_data;
} RefCpuState;

// Get the current architectural state
void refcpu_get_state(RefCpuContext* ctx, RefCpuState* state);

// Set the architectural state
void refcpu_set_state(RefCpuContext* ctx, const RefCpuState* state);

// Load an image into memory
bool refcpu_load_image(RefCpuContext* ctx, const char* path);

// Restore state from a checkpoint
bool refcpu_restore_checkpoint(RefCpuContext* ctx, const char* path);

// Get the pointer to the main memory (RAM) of the RefCpu
uint32_t* refcpu_get_ram_ptr(RefCpuContext* ctx);

// Get a 4-byte IO word from the RefCpu by address
uint32_t refcpu_get_io_word(RefCpuContext* ctx, uint32_t addr);

// Inject DUT's main memory state into the RefCpu
void refcpu_sync_ram_from_dut(RefCpuContext* ctx, const uint32_t* pmem_ram_ptr, int img_size);

// Inject a 4-byte IO word from DUT to the RefCpu
void refcpu_seed_ref_io_from_backing(RefCpuContext* ctx, uint32_t addr, uint32_t data);

#ifdef __cplusplus
}
#endif

#endif // REFCPU_API_H
