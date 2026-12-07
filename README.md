# ParallaxForge

**Offline-first C++23 parallax scene chatbot · cinematic 2D / 2.5D background generation · complete depth mathematics**

![ParallaxForge cinematic forest-ruins hero](assets/parallaxforge-hero.png)

ParallaxForge turns art direction and depth math into layered worlds: distant mountain ranges, atmospheric forests, ancient ruins, torch-lit paths, and fast-moving foreground foliage. It ships with two local assistant profiles, a CPU 2D/2.5D compositor and perspective 3D mesh rasterizer, reusable projection/parallax equations, CMake builds, and tests.

> **Offline guarantee:** the core app makes no network calls and needs no API keys. The two included assistant models are deterministic local rule-based profiles, not bundled neural language models. Optional neural inference is not required.

## The two models

| Model | Role | Main work |
|---|---|---|
| `ParallaxMath` | Technical / mathematical | Depth conversion, projection, layer offsets, wrapping, atmospheric perspective, validation |
| `CinematicArtDirector` | Creative / scene design | Mood, palette, composition, depth hierarchy, dramatic lighting, forest and ruin presets |

Switch at the prompt with `model math` or `model art`.

## Build

Linux / macOS:
```bash
./scripts/build.sh
```
or:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pf-chat --render forest-ruins.ppm\n./build/pf-chat --render3d forest-ruins-3d.ppm
```

Windows (Visual Studio 2022+):
```powershell
.\scripts\build.ps1
```

No SDL, OpenGL, Vulkan, image library, Python runtime, network service, or external package is required for the core build. The renderer writes PPM images.

## Chat commands

```text
help
model math
formulas
layers
depth Mid 20
camera 120 0
render output.ppm\nrender3d output.ppm (CLI: pf-chat --render3d output.ppm)
model art
dramatic
forest
save my-scene.pfscene
load my-scene.pfscene
quit
```

## Mathematical foundation

\[
p=\frac{d_{ref}}{d}
\]
\[
o(t)=-p\,c(t)+v_{drift}t+o_0
\]
\[
W(o,T)=o-T\left\lfloor\frac{o}{T}\right\rfloor
\]
\[
f_{px}=\frac{H/2}{\tan(\theta_v/2)},\qquad
x=f_{px}\frac{X}{-Z},\quad y=f_{px}\frac{Y}{-Z}
\]
\[
k(p)=\operatorname{clamp}\left(1-e^{-\rho(1/p-1)},0,1\right)
\]
Atmospheric blending is performed in linear RGB. Full derivations, domains,
edge cases, horizon falloff, sRGB transfer, and true-3D requirements are in
[`docs/FORMULA_REFERENCE.md`](docs/FORMULA_REFERENCE.md).

## Current implementation status

- **IMPLEMENTED:** C++23 math library; 2D CPU procedural renderer; perspective-projected 3D triangle-grid terrain and cuboid ruins with z-buffer; pinhole projection primitive; depth-scaled parallax; negative-safe wrap; linear-light color conversion; horizon envelope; scene serialization; two offline assistant profiles; CLI; CMake; tests; CI workflow.
- **TESTED:** see [`BUILD_VALIDATION.txt`](BUILD_VALIDATION.txt) for the actual local build and test outcome.
- **NOT IMPLEMENTED:** near-plane polygon clipping (triangles crossing the near plane are currently rejected), texture import, GUI editor, GPU backend, bundled neural LLM weights, PNG/JPEG encoding.
- **NOT CLAIMED:** production game-engine certification or complete true-3D rendering. The 3D mode is a compact procedural mesh rasterizer with perspective projection and depth testing; it is not yet a general-purpose engine (no arbitrary mesh import, near-plane clipping, physically based materials, or GPU backend).

## Repository

```text
ParallaxForge/
├── .github/workflows/ci.yml
├── assets/                    # hero art + sample scene
├── docs/                      # equations, validation, math notes
├── include/parallaxforge/     # public C++ APIs
├── prompts/                   # master engineering/art prompt
├── scripts/                   # Linux/macOS + Windows build scripts
├── src/                       # renderer, scene, math, chatbot, CLI
├── tests/                     # dependency-free test suite
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## License
MIT — see [`LICENSE`](LICENSE).
