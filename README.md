<p align="center">
  <h1 align="center">ray-tracer-cpp</h1>
  <p align="center">A physically-based path tracer with BVH acceleration, built in C++20</p>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-blue?logo=cplusplus" alt="C++20" />
  <img src="https://img.shields.io/badge/build-CMake%203.20+-064F8C?logo=cmake" alt="CMake" />
  <img src="https://img.shields.io/badge/parallelism-OpenMP-darkgreen" alt="OpenMP" />
  <img src="https://img.shields.io/badge/testing-Google%20Test-red" alt="Google Test" />
  <img src="https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey" alt="Platform" />
  <img src="https://img.shields.io/badge/license-MIT-green" alt="License" />
</p>

---

A Monte Carlo path tracer implementing physically-based rendering with importance sampling, BVH acceleration (SAH), multiple material models (Lambertian, metal, dielectric, emissive), procedural and image-based textures, OBJ mesh loading, tone mapping, and multi-threaded tile-based rendering via OpenMP.

## Architecture

```mermaid
graph TB
    subgraph Input
        SceneJSON[Scene File<br/>JSON Config]
        OBJ[OBJ Meshes]
    end

    subgraph Scene["Scene Setup"]
        Loader[Scene Loader<br/>JSON Parser]
        Camera[Camera<br/>FOV, Defocus Blur, Look-at]
        BVH[BVH Tree<br/>SAH Construction]
    end

    subgraph Rendering["Rendering Pipeline"]
        Renderer[Tile-based Renderer<br/>OpenMP Parallel]
        PathTracer[Path Tracing<br/>Monte Carlo + Importance Sampling]
        Stratified[Stratified Sampling<br/>Jittered Grid]
    end

    subgraph Materials
        Lambertian[Lambertian<br/>Cosine-weighted PDF]
        Metal[Metal<br/>Specular + Fuzz]
        Dielectric[Dielectric<br/>Snell + Schlick]
        Emissive[DiffuseLight<br/>Area Lights]
    end

    subgraph Textures
        Solid[Solid Color]
        Checker[Checker Pattern]
        Perlin[Perlin Noise<br/>Turbulence, Marble, Wood]
        ImageTex[Image Texture<br/>stb_image]
    end

    subgraph Output
        ToneMap[Tone Mapping<br/>Reinhard, ACES, Gamma]
        Image[Image Output<br/>PNG, BMP, HDR, PPM]
    end

    Input --> Loader --> BVH
    Loader --> Camera
    Camera --> Renderer
    BVH --> PathTracer
    Renderer --> PathTracer
    PathTracer --> Stratified
    PathTracer --> Materials --> Textures
    PathTracer --> ToneMap --> Image
```

## Features

- **Path tracing** -- Monte Carlo global illumination with configurable bounce depth and samples per pixel
- **Importance sampling** -- cosine-weighted hemisphere sampling with light object importance sampling
- **Stratified sampling** -- jittered grid sampling for reduced noise at equal sample counts
- **BVH acceleration** -- Bounding Volume Hierarchy with Surface Area Heuristic for O(log n) ray intersection
- **Materials** -- Lambertian diffuse, metallic (configurable fuzz), dielectric glass (Schlick's approximation), emissive area lights
- **Textures** -- solid color, procedural checkerboard, Perlin noise (turbulence, marble, wood), image-based (via stb_image)
- **Geometry** -- spheres, infinite planes, triangles, OBJ mesh loading with smooth shading and UV support
- **Camera** -- configurable FOV, aspect ratio, defocus blur (thin lens depth of field), look-at positioning
- **Tile-based parallel rendering** -- OpenMP multi-threaded with dynamic scheduling and progress callback
- **Tone mapping** -- Reinhard, Reinhard Extended, ACES Filmic, and configurable gamma correction
- **Scene loading** -- JSON-based scene description format
- **Built-in demo scenes** -- Cornell Box, spheres showcase, random scene with motion blur
- **Unit tests** with Google Test (auto-fetched via FetchContent)

## Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++20 |
| Build System | CMake 3.20+ |
| Parallelism | OpenMP |
| Testing | Google Test 1.14 (FetchContent) |
| Image I/O | stb_image, stb_image_write |
| Scene Format | JSON (nlohmann/json) |
| Math | Custom Vec3 with full operator overloading |

## Project Structure

```
ray-tracer-cpp/
├── include/
│   ├── core/           # Vec3, Ray, AABB, HitRecord, Hittable, ONB
│   ├── geometry/       # Sphere, Plane, Triangle
│   ├── materials/      # Lambertian, Metal, Dielectric, DiffuseLight
│   ├── textures/       # SolidColor, Checker, Perlin, ImageTexture
│   ├── acceleration/   # BVH tree with SAH
│   ├── camera/         # Camera with defocus blur
│   ├── lighting/       # Point and area light definitions
│   ├── rendering/      # Tile-based renderer with progress callback
│   ├── scene/          # JSON scene loader + built-in demo scenes
│   └── utils/          # OBJ loader, image I/O, tone mapping
├── src/                # Implementation files (mirrors include/)
├── scenes/             # Example scene JSON files
├── tests/              # Google Test unit tests
├── third_party/        # stb_image header
└── CMakeLists.txt
```

## Quick Start

### Prerequisites

```bash
# macOS
brew install cmake libomp

# Ubuntu / Debian
sudo apt install cmake g++ libomp-dev

# Arch Linux
sudo pacman -S cmake gcc openmp
```

### Build

```bash
git clone https://github.com/damn8daniel/ray-tracer-cpp.git
cd ray-tracer-cpp
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

### Render

```bash
# Built-in Cornell Box scene
./raytracer --demo cornell --output cornell.png

# Spheres showcase with high quality
./raytracer --demo spheres --output spheres.png --samples 256

# Custom scene from JSON
./raytracer --scene ../scenes/cornell_box.json --output render.png

# Override settings
./raytracer --demo cornell --width 1920 --height 1080 --samples 512 --depth 100
```

### Run Tests

```bash
cd build
ctest --output-on-failure
```

## Command Line Options

| Option | Description | Default |
|--------|-------------|---------|
| `--scene <file>` | Load scene from JSON file | -- |
| `--demo <name>` | Built-in scene: `cornell`, `spheres`, `random` | `cornell` |
| `--output <file>` | Output path (.png, .bmp, .hdr) | `output.png` |
| `--width <n>` | Image width in pixels | scene default |
| `--height <n>` | Image height in pixels | scene default |
| `--samples <n>` | Samples per pixel | scene default |
| `--depth <n>` | Maximum ray bounce depth | scene default |

## CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `BUILD_TESTS` | `ON` | Build Google Test unit tests |
| `ENABLE_ASAN` | `OFF` | Enable AddressSanitizer |

## JSON Scene Format

```json
{
  "render": {
    "width": 800, "height": 600,
    "samples": 128, "max_depth": 50,
    "gamma": 2.2, "background": [0.7, 0.8, 1.0]
  },
  "camera": {
    "look_from": [13, 2, 3], "look_at": [0, 0, 0],
    "fov": 20.0, "aperture": 0.1, "focus_dist": 10.0
  },
  "objects": [
    {"type": "sphere", "center": [0, 1, 0], "radius": 1.0,
     "material": {"type": "dielectric", "ior": 1.5}}
  ],
  "lights": [
    {"type": "point", "position": [10, 10, 10],
     "color": [1, 1, 1], "intensity": 100.0}
  ]
}
```

## License

MIT
