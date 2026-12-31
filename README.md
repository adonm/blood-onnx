# blood-onnx

[![BloodPkg](https://bloodpkg.org/badge/adonm/blood-onnx.svg)](https://bloodpkg.org/pkg/adonm/blood-onnx/)

Pure-[Blood](https://github.com/anomalyco/blood) ONNX inference engine workspace (`v0.5.0`, Blood `0.0.28`):

- **`pkg/onnx`** (`onnx`, `caps: [.Scheduler]`, zero `unsafe`, zero FFI, zero I/O): protobuf `ModelProto` decoder (`pkg/proto`), static-slot graph compiler, bounded size-classed `TensorScratchPool` (`pkg/pool`), `pkg/blas`-backed tensor executor with L1-packed AVX2/FMA `FastBlas`/`ParBlas` and SIMD `u8x32.usdot` INT8 micro-kernels, binary compiled-graph caching, and optional `onnx.GpuAccel` service hook.
- **`pkg/onnx_vk`** (`onnx_vk`, `caps: [.Env, .Scheduler]`): optional runtime-loaded Vulkan 1.3 compute accelerator implementing `onnx.GpuAccel` via dynamic `dlopen("libvulkan.so.1")` and pure-Blood `bnaga` WGSL-to-SPIR-V compilation, caching constant INT8/F32 weight matrices in VRAM and falling back cleanly to CPU whenever Vulkan or an eligible GPU is unavailable.

## Supported Operators

- **Linear / Convolution:** `Conv` (1D), `ConvTranspose` (1D), `MatMul` (2D & batched), `MatMulInteger`, `ConvInteger`, `Gemm`
- **Normalization & Activations:** `LayerNormalization`, `Softmax`, `Relu`, `Elu`, `Sigmoid`, `Tanh`, `Erf`, `Sqrt`, `Exp`, `Sin`, `Cos`, `Neg`, `Reciprocal`
- **Elementwise & Reduction:** `Add`, `Sub`, `Mul`, `Div`, `Pow`, `Clip`, `Equal`, `Less`, `LessOrEqual`, `Greater`, `GreaterOrEqual`, `And`, `Not`, `Where`, `Cast`, `ReduceMean`, `ReduceSum`, `ReduceL2`
- **Quantization & Recurrence:** `DynamicQuantizeLinear`, `DequantizeLinear`, `MatMulInteger`, `ConvInteger`, `DynamicQuantizeLSTM` (`uint8` / `int8` tensors)
- **Shape & Routing:** `Constant`, `ConstantOfShape`, `Identity`, `Shape`, `Range`, `Reshape`, `Transpose`, `Slice`, `Expand`, `Tile`, `Concat`, `Split`, `Gather`, `Unsqueeze`, `Squeeze`, `Pad` (constant, reflect & edge), top-level `If` branch lowering

## Installation

> **Note (`v0.5.0` workspace layout):** `v0.5.0` organizes `blood-onnx` as a multi-package Blood workspace (`pkg/onnx` and `pkg/onnx_vk`) so `onnx_vk` resolves its sibling `onnx` dependency cleanly under Blood `0.0.28`. Pin `path: "pkg/onnx"` (and optionally `path: "pkg/onnx_vk"`).

In `package.blood`:

```blood
deps: [
    Dep {
        name: "onnx"
        source: .Git { url: "https://github.com/adonm/blood-onnx.git", tag: "v0.5.0", path: "pkg/onnx" }
        caps: [.Scheduler]
    }
    // Optional: Vulkan 1.3 GPU accelerator
    Dep {
        name: "onnx_vk"
        source: .Git { url: "https://github.com/adonm/blood-onnx.git", tag: "v0.5.0", path: "pkg/onnx_vk" }
        caps: [.Env, .Scheduler]
        allow_ffi: true
    }
]
```

## Usage

```blood
let graph = onnx.compile_model_bytes(raw_onnx_bytes)?
let outs = graph.run_fast([
    ("input", onnx.Tensor.from_f32([1u64, 576u64], samples)),
])?
```

### Large models

`compile_model_mapped` leaves big `f32` tables that only `Gather` along axis 0 reads (word embeddings) in the model bytes. With the file mapped into memory, a run loads just the rows it needs. Pass the same bytes to every run:

```blood
let graph = onnx.compile_model_mapped(model_bytes)?
let outs = graph.run_mapped_fast(model_bytes, inputs)?
```

`run_mapped` (custom `blas.Blas`) and `run_mapped_parallel` (`ParBlas` + `ParIntGemm`) are also available. A dynamically quantized multilingual E5-small (449 MB, 384 MB of it word embeddings) runs in about 250 MB.

### Bounded `TensorScratchPool`

Reuse zero-initialized `Vec<f32>` buffers across inference calls in LIFO order (power-of-two size classes starting at 256 elements) with linear-type leak prevention:

```blood
let scratch = onnx.TensorScratchPool.new()?
let lease = scratch.acquire(1024u64)?
// ... fill and consume lease.buf ...
scratch.release(move lease) // or scratch.discard(move lease)
let stats = scratch.stats()
```

### Optional Vulkan 1.3 Acceleration (`onnx_vk`)

`VulkanAccel.try_open()` probes the first discrete GPU and honors `ONNX_VULKAN=0` (disable) and `ONNX_VULKAN_IGPU=1` (allow integrated GPUs). For explicit programmatic control without `std.sys.Env`, use `VulkanAccel.try_open_with(VkOptions { enabled: true, allow_igpu: false })`.

```blood
provide { onnx_vk.VkDriver } {
    match onnx_vk.VulkanAccel.try_open() {
        .Some(vk) => {
            defer onnx_vk.VulkanAccel.close(move vk)
            if vk.self_probe() {
                provide { onnx_vk.VkGpuAccel(vk.share()) } {
                    graph.prewarm_gpu()
                    let outs = graph.run_with_gpu([("input", x)])?
                }
            }
        }
        .None => {
            // Automatic CPU fallback via onnx.NoGpuAccel or graph.run_parallel(...)
        }
    }
}
```

## Development

```sh
blood pkg fetch
blood check --all-errors
blood lint
BLOOD_TEST_VM=1 blood test
blood test --engine native
bandage audit
```

## License

Apache-2.0 — see [LICENSE](LICENSE).