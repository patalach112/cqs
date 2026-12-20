# ARCHIPELAGO - THINGS TO-DO

## PELAGOS ENGINE v0.0.1-dev.1

## Development

- [x] C++20
- [x] MSYS2 MINGW64
- [x] CMake
- [x] Ninja
- [x] Singleplayer development priority
- [x] Project structure

## Implemented - awaiting verification

- [x] SDL3 window
- [x] OpenGL 4.5
- [x] GLEW initialization
- [x] Keyboard input
- [x] Mouse input
- [x] Free camera
- [x] Delta time
- [x] Shader compilation
- [x] Mesh buffers
- [x] Procedural island
- [x] Terrain normals
- [x] Terrain colors
- [x] Basic ocean waves
- [x] Directional lighting
- [x] Distance fog
- [x] FPS counter
- [x] VSync toggle
- [x] Fullscreen
- [x] Wireframe
- [x] Seed regeneration
- [x] Build scripts

## Testing

- [x] Successful CMake configuration
- [x] Successful compilation
- [x] Successful launch
- [x] Terrain rendering verified
- [x] Ocean rendering verified
- [ ] Controls verified
- [x] Performance measured

## Next development tasks

- [ ] F3 debug overlay
- [ ] Dynamic sky
- [ ] Sun rendering
- [ ] Terrain textures
- [ ] Player walking
- [ ] Gravity
- [ ] Terrain collision
- [ ] Swimming
- [ ] Diving
- [ ] Chunk system
- [ ] World streaming
- [ ] Archipelago generation
- [ ] Vegetation
- [ ] Dynamic day and night
- [ ] Save system

## Multiplayer - deferred

- [ ] Dedicated server
- [ ] Network synchronization
- [ ] Player replication
- [ ] Voice chat

# v0.0.2-dev.1 - Natural World Update

## Implemented - awaiting local verification

- [x] Improved seed hashing
- [x] Domain warped terrain
- [x] Mountain distribution masks
- [x] Wider beaches
- [x] Lowlands
- [x] Irregular coastlines
- [x] GPU terrain heightmap
- [x] Depth-based ocean colors
- [x] Turquoise shallow water
- [x] Procedural coastal foam
- [x] Multidirectional waves
- [x] Small water ripples
- [x] Procedural terrain details
- [x] Atmospheric sky gradient
- [x] Visible sun
- [x] Solar glow
- [x] Procedural animated clouds
- [x] FPS limiter
- [x] Background FPS limiter

## Testing

- [x] Compilation verified
- [x] Sky verified
- [x] Ocean verified
- [x] Terrain verified
- [x] Seed variation verified
- [x] FPS limiter verified
- [ ] Performance benchmark

## Future development

- [ ] Dynamic sun movement
- [ ] Day and night cycle
- [ ] Stars
- [ ] Moon
- [ ] PBR terrain materials
- [ ] Real terrain textures
- [ ] Cascaded shadow maps
- [ ] Dynamic vegetation
- [ ] Grass rendering
- [ ] Trees
- [ ] Rocks
- [ ] First-person walking
- [ ] Terrain collision

# v0.0.2-dev.2 - Terrain Overhaul

## Implemented - awaiting verification

- [x] Independent island generator module
- [x] Deterministic island profiles
- [x] Lowlands
- [x] Coastal plains
- [x] Rolling hills
- [x] Highlands
- [x] Mountain ranges
- [x] Volcanic crater terrain
- [x] Optional mountain generation
- [x] Irregular coastlines
- [x] Peninsula generation
- [x] Bay generation
- [x] Terrain smoothing
- [x] Terrain generation profiling
- [x] Land area measurement
- [x] Buildable land estimation
- [x] Improved procedural terrain materials
- [x] Triplanar rock noise
- [x] Soil variations
- [x] Dry and wet grass colors
- [x] Wet sand
- [x] Local terrain occlusion approximation
- [x] Heightmap-based terrain shadow approximation

## Testing

- [ ] Successful compilation
- [ ] Successful shader compilation
- [ ] Flat islands confirmed
- [ ] Hills confirmed
- [ ] Mountains confirmed
- [ ] Volcano confirmed
- [ ] Terrain appearance approved
- [ ] Performance measured

## v0.0.2-dev.2 - Terrain Overhaul

- [x] Compilation confirmed by local gameplay screenshots
- [x] Terrain shader running
- [x] Islands without mandatory mountains
- [x] Flat island generation observed
- [x] Hilly island generation observed
- [x] Different terrain profiles observed
- [x] Ocean and terrain rendering together
- [ ] Volcanic terrain visually verified
- [ ] Final terrain appearance approved
- [ ] Uncapped performance benchmark

## v0.0.2-dev.3 - Large Islands and Ground Materials

### Prepared code

- [x] Texture resource class
- [x] stb_image integration code
- [x] Mipmap generation
- [x] Anisotropic filtering support
- [x] sRGB texture loading support
- [x] Terrain material download script

### Integration

- [x] Confirm downloaded texture assets
- [x] Increase island size approximately 4x
- [x] Increase generation area to 2560m
- [x] Increase ocean area to 6400m
- [x] Increase terrain mesh resolution
- [x] Adjust camera and visibility distance
- [x] Integrate photographic grass material
- [x] Integrate photographic sand material
- [x] Integrate photographic rock material
- [x] Integrate photographic soil material
- [x] Reduce visible texture repetition
- [x] Update terrain material blending
- [x] Update shoreline scale

### Testing

- [x] Successful compilation
- [x] Texture loading verified
- [x] Large island generation verified
- [ ] Close-up terrain appearance approved
- [ ] Aerial terrain appearance approved
- [ ] GPU performance measured
- [x] Terrain generation time measured

### Future terrain technology

- [ ] Terrain chunks
- [ ] Dynamic terrain LOD
- [ ] Background terrain generation
- [ ] Normal maps
- [ ] Roughness maps
- [ ] Physically based terrain materials
- [ ] Geological erosion
- [ ] Large-scale archipelago generation


## v0.0.2-dev.4 - Climate and Natural Ground

### Prepared implementation

- [x] Independent climate module
- [x] Seed-based temperature
- [x] Seed-based humidity
- [x] Elevation temperature adjustment
- [x] Local humidity variation
- [x] Terrain exposure influence
- [x] Climate profiles
- [x] Climate-dependent material selection
- [x] Stochastic material sampling
- [x] Triangular texture blending
- [x] Multi-scale ground variation
- [x] Distance-based material blending
- [x] Sparse vegetation simulation
- [x] Missing material fallback
- [x] Climate regeneration on F5

### Local verification

- [x] New grass textures downloaded
- [ ] All three grass materials loaded
- [x] C++ compilation successful
- [x] GLSL compilation successful
- [ ] Correct climate changes on F5
- [ ] Repeating grass pattern resolved
- [ ] Ground-level appearance approved
- [ ] Aerial appearance approved
- [ ] Performance measured

### Future environment development

- [ ] Geographic latitude
- [ ] Rainfall simulation
- [ ] Soil water retention
- [ ] Seasonal dry and wet periods
- [ ] Independent biome distribution
- [ ] Snow and frost materials
- [ ] Dedicated desert materials
- [ ] Dedicated tundra materials
- [ ] 3D grass vegetation
- [ ] Grass wind animation
- [ ] Vegetation density simulation
- [ ] Climate-dependent tree species
- [ ] Dynamic ecosystem
- [ ] Ocean horizon correction


## Installation Hotfix 005

- [x] Identified AWK syntax issue
- [x] Prepared corrected C++ integration script
- [x] Prepared corrected GLSL integration script
- [x] Added source installation verification
- [x] Successful dev.4 compilation
- [x] Successful dev.4 runtime verification
- [ ] Climate visuals verified
- [ ] Texture repetition resolved

## v0.0.2-dev.3 Performance observations

GPU: NVIDIA GeForce GTX 970
OpenGL: 4.5
Terrain triangles: 1,179,648
Ocean triangles: 524,288
Observed CPU generation: 883-1054 ms

- [x] All six island generation profiles observed in logs
- [x] CPU generation time measured
- [ ] Background terrain generation
- [ ] Reduce synchronous regeneration stalls


## v0.0.2-dev.5 - Performance and Environmental Overhaul

### Stage A - Prepared rendering changes

- [x] Distance-dependent material quality
- [x] Reduced distant texture sampling
- [x] Reduced procedural noise complexity
- [x] Reduced terrain shadow sample count
- [x] Distance-dependent terrain occlusion
- [x] Conditional rock texture sampling
- [x] Conditional sand texture sampling
- [x] Conditional soil texture sampling
- [x] Distant photographic ground detail
- [x] Revised climate color palette
- [x] Reduced artificial soil patches
- [x] Rocky coastline material variation
- [x] Reduced anisotropic filtering to 8x
- [x] Terrain backface culling

### Stage A - Local verification

- [x] Compilation successful
- [x] Shader compilation successful
- [x] Terrain orientation verified
- [ ] Material LOD transitions approved
- [ ] Distant landscape appearance approved
- [ ] Ground appearance approved
- [ ] Uncapped performance benchmark
- [ ] GPU and CPU frame profiling

### Stage B - World optimization

- [ ] Terrain chunks
- [ ] Frustum culling
- [ ] Terrain geometry LOD
- [ ] Seamless chunk transitions
- [ ] Background terrain generation
- [ ] Thread pool
- [ ] Streaming budget
- [ ] GPU timing queries
- [ ] F3 diagnostics overlay
- [ ] Graphics quality settings

### Stage C - Natural landscape

- [ ] More varied coastlines
- [ ] Coastal cliff geometry
- [ ] Mountain erosion
- [ ] Natural drainage valleys
- [ ] Sediment distribution
- [ ] Coastal boulders
- [ ] Geological formations
- [ ] Inland freshwater lakes
- [ ] Rivers

### Stage D - Living environment

- [ ] GPU vegetation instancing
- [ ] 3D grass
- [ ] Wildflowers
- [ ] Shrubs
- [ ] Ferns
- [ ] Deciduous trees
- [ ] Conifer trees
- [ ] Palm trees
- [ ] Climate-based species selection
- [ ] Natural forest clusters
- [ ] Vegetation wind animation
- [ ] Vegetation LOD

### Stage E - Atmosphere

- [ ] Camera-relative ocean geometry
- [ ] Continuous ocean horizon
- [ ] Atmospheric perspective
- [ ] Dynamic sunlight
- [ ] Cascaded shadow maps
- [ ] Physically based materials
- [ ] Normal and roughness maps


## v0.0.2-dev.6 - Civilization Terrain Update

### Confirmed previous build

- [x] dev.5 running
- [x] Terrain backface orientation working
- [x] Observed 279-332 FPS in normal rendering screenshots
- [x] Observed 123 FPS in wireframe screenshot

### Prepared geography system

- [x] New land elevation generator
- [x] Regional terrain profiles
- [x] Broad natural plains
- [x] Reduced micro elevation variation
- [x] Regional hill distribution
- [x] Offset mountain belts
- [x] Broad valley masks
- [x] Reduced negative inland elevations
- [x] Revised highlands
- [x] Revised rolling hills
- [x] Revised volcanic terrain
- [x] Gentle coastal elevation transitions

### Prepared material system

- [x] Long-distance grass texture sampling
- [x] Long-distance stochastic sampling
- [x] Extended near material distance
- [x] Long-distance rock textures
- [x] Increased material contrast
- [x] Climate-based material blending

### Settlement diagnostics

- [x] Maximum local slope measurement
- [x] Gentle terrain area
- [x] Largest continuous settlement square
- [x] Settlement center coordinates
- [ ] Maximum elevation range analysis
- [ ] Irregular settlement region detection
- [ ] Fresh water accessibility analysis
- [ ] Agricultural suitability analysis

### Local verification

- [x] Successful compilation
- [x] Successful shader compilation
- [x] Natural plains verified
- [ ] Mountains appearance approved
- [ ] Unwanted inland water holes resolved
- [ ] Suitable settlement areas confirmed
- [ ] Distant materials approved
- [ ] Ground-level materials approved
- [ ] Performance measured

### Future geography

- [ ] Hydraulic erosion
- [ ] Thermal erosion
- [ ] Sediment deposition
- [ ] Natural river networks
- [ ] Freshwater lakes
- [ ] Geological strata
- [ ] Rocky cliffs
- [ ] Natural harbors
- [ ] Large irregular islands
- [ ] Multiple connected islands


## v0.0.2-dev.7A - Hydrology and Ocean Overhaul

### Prepared implementation

- [x] Ocean connectivity flood fill
- [x] Isolated depression detection
- [x] GPU ocean connectivity mask
- [x] Suppression of inland ocean rendering
- [x] Variable continental shelf
- [x] Procedural seabed variation
- [x] Underwater sandbanks
- [x] Depth-dependent optical absorption
- [x] Approximate underwater material rendering
- [x] Sandy and rocky underwater materials
- [x] Simplified caustic lighting
- [x] Revised ocean Fresnel
- [x] Near-shore foam restriction
- [x] Revised sunlight reflections

### Local verification

- [ ] Successful C++ compilation
- [ ] Successful GLSL compilation
- [ ] No inland ocean surface
- [ ] No excessive foam under islands
- [ ] Natural shallow water appearance
- [ ] Coastline transitions verified
- [ ] Daylight water appearance approved
- [ ] Performance measured

## v0.0.2-dev.7B - Rivers

- [ ] River source generation
- [ ] Elevation-based drainage
- [ ] Flow accumulation
- [ ] River channel carving
- [ ] Independent river water mesh
- [ ] Downstream water flow
- [ ] Variable river width and depth
- [ ] Riverbed materials
- [ ] River currents
- [ ] River mouths
- [ ] Freshwater classification
- [ ] No ocean wave influence upstream
- [ ] Climate-dependent river generation

## v0.0.2-dev.7C - Inland hydrology

- [ ] Freshwater lakes
- [ ] Standing water bodies
- [ ] Watershed generation
- [ ] Tributaries
- [ ] Lake outlets
- [ ] Water storage
- [ ] Rainfall and evaporation
- [ ] Flooding
- [ ] Droughts
- [ ] Dams and canals
- [ ] Dynamic terrain-water interaction

## Future ocean technology

- [ ] Depth-dependent wave displacement
- [ ] Shore wave breaking
- [ ] Camera-relative ocean geometry
- [ ] Continuous horizon
- [ ] True underwater refraction
- [ ] Underwater camera rendering
- [ ] Deep ocean bathymetry
- [ ] Tides
- [ ] Ocean currents
- [ ] Water salinity
- [ ] Water temperature
- [ ] Ocean freezing

