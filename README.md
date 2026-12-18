# tinydrive

A from-scratch learning project in modern C++ (C++20):

1. **`tml`**: a tiny ML library in the spirit of PyTorch (tensors, autograd,
   layers, optimizers), with no ML framework dependencies.
2. **`sim`**: a top-down 2D driving simulator with simple car physics and a
   rendered camera view.
3. **`drive`**: driving code that uses `tml` to drive a car through an
   abstract **`vehicle`** interface, first in the simulator, and later on a
   real RC car with a Raspberry Pi 5.

The point is to learn: C++ in depth, data structures, operating systems,
computer architecture, and the math behind ML and robotics. Simple first;
optimize only after measuring.

## Layout

```
tinydrive/
├── CMakeLists.txt, CMakePresets.json
├── cmake/            warnings, sanitizers, -march=native, third-party deps
├── tml/              ML library        include/tml/  src/  tests/
├── vehicle/          abstract vehicle interface (camera in, steering/throttle out)
├── sim/              2D simulator, implements vehicle
├── drive/            driving policies; depends on tml + vehicle, never sim
├── apps/             executables that wire sim/real car + drive together
├── examples/         small tml programs (XOR, MNIST MLP, CNN, ...)
├── benchmarks/       Google Benchmark targets (memory baseline, matmul, ...)
├── tools/            Python: datasets, NumPy cross-checks, benchmark plots
├── data/             datasets, recordings, checkpoints (git-ignored)
└── .github/workflows CI: x86-64 gcc, x86-64 clang+ASan, aarch64 gcc
```

Dependency graph (enforced by CMake target links):

```
tml ─────────┐
             ├──> drive ──┐
vehicle ─────┤            ├──> apps
             └──> sim ────┘
```

Third-party code is used only for testing and measurement (GoogleTest, Google
Benchmark, fetched automatically by CMake). The library, simulator and
driving code use only the standard library.

## Building

Requires CMake ≥ 3.25, Ninja, and GCC ≥ 12 or Clang ≥ 15.

```sh
cmake --preset debug          # or: release, profile, asan, tsan, ci
cmake --build --preset debug
ctest --preset debug
```

| Preset    | Purpose                                                      |
|-----------|--------------------------------------------------------------|
| `debug`   | `-O0 -g`, day-to-day development                              |
| `release` | `-O3 -march=native` (`-mcpu=native` on ARM): benchmarks        |
| `profile` | `-O2 -g`, frame pointers, native: `perf record -g`             |
| `asan`    | Debug + AddressSanitizer + UndefinedBehaviorSanitizer        |
| `tsan`    | ThreadSanitizer, once kernels are multithreaded              |
| `ci`      | Debug with warnings as errors                                |

In CLion, presets show up automatically as CMake profiles (Settings → Build,
Execution, Deployment → CMake). Use the WSL toolchain on the PC and the
remote toolchain on the Pi.

Benchmarks:

```sh
cmake --preset release && cmake --build --preset release
./build/release/benchmarks/tml_bench --benchmark_out=results.json --benchmark_out_format=json
```

## Milestones

- [ ] **1. Repo setup**: CMake, tests, benchmarks, examples, CI
- [ ] **2. Tensors**: shape/strides/dtype/storage, basic ops, broadcasting;
      naive matmul → cache-blocked → SIMD (AVX2 / NEON) → multithreaded
- [ ] **3. Autograd**: reverse-mode autodiff, gradient checks, MLP on MNIST
- [ ] **4. Convolution**: conv layer (im2col + matmul), small CNN
- [ ] **5. Simulator**: 2D world, car physics, rendered camera, `vehicle` interface
- [ ] **6. Behavior cloning**: record frames + manual steering, train, drive laps autonomously
- [ ] **7. Embedded performance**: int8 quantization, real-time inference on the Pi 5
- [ ] **8. Mapping and navigation**: build a map, label objects, plan and drive routes
- [ ] **9. Attention**: small transformer turning "go to the desk" into navigation goals
- [ ] **10. Real car**: move to an RC car + Pi, collect real data, fine-tune

## Targets

| Machine          | CPU                       | SIMD          |
|------------------|---------------------------|---------------|
| Dev PC (WSL2)    | x86-64                    | AVX2 / FMA    |
| Raspberry Pi 5   | 4× Cortex-A76, 16 GB RAM  | NEON (ASIMD)  |
