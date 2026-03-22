# Ray Tracing Engine

A high-performance, physically-based ray tracing engine built in **C++20** with Monte Carlo path tracing, BVH acceleration, and multi-threaded rendering via OpenMP.

## Features

- **Geometry**: Spheres, infinite planes, triangles, axis-aligned rectangles, AABB
- **BVH Acceleration**: Bounding Volume Hierarchy with Surface Area Heuristic (SAH) for O(log n) ray-scene intersection
- **Materials**: Lambertian (diffuse), metallic (with configurable fuzz), dielectric (glass with Schlick's approximation)
- **Textures**: Solid color, procedural checkerboard, image-based (via stb_image), Perlin noise (turbulence, marble, wood)
- **Lighting**: Point lights, area lights with soft shadows, emissive materials
- **Path Tracing**: Monte Carlo global illumination with importance sampling and cosine-weighted hemisphere sampling
- **Camera**: Configurable FOV, depth of field (thin lens model), motion blur support
- **Anti-Aliasing**: Multi-sample per pixel with stratified (jittered) sampling
- **Scene Loader**: JSON-based scene description format (via nlohmann/json)
- **Parallel Rendering**: OpenMP multi-threaded scanline rendering with dynamic scheduling
- **Tone Mapping**: Reinhard, Reinhard Extended, ACES Filmic, and gamma correction
- **OBJ Loader**: Import triangle meshes from Wavefront .obj files with smooth shading and UV support

## Tech Stack

| Component       | Technology           |
|-----------------|----------------------|
| Language        | C++20                |
| Build System    | CMake 3.20+          |
| Testing         | Google Test 1.14     |
| Parallelism     | OpenMP               |
| Image I/O       | stb_image, stb_image_write |
| Scene Format    | JSON (nlohmann/json) |

## Building

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Usage

```bash
# Render built-in Cornell Box scene
./raytracer --demo cornell --output cornell.png

# Render spheres showcase
./raytracer --demo spheres --output spheres.png --samples 256

# Render random scene with motion blur
./raytracer --demo random --output random.png

# Load custom scene from JSON
./raytracer --scene ../scenes/cornell_box.json --output my_render.png

# Override settings
./raytracer --demo cornell --width 1920 --height 1080 --samples 512 --depth 100
```

### Command Line Options

| Option           | Description                        | Default        |
|------------------|------------------------------------|----------------|
| `--scene <file>` | Load scene from JSON file          | —              |
| `--demo <name>`  | Built-in scene: cornell, spheres, random | cornell   |
| `--output <file>`| Output path (.png, .bmp, .hdr)     | output.png     |
| `--width <n>`    | Image width in pixels              | scene default  |
| `--height <n>`   | Image height in pixels             | scene default  |
| `--samples <n>`  | Samples per pixel                  | scene default  |
| `--depth <n>`    | Maximum ray bounce depth           | scene default  |

## JSON Scene Format

```json
{
    "render": {
        "width": 800,
        "height": 600,
        "samples": 128,
        "max_depth": 50,
        "gamma": 2.2,
        "background": [0.7, 0.8, 1.0]
    },
    "camera": {
        "look_from": [13, 2, 3],
        "look_at": [0, 0, 0],
        "fov": 20.0,
        "aperture": 0.1,
        "focus_dist": 10.0
    },
    "objects": [
        {
            "type": "sphere",
            "center": [0, 1, 0],
            "radius": 1.0,
            "material": { "type": "dielectric", "ior": 1.5 }
        }
    ],
    "lights": [
        {
            "type": "point",
            "position": [10, 10, 10],
            "color": [1, 1, 1],
            "intensity": 100.0
        }
    ]
}
```

## Running Tests

```bash
cd build
ctest --output-on-failure
# or
./raytracer_tests
```

## Architecture

```
src/
├── core/           # Vec3, Ray, AABB, HitRecord, Hittable, ONB
├── geometry/       # Sphere, Plane, Triangle, AARect
├── acceleration/   # BVH with SAH
├── materials/      # Lambertian, Metal, Dielectric, DiffuseLight
├── textures/       # Solid, Checker, Image, Perlin Noise
├── camera/         # Camera with DOF and motion blur
├── lighting/       # Point and area lights, direct lighting
├── rendering/      # Path tracer with stratified sampling
├── scene/          # JSON scene loader, built-in demo scenes
├── utils/          # OBJ loader, image I/O, tone mapping
└── main.cpp        # CLI entry point
```

## License

MIT
