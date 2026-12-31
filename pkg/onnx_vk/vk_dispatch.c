/* Runtime Vulkan 1.3 function-pointer dispatch trampolines for `onnx_vk`.
 * Zero external headers: uses Clang/GCC builtin fixed-width types so external
 * package builds work inside strict Blood C header sandboxes.
 */
typedef __UINT64_TYPE__ u64_t;
typedef __UINT32_TYPE__ u32_t;
typedef __INT32_TYPE__ i32_t;
typedef __UINTPTR_TYPE__ uptr_t;

void *onnx_vk_at(const void *p) {
    return (void *)p;
}

u64_t onnx_vk_call_get_proc(u64_t fp, u64_t handle, u64_t name) {
    typedef u64_t (*fn_t)(u64_t, const void *);
    return ((fn_t)(uptr_t)fp)(handle, (const void *)(uptr_t)name);
}

i32_t onnx_vk_call_enum_inst_ver(u64_t fp, u32_t *ver) {
    typedef i32_t (*fn_t)(u32_t *);
    return ((fn_t)(uptr_t)fp)(ver);
}

i32_t onnx_vk_call_create_inst(u64_t fp, const void *info, u64_t alloc, u64_t *inst) {
    typedef i32_t (*fn_t)(const void *, const void *, u64_t *);
    return ((fn_t)(uptr_t)fp)(info, (const void *)(uptr_t)alloc, inst);
}

void onnx_vk_call_destroy_root(u64_t fp, u64_t obj, u64_t alloc) {
    typedef void (*fn_t)(u64_t, const void *);
    ((fn_t)(uptr_t)fp)(obj, (const void *)(uptr_t)alloc);
}

i32_t onnx_vk_call_enum_phys_devs(u64_t fp, u64_t inst, u32_t *count, void *devs) {
    typedef i32_t (*fn_t)(u64_t, u32_t *, void *);
    return ((fn_t)(uptr_t)fp)(inst, count, devs);
}

i32_t onnx_vk_call_enum_phys_devs_count(u64_t fp, u64_t inst, u32_t *count, u64_t devs) {
    typedef i32_t (*fn_t)(u64_t, u32_t *, void *);
    return ((fn_t)(uptr_t)fp)(inst, count, (void *)(uptr_t)devs);
}

void onnx_vk_call_get_phys(u64_t fp, u64_t phys, void *out) {
    typedef void (*fn_t)(u64_t, void *);
    ((fn_t)(uptr_t)fp)(phys, out);
}

void onnx_vk_call_get_phys_qf_count(u64_t fp, u64_t phys, u32_t *count, u64_t props) {
    typedef void (*fn_t)(u64_t, u32_t *, void *);
    ((fn_t)(uptr_t)fp)(phys, count, (void *)(uptr_t)props);
}

void onnx_vk_call_get_phys_qf(u64_t fp, u64_t phys, u32_t *count, void *props) {
    typedef void (*fn_t)(u64_t, u32_t *, void *);
    ((fn_t)(uptr_t)fp)(phys, count, props);
}

i32_t onnx_vk_call_create_obj(u64_t fp, u64_t parent, const void *info, u64_t alloc, u64_t *out) {
    typedef i32_t (*fn_t)(u64_t, const void *, const void *, u64_t *);
    return ((fn_t)(uptr_t)fp)(parent, info, (const void *)(uptr_t)alloc, out);
}

void onnx_vk_call_destroy_obj(u64_t fp, u64_t dev, u64_t obj, u64_t alloc) {
    typedef void (*fn_t)(u64_t, u64_t, const void *);
    ((fn_t)(uptr_t)fp)(dev, obj, (const void *)(uptr_t)alloc);
}

void onnx_vk_call_get_dev_queue(u64_t fp, u64_t dev, u32_t fam, u32_t idx, u64_t *q) {
    typedef void (*fn_t)(u64_t, u32_t, u32_t, u64_t *);
    ((fn_t)(uptr_t)fp)(dev, fam, idx, q);
}

void onnx_vk_call_get_buf_mem_req(u64_t fp, u64_t dev, u64_t buf, void *req) {
    typedef void (*fn_t)(u64_t, u64_t, void *);
    ((fn_t)(uptr_t)fp)(dev, buf, req);
}

i32_t onnx_vk_call_bind_buf_mem(u64_t fp, u64_t dev, u64_t buf, u64_t mem, u64_t off) {
    typedef i32_t (*fn_t)(u64_t, u64_t, u64_t, u64_t);
    return ((fn_t)(uptr_t)fp)(dev, buf, mem, off);
}

i32_t onnx_vk_call_map_mem(u64_t fp, u64_t dev, u64_t mem, u64_t off, u64_t size, u32_t flags, u64_t *ptr) {
    typedef i32_t (*fn_t)(u64_t, u64_t, u64_t, u64_t, u32_t, void **);
    void *mapped = (void *)0;
    i32_t r = ((fn_t)(uptr_t)fp)(dev, mem, off, size, flags, &mapped);
    *ptr = (u64_t)(uptr_t)mapped;
    return r;
}

void onnx_vk_call_unmap_mem(u64_t fp, u64_t dev, u64_t mem) {
    typedef void (*fn_t)(u64_t, u64_t);
    ((fn_t)(uptr_t)fp)(dev, mem);
}

i32_t onnx_vk_call_create_compute_pipes(u64_t fp, u64_t dev, u64_t cache, u32_t count, const void *infos, u64_t alloc, void *pipes) {
    typedef i32_t (*fn_t)(u64_t, u64_t, u32_t, const void *, const void *, void *);
    return ((fn_t)(uptr_t)fp)(dev, cache, count, infos, (const void *)(uptr_t)alloc, pipes);
}

i32_t onnx_vk_call_alloc_objs(u64_t fp, u64_t dev, const void *info, void *out) {
    typedef i32_t (*fn_t)(u64_t, const void *, void *);
    return ((fn_t)(uptr_t)fp)(dev, info, out);
}

void onnx_vk_call_update_dsets(u64_t fp, u64_t dev, u32_t w_count, const void *writes, u32_t c_count, u64_t copies) {
    typedef void (*fn_t)(u64_t, u32_t, const void *, u32_t, const void *);
    ((fn_t)(uptr_t)fp)(dev, w_count, writes, c_count, (const void *)(uptr_t)copies);
}

i32_t onnx_vk_call_reset_cmd(u64_t fp, u64_t cmd, u32_t flags) {
    typedef i32_t (*fn_t)(u64_t, u32_t);
    return ((fn_t)(uptr_t)fp)(cmd, flags);
}

i32_t onnx_vk_call_begin_cmd(u64_t fp, u64_t cmd, const void *info) {
    typedef i32_t (*fn_t)(u64_t, const void *);
    return ((fn_t)(uptr_t)fp)(cmd, info);
}

i32_t onnx_vk_call_status_u64(u64_t fp, u64_t handle) {
    typedef i32_t (*fn_t)(u64_t);
    return ((fn_t)(uptr_t)fp)(handle);
}

void onnx_vk_call_cmd_bind_pipe(u64_t fp, u64_t cmd, u32_t bp, u64_t pipe) {
    typedef void (*fn_t)(u64_t, u32_t, u64_t);
    ((fn_t)(uptr_t)fp)(cmd, bp, pipe);
}

void onnx_vk_call_cmd_bind_dsets(u64_t fp, u64_t cmd, u32_t bp, u64_t pl, u32_t first, u32_t count, const void *sets, u32_t dyn_count, u64_t dyns) {
    typedef void (*fn_t)(u64_t, u32_t, u64_t, u32_t, u32_t, const void *, u32_t, const void *);
    ((fn_t)(uptr_t)fp)(cmd, bp, pl, first, count, sets, dyn_count, (const void *)(uptr_t)dyns);
}

void onnx_vk_call_cmd_dispatch(u64_t fp, u64_t cmd, u32_t gx, u32_t gy, u32_t gz) {
    typedef void (*fn_t)(u64_t, u32_t, u32_t, u32_t);
    ((fn_t)(uptr_t)fp)(cmd, gx, gy, gz);
}

void onnx_vk_call_cmd_barrier(u64_t fp, u64_t cmd, u32_t src_stage, u32_t dst_stage, u32_t dep_flags, u32_t mb_count, const void *mbs, u32_t bm_count, u64_t bms, u32_t im_count, u64_t ims) {
    typedef void (*fn_t)(u64_t, u32_t, u32_t, u32_t, u32_t, const void *, u32_t, const void *, u32_t, const void *);
    ((fn_t)(uptr_t)fp)(cmd, src_stage, dst_stage, dep_flags, mb_count, mbs, bm_count, (const void *)(uptr_t)bms, im_count, (const void *)(uptr_t)ims);
}

i32_t onnx_vk_call_reset_fences(u64_t fp, u64_t dev, u32_t count, const void *fences) {
    typedef i32_t (*fn_t)(u64_t, u32_t, const void *);
    return ((fn_t)(uptr_t)fp)(dev, count, fences);
}

i32_t onnx_vk_call_wait_fences(u64_t fp, u64_t dev, u32_t count, const void *fences, u32_t wait_all, u64_t timeout) {
    typedef i32_t (*fn_t)(u64_t, u32_t, const void *, u32_t, u64_t);
    return ((fn_t)(uptr_t)fp)(dev, count, fences, wait_all, timeout);
}

i32_t onnx_vk_call_queue_submit(u64_t fp, u64_t q, u32_t count, const void *subs, u64_t fence) {
    typedef i32_t (*fn_t)(u64_t, u32_t, const void *, u64_t);
    return ((fn_t)(uptr_t)fp)(q, count, subs, fence);
}