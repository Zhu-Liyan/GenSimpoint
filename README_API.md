# RefCpu API Documentation

This API provides a way to interact cleanly with RefCpu as a library for simulation and checking.

## Lifecycle Management
`RefCpuContext* refcpu_init(uint32_t reset_pc, const char* image_path, uint32_t mem_size);`
Initializes a RefCpu context. The pointer returned represents a running CPU instance to be used in all other functions.

`void refcpu_destroy(RefCpuContext* ctx);`
Cleans up and deletes a previously created RefCpu instance.

`void refcpu_reset(RefCpuContext* ctx, uint32_t reset_pc);`
Resets the cpu architectural state (PC and Registers) keeping the memory as is.

## State Syncing
`typedef struct RefCpuState;`
State array struct containing gpr, csr array, PC and privilege.

`void refcpu_get_state(RefCpuContext* ctx, RefCpuState* state);`
Retrieves the CPU architectural state in `state`.

`void refcpu_set_state(RefCpuContext* ctx, const RefCpuState* state);`
Overrides the CPU architectural state with values from `state`.

## Stepping
`uint64_t refcpu_step(RefCpuContext* ctx, uint64_t n);`
Runs the CPU sequentially by `n` cycles without checking for mode or checkpoint logic handling.
