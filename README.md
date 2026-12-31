# blood-onnx

[![BloodPkg](https://bloodpkg.org/badge/adonm/blood-onnx.svg)](https://bloodpkg.org/pkg/adonm/blood-onnx/)

Pure-[Blood](https://github.com/anomalyco/blood) ONNX inference engine: protobuf `ModelProto` decoder (`pkg/proto`), static-slot graph compiler, and `pkg/blas`-backed tensor executor with L1-packed AVX2/FMA `FastBlas`/`ParBlas` and SIMD `u8x32.usdot` INT8 micro-kernels. Zero `unsafe`, zero FFI, zero I/O (`caps: [.Scheduler]`).

## Supported Operators

- **Linear / Convolution:** `Conv` (1D), `ConvTranspose` (1D), `MatMul` (2D & batched), `MatMulInteger`, `ConvInteger`, `Gemm`
- **Normalization & Activations:** `LayerNormalization`, `Softmax`, `Relu`, `Elu`, `Sigmoid`, `Tanh`, `Erf`, `Sqrt`, `Exp`, `Sin`, `Cos`, `Neg`, `Reciprocal`
- **Elementwise & Reduction:** `Add`, `Sub`, `Mul`, `Div`, `Pow`, `Clip`, `Equal`, `Less`, `LessOrEqual`, `Greater`, `GreaterOrEqual`, `And`, `Not`, `Where`, `Cast`, `ReduceMean`, `ReduceSum`, `ReduceL2`
- **Quantization & Recurrence:** `DynamicQuantizeLinear`, `DequantizeLinear`, `MatMulInteger`, `ConvInteger`, `DynamicQuantizeLSTM` (`uint8` / `int8` tensors)
- **Shape & Routing:** `Constant`, `ConstantOfShape`, `Identity`, `Shape`, `Range`, `Reshape`, `Transpose`, `Slice`, `Expand`, `Tile`, `Concat`, `Split`, `Gather`, `Unsqueeze`, `Squeeze`, `Pad` (constant, reflect & edge), top-level `If` branch lowering

## Installation

```sh
blood pkg add github:adonm/blood-onnx@v0.4.0 --name onnx
```

Or in `package.blood`:

```blood
deps: [
    Dep {
        name: "onnx"
        source: .Git { url: "https://github.com/adonm/blood-onnx.git", tag: "v0.4.0" }
        caps: [.Scheduler]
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

## Development

```sh
blood check --all-errors
blood lint src
BLOOD_TEST_VM=1 blood test
blood test --engine native
bandage
```

## License

Apache-2.0 — see [LICENSE](LICENSE).