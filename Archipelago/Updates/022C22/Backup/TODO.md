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


<!-- UPDATE-009-RIVERS -->

# ARCHIPELAGO v0.0.2-dev.7B
## Rivers, Larger Islands & Optimization

### Previous update - dev.7A

- [x] Ocean connectivity implementation.
- [x] Procedural underwater shelf implementation.
- [x] Depth-dependent ocean rendering.
- [x] Coastal foam shader implementation.
- [x] Successful game launch confirmed by screenshots.
- [x] Aerial rendering confirmed on seeds 84729514-84729516.
- [ ] Verify isolated inland depressions.
- [ ] Verify ocean visibility from beneath terrain.
- [ ] Remove repeating shallow seabed patterns.
- [ ] Improve underwater rendering.

### River generation

- [ ] Deterministic river generation.
- [ ] Climate-dependent river probability.
- [ ] Islands without rivers.
- [ ] Multiple independent rivers per island.
- [ ] Terrain elevation analysis.
- [ ] Downstream drainage routing.
- [ ] Flow accumulation.
- [ ] Natural river meanders.
- [ ] Physical riverbed carving.
- [ ] Variable channel width.
- [ ] Variable channel depth.
- [ ] Independent freshwater surface.
- [ ] Downstream water animation.
- [ ] Ocean-independent river levels.
- [ ] River mouths.
- [ ] Inland terminal basins.
- [ ] River generation diagnostics.

### Advanced hydrology

- [ ] Tributaries and river confluences.
- [ ] Independent lakes.
- [ ] Wetlands and floodplains.
- [ ] River deltas.
- [ ] Rapids and waterfalls.
- [ ] Seasonal rivers.
- [ ] Groundwater and infiltration.
- [ ] Water volume conservation.
- [ ] Dynamic flooding.
- [ ] Dams and artificial canals.
- [ ] Navigable rivers.
- [ ] Freshwater and saltwater interaction.

### Larger islands

- [ ] Increase island horizontal dimensions by approximately 35%.
- [ ] Increase generation bounds to 3456 metres.
- [ ] Preserve material scale.
- [ ] Preserve natural beach widths.
- [ ] Preserve suitable settlement areas.
- [ ] Validate coastline generation bounds.
- [ ] Larger river valleys.

### Performance

- [ ] Record uncapped baseline performance.
- [ ] Terrain chunk system.
- [ ] Frustum culling.
- [ ] Geometry LOD.
- [ ] Seamless LOD transitions.
- [ ] Riverbank geometry preservation.
- [ ] Ocean chunk optimization.
- [ ] Ocean distance-dependent geometry.
- [ ] Terrain shader optimization.
- [ ] Ocean shader optimization.
- [ ] Multithreaded CPU terrain generation.
- [ ] GPU frame timing.
- [ ] CPU frame timing.
- [ ] F3 performance diagnostics.
- [ ] Frame-time and stutter measurements.

### Development mode

- [x] Singleplayer development only.
- [ ] Multiplayer (deferred).


<!-- UPDATE-009-IMPLEMENTATION -->

# v0.0.2-dev.7B - Implementation status

Legend:
- GREEN = confirmed by actual runtime testing.
- TEST = implementation prepared, awaiting validation.

## Confirmed baseline

- [x] GREEN: dev.7A successful game startup.
- [x] GREEN: Ocean connectivity diagnostics.
- [x] GREEN: Terrain settlement analysis.
- [x] GREEN: CPU detected - Intel Core i5-3470, 4C/4T.
- [x] GREEN: GPU detected - NVIDIA GTX 970.
- [x] GREEN: Baseline terrain generation 940-970 ms.

## Prepared code

- [x] TEST: Deterministic river generation.
- [x] TEST: Climate-dependent river probability.
- [x] TEST: Islands without rivers.
- [x] TEST: Multiple independent river routes.
- [x] TEST: Elevation-dependent drainage routing.
- [x] TEST: Approximate flow accumulation.
- [x] TEST: Physical channel carving.
- [x] TEST: Variable river widths.
- [x] TEST: Variable river depths.
- [x] TEST: Inland terminal pools.
- [x] TEST: Ocean outlets.
- [x] TEST: Independent river water mesh.
- [x] TEST: Animated freshwater shader.
- [x] TEST: River generation diagnostics.
- [x] TEST: Larger island radii.
- [x] TEST: 3456 metre generation bounds.
- [x] TEST: Parallel height generation.
- [x] TEST: Nearshore ocean wave attenuation.

## Runtime validation required

- [ ] Compile dev.7B.
- [ ] Validate shader compilation.
- [ ] Test rivers from above.
- [ ] Test river banks at ground level.
- [ ] Test river mouths.
- [ ] Test terminal river basins.
- [ ] Test F5 regeneration without stale river meshes.
- [ ] Compare terrain generation time.
- [ ] Compare uncapped FPS.
- [ ] Validate no river disappearance during ocean waves.

## Next performance stage

- [ ] Terrain chunks.
- [ ] Geometry LOD.
- [ ] Frustum culling.
- [ ] Ocean geometry LOD.
- [ ] Asynchronous world generation.
- [ ] GPU and CPU timing diagnostics.
- [ ] Local riverbank mesh refinement.


<!-- UPDATE-010-HYDROCLIMATE -->

# ARCHIPELAGO v0.0.2-dev.7C
## Advanced River Geography & Climate

### Confirmed dev.7B results

- [x] GREEN: Successful dev.7B compilation.
- [x] GREEN: Successful shader compilation.
- [x] GREEN: Four CPU generation workers.
- [x] GREEN: Larger generated islands.
- [x] GREEN: Terrain generation reduced to approximately 303-355 ms.
- [x] GREEN: Ocean-outlet river generation.
- [x] GREEN: Inland terminal river generation.
- [x] GREEN: Naturally generated dry islands.
- [x] GREEN: Multiple independent rivers.
- [x] GREEN: Visible river surfaces.
- [x] GREEN: F5 river regeneration.
- [x] GREEN: River geometry statistics.
- [x] GREEN: River generation timing diagnostics.

### Prepared dev.7C code

- [x] TEST: Hydroclimate model.
- [x] TEST: Temperature-dependent evaporation.
- [x] TEST: Cold climate flow reduction.
- [x] TEST: Land-area-dependent river dimensions.
- [x] TEST: Catchment-dependent river dimensions.
- [x] TEST: Slope-dependent channel widths.
- [x] TEST: Climate-dependent channel depths.
- [x] TEST: Lowland meanders.
- [x] TEST: Cross-island tidal channel routing.
- [x] TEST: Opposite coastline detection.
- [x] TEST: Tidal channel surface animation.
- [x] TEST: Stable river animation phase.
- [x] TEST: Variable terminal pool dimensions.

### Validation

- [ ] Compile dev.7C.
- [ ] Validate both tidal channel entrances.
- [ ] Check cross-island channels for dry gaps.
- [ ] Check excessive terrain excavation.
- [ ] Check river self-intersections.
- [ ] Compare wet and dry climate river profiles.
- [ ] Verify river bank geometry from ground level.
- [ ] Verify ocean and river surface transitions.
- [ ] Measure uncapped FPS.

### Future hydrology

- [ ] Real precipitation and runoff model.
- [ ] Large freshwater rivers traversing most of an island.
- [ ] Tributaries.
- [ ] Floodplains.
- [ ] Natural lake basins.
- [ ] Real astronomical tides.
- [ ] Salinity propagation.
- [ ] Seasonal water storage.
- [ ] Local fine geometry for small streams.
- [ ] Dynamic water volume conservation.
- [ ] Boat navigation depth queries.
- [ ] River sediment and gravel banks.


<!-- UPDATE-011-WATER-INTEGRATION -->

# ARCHIPELAGO v0.0.2-dev.7D
## Water Integration & Random Worlds

### Confirmed dev.7C results

- [x] GREEN: Successful dev.7C game launch.
- [x] GREEN: Cross-island channel geometry.
- [x] GREEN: Channel visible from aerial perspective.
- [x] GREEN: Channel path between opposite coastlines.
- [x] GREEN: Curved channel route on seed 84729514.
- [x] GREEN: Reproduced overlapping ocean/channel surfaces.
- [x] GREEN: Reproduced sharp water color transition.

### Prepared dev.7D code

- [x] TEST: Random initial world seed.
- [x] TEST: Random F5 world regeneration.
- [x] TEST: Manual seed override using ARCH_SEED.
- [x] TEST: Immediate repeated seed prevention.
- [x] TEST: Increased natural cross-channel attempt frequency.
- [x] TEST: Channel distribution diagnostics.
- [x] TEST: Unified ocean and tidal channel water surface.
- [x] TEST: Removal of duplicate tidal water geometry.
- [x] TEST: Channel ocean connectivity recalculation.
- [x] TEST: Extended tidal entrances.
- [x] TEST: Channel seabed transitions.
- [x] TEST: Freshwater estuary material blending.

### Runtime validation

- [ ] Compile dev.7D.
- [ ] Test random game startup.
- [ ] Test random F5 generation.
- [ ] Test fixed seed reproducibility.
- [ ] Verify natural channel distribution across 30+ seeds.
- [ ] Verify both channel entrances.
- [ ] Verify no intersecting channel water surfaces.
- [ ] Verify no dry channel sections.
- [ ] Verify independent freshwater levels.
- [ ] Test freshwater estuary blending.
- [ ] Compare uncapped rendering performance.

### Remaining water work

- [ ] Spatially varying ocean currents.
- [ ] Physically consistent tidal currents.
- [ ] Real salinity transition and sediment transport.
- [ ] Local wave damping in narrow channels.
- [ ] Natural gravel and sediment banks.
- [ ] Refraction and underwater rendering.
- [ ] Dynamic water conservation.
- [ ] Continuous ocean horizon.


<!-- UPDATE-012-NAVIGATION -->

# ARCHIPELAGO v0.0.2-dev.7E
## Navigable Waterways & World Cleanup

### Confirmed dev.7D

- [x] GREEN: Successful game launch.
- [x] GREEN: Large non-sequential world seed observed.
- [x] GREEN: Marine channel visible across island.
- [x] GREEN: Improved marine entrance appearance in screenshot.
- [x] GREEN: 139 FPS observed with VSync disabled in supplied view.

### Prepared dev.7E implementation

- [x] TEST: Deeper freshwater rivers.
- [x] TEST: Wider freshwater river variants.
- [x] TEST: Natural marine channel profile.
- [x] TEST: Deep shipping channel profile.
- [x] TEST: Rare major natural straits.
- [x] TEST: Wider deep-water channel cross sections.
- [x] TEST: Reduced internal channel depth fluctuations.
- [x] TEST: Extended offshore approaches.
- [x] TEST: Actual terrain triangle depth sampling.
- [x] TEST: Sampled 12 metre navigation corridor.
- [x] TEST: Shallowest point coordinates.
- [x] TEST: Generation counter.
- [x] TEST: Reset previous generation draw counts.
- [x] TEST: Release obsolete freshwater GPU buffers.
- [x] TEST: Rebind current world height and ocean textures.

### Runtime validation

- [ ] Compile dev.7E.
- [ ] Verify deeper marine channels.
- [ ] Verify rare wide channels.
- [ ] Inspect both ocean approaches.
- [ ] Test freshwater and dry island transitions.
- [ ] Check repeated regeneration for stale geometry.
- [ ] Check GPU memory after repeated F5 regeneration.
- [ ] Verify navigation diagnostics.
- [ ] Verify no accidental channel blockages.

### Future navigation system

- [ ] Ship hull buoyancy.
- [ ] Dynamic displacement and draft.
- [ ] Grounding and keel collision.
- [ ] Ship turning radius.
- [ ] Ship cargo-dependent draft.
- [ ] Tidal navigation restrictions.
- [ ] Underwater obstacle detection.
- [ ] Navigational charts.
- [ ] Dredging and artificial waterways.
- [ ] Harbours and shipyards.


<!-- UPDATE-012-HOTFIX-1B -->

### v0.0.2-dev.7E — Hotfix 1B

- [x] Repair malformed C++ output statements.
- [x] Restore successful compilation.
- [ ] Test navigable waterways.
- [ ] Test world regeneration cleanup.
- [ ] Verify minimum channel depths.
- [ ] Verify memory stability during regeneration.


<!-- UPDATE-013-DIAGNOSTICS -->

# PELAGOS ENGINE - Performance Development

## dev.7E - Navigable Waterways

- [x] Restore successful compilation.
- [x] Implement deeper river generation.
- [x] Implement variable river width profiles.
- [x] Implement marine channel profiles.
- [x] Implement navigation depth analysis.
- [x] Implement old river buffer cleanup.
- [ ] Confirm minimum navigable depths across seeds.
- [ ] Verify repeated world regeneration.
- [ ] Verify long-term memory stability.

## dev.8A - Performance and Diagnostics

### Implemented - pending runtime verification

- [x] GPU timestamp query system.
- [x] Asynchronous GPU query collection.
- [x] Sixteen-slot GPU timing ring buffer.
- [x] F3 diagnostics toggle.
- [x] Frame time monitoring.
- [x] Average FPS calculation.
- [x] One percent low FPS calculation.
- [x] CPU render submission timing.
- [x] Window swap timing.
- [x] GPU terrain timing.
- [x] GPU ocean timing.
- [x] GPU river timing.
- [x] GPU sky timing.
- [x] Frame stutter detection.
- [x] Periodic performance reports.
- [x] Compile dev.8A.
- [x] Confirm GPU queries on GTX 970.
- [ ] Establish baseline performance measurements.
- [ ] Measure profiler overhead.

## dev.8B - Terrain Chunk System

- [x] Divide terrain into independent chunks.
- [x] Shared world coordinate grid.
- [x] Per-chunk bounding boxes.
- [ ] Preserve terrain normals across chunk borders.
- [ ] Preserve river continuity across chunk borders.
- [ ] GPU buffer allocation strategy.
- [ ] Chunk visibility statistics.

## dev.8C - Frustum Culling

- [x] Camera frustum extraction.
- [x] Bounding box visibility tests.
- [x] Skip invisible terrain chunks.
- [x] Skip invisible ocean regions.
- [x] Visible triangle statistics.
- [x] Culled triangle statistics.

## dev.8D - Geometry LOD

- [ ] Distance-dependent terrain detail.
- [ ] Screen-space error estimation.
- [ ] Seamless LOD transitions.
- [ ] Prevent terrain cracks.
- [ ] Preserve riverbanks.
- [ ] Preserve coastlines.
- [ ] Adaptive ocean geometry.
- [ ] Geometry memory budgets.

## dev.8E - Asynchronous World Generation

- [ ] Persistent worker thread pool.
- [ ] Background terrain generation.
- [ ] Background hydrology generation.
- [ ] Safe generation cancellation.
- [ ] Generation identifiers.
- [ ] Reject outdated generation results.
- [ ] Staged GPU uploads.
- [ ] Frame-time-aware upload budget.
- [ ] Safe world replacement.

## dev.9 - Environmental Rendering

- [ ] Eliminate visible grass texture grid.
- [ ] Improve distant ground materials.
- [ ] Climate-dependent material distribution.
- [ ] Natural material transitions.
- [ ] Continuous ocean horizon.
- [ ] Camera-relative ocean rendering.
- [ ] Atmospheric scattering improvements.
- [ ] Physically based material rendering.
- [ ] Normal maps.
- [ ] Roughness maps.
- [ ] Dynamic sunlight.
- [ ] Cascaded shadow maps.

## dev.10 - Procedural Vegetation

- [ ] GPU instanced vegetation.
- [ ] Three-dimensional grass.
- [ ] Wind simulation.
- [ ] Procedural rocks.
- [ ] Shrubs and flowers.
- [ ] Procedural tree species.
- [ ] Climate-dependent forests.
- [ ] Forest density simulation.
- [ ] Vegetation LOD.
- [ ] Tree growth and reproduction.
- [ ] Physical tree cutting.

## dev.11 - Player Foundation

- [ ] First-person player controller.
- [ ] Gravity.
- [ ] Terrain collision.
- [ ] Slope handling.
- [ ] Walking.
- [ ] Running.
- [ ] Jumping.
- [ ] Swimming.
- [ ] Diving.
- [ ] Oxygen system.
- [ ] Preserve free-flight developer camera.

## Development policy

- [x] Singleplayer-first development.
- [ ] Multiplayer implementation - deferred.


<!-- UPDATE-014-TERRAIN-CHUNKS -->

# ARCHIPELAGO v0.0.2-dev.8B

## Confirmed dev.8A diagnostics

- [x] Compile and launch performance monitor.
- [x] Verify F3 performance reports.
- [x] Verify GPU timestamp query collection.
- [x] Verify CPU submission timing.
- [x] Verify GPU stage breakdown.
- [x] Verify frame-time spike detection.
- [x] Reach generation number 30.
- [x] Record forced marine-channel regeneration results.
- [x] Identify terrain as largest measured GPU stage.
- [x] Identify synchronous world regeneration stalls.
- [ ] Measure focused, stationary baseline performance.
- [ ] Measure profiler overhead.

## Recorded reference performance

Hardware:
- NVIDIA GeForce GTX 970
- Intel Core i5-3470
- 24 GB DDR3

Observed GPU stage timings:
- Sky: 0.05 ms
- Terrain: 3.17 to 3.20 ms
- Ocean: 0.64 to 0.67 ms
- Total GPU: 3.86 to 3.91 ms

Observed generation:
- CPU generation: approximately 310 to 351 ms
- River generation and upload: approximately 35 to 42 ms
- Worst recorded frame: 382.01 ms

These are workload-specific observations, not guaranteed targets.

## dev.8B - Terrain Chunk System

### Implemented, pending runtime verification

- [x] TerrainChunk data structure.
- [x] TerrainChunkGrid manager.
- [x] Shared terrain vertex buffer.
- [x] Shared terrain index buffer.
- [x] Spatial index ordering.
- [x] Per-chunk axis-aligned bounding boxes.
- [x] Per-chunk bounding spheres.
- [x] Shared border vertices.
- [x] Geometry count validation.
- [x] Grid topology validation.
- [x] Terrain chunk metadata diagnostics.
- [x] Submerged chunk classification.
- [x] Sea-level crossing chunk classification.
- [x] Chunk preparation timing.
- [x] Compile dev.8B.
- [x] Verify 1024 terrain chunks.
- [x] Verify 1179648 terrain triangles.
- [ ] Verify unchanged island geometry.
- [ ] Verify unchanged river geometry.
- [ ] Verify correct chunk regeneration.
- [x] Measure chunk generation overhead.

## Navigation regression tests

- [x] Identify shallow ocean approach issue.
- [ ] Investigate seed 388696728.
- [ ] Investigate seed 2207008394.
- [ ] Investigate seed 944718126.
- [ ] Investigate seed 1175349878.
- [ ] Preserve deep channel seed 2884809002.
- [ ] Preserve major strait seed 1644597934.
- [ ] Implement deep-water approach pathfinding.
- [ ] Distinguish shallow natural channels from navigable routes.
- [ ] Validate sea approach continuity.
- [ ] Validate both marine entrances.
- [ ] Validate minimum sampled corridor clearance.

## World regeneration reliability

- [x] Verify repeated marine channel generation.
- [x] Verify current draw count reset logs.
- [ ] Verify freshwater-to-dry-island transitions.
- [ ] Verify memory stability across 100 regenerations.
- [ ] Verify GPU memory stability.
- [ ] Verify no obsolete geometry after regeneration.
- [ ] Implement background generation.
- [ ] Implement safe cancellation of obsolete world jobs.

## Additional climate review

- [ ] Review hot meadow classification above 30 C.
- [ ] Improve temperature and humidity biome boundaries.
- [ ] Separate climate classification from vegetation density.

## Development priority

- [x] Singleplayer development first.
- [ ] Multiplayer implementation deferred.


<!-- UPDATE-015-VISIBILITY -->

# ARCHIPELAGO v0.0.2-dev.8C

## Confirmed dev.8B

- [x] Compile and launch chunk-based terrain.
- [x] Verify 32 x 32 terrain chunk grid.
- [x] Verify 1024 terrain chunks.
- [x] Verify 591361 shared terrain vertices.
- [x] Verify 3538944 terrain indices.
- [x] Verify 1179648 terrain triangles.
- [x] Verify geometry count validation.
- [x] Verify terrain chunk classification.
- [x] Measure chunk preparation time.
- [x] Verify marine channel generation on seed 2884809002.

Reference seed: 2884809002

Observed terrain chunk statistics:
- Land chunks: 234
- Sea-level crossing chunks: 149
- Submerged chunks: 641
- Chunk metadata: 84 KiB
- Chunk preparation: 13.8448 ms

Observed performance after FPS limiter was disabled:
- Ten reports without frames above 33.33 ms.
- Average FPS varied between 164.32 and 474.30.
- GPU time varied between 1.92 and 4.75 ms.
- Results depend on camera orientation and workload.

## dev.8C - Visibility and Frustum Culling

### Implemented - pending runtime verification

- [x] Reusable camera frustum class.
- [x] Six-plane frustum extraction.
- [x] AABB visibility testing.
- [x] Sphere visibility testing.
- [x] Conservative visibility margin.
- [x] Invalid frustum fallback.
- [x] Terrain chunk visibility.
- [x] Ocean chunk grid.
- [x] Ocean chunk visibility.
- [x] Ocean wave displacement margin.
- [x] Shared index range rendering.
- [x] Adjacent index range merging.
- [x] OpenGL multi-draw elements.
- [x] F4 visibility toggle.
- [x] F3 visibility statistics.
- [x] Submitted triangle counters.
- [x] Skipped triangle counters.
- [x] Visibility CPU timing.
- [x] Compile dev.8C.
- [ ] Verify 1024 terrain chunks.
- [x] Verify 1024 ocean chunks.
- [x] Verify camera plane extraction.
- [x] Verify geometry reduction in-game.
- [ ] Verify no visible missing terrain.
- [ ] Verify no visible missing ocean.
- [ ] Verify no disappearing waves.
- [ ] Verify F4 rendering comparison.
- [ ] Compare GPU time with culling disabled.
- [ ] Compare GPU time with culling enabled.
- [ ] Verify regeneration after culling.
- [ ] Measure worst-case CPU overhead.

## Next - dev.8D Geometry LOD

- [ ] Multiple terrain index resolutions.
- [ ] Screen-space error calculation.
- [ ] Camera distance estimation.
- [ ] LOD hysteresis.
- [ ] Prevent visible LOD oscillation.
- [ ] Preserve terrain chunk borders.
- [ ] Prevent geometry cracks.
- [ ] Preserve riverbank geometry.
- [ ] Preserve coastal geometry.
- [ ] Preserve mountain silhouettes.
- [ ] Ocean geometry LOD.
- [ ] Per-LOD visibility diagnostics.
- [ ] Geometry memory analysis.

## Future renderer optimizations

- [ ] Hierarchical spatial visibility.
- [ ] GPU-driven indirect rendering evaluation.
- [ ] Occlusion culling.
- [ ] Underwater visibility optimization.
- [ ] Vegetation instance culling.
- [ ] Building visibility culling.
- [ ] Ship visibility culling.
- [ ] Distant island rendering.
- [ ] Material shader cost reduction.


<!-- UPDATE-016-ADAPTIVE-LOD -->

# ARCHIPELAGO v0.0.2-dev.8D

## Confirmed dev.8C

- [x] Successful compilation.
- [x] Successful runtime startup.
- [x] Terrain chunk culling.
- [x] Ocean chunk culling.
- [x] 1024 terrain chunks.
- [x] 1024 ocean chunks.
- [x] Valid camera frustum.
- [x] Frustum toggle F4.
- [x] Visibility diagnostics.
- [x] Index range merging.
- [x] Triangle submission reduction.
- [x] Visibility CPU timing.
- [ ] Confirm identical visual results ON/OFF.
- [ ] Controlled active-window GPU comparison.

Reference seed: 2884809002

Observed visibility results:
- Original surface triangles: 1703936
- Submitted surface triangles: 1083008
- Skipped surface triangles: 620928
- Terrain visibility CPU: 0.018 ms
- Ocean visibility CPU: 0.015 ms
- Terrain merged ranges: 8
- Ocean merged ranges: 9

## dev.8D - Adaptive Terrain LOD

### Standalone geometry tests

- [x] Compile standalone terrain LOD test.
- [x] Validate reduced triangle count.
- [x] Validate triangle winding.
- [x] Validate projected surface area.
- [x] Validate 96 external grid edges.
- [x] Validate near camera protection.
- [x] Validate distant geometry selection.
- [x] Validate shallow water protection.

### Implemented - pending in-game verification

- [x] Secondary terrain geometry index ranges.
- [x] Shared terrain vertex buffer.
- [x] Original geometry preservation.
- [x] Reduced deep seabed geometry.
- [x] Shared border resolution.
- [x] Conservative height variation estimation.
- [x] Distance-dependent detail selection.
- [x] Projection-scale-dependent selection.
- [x] LOD transition hysteresis.
- [x] Shallow water protection.
- [x] Per-generation LOD history reset.
- [x] F7 geometry LOD toggle.
- [x] LOD triangle savings diagnostics.
- [x] Combined triangle accounting.
- [x] Additional GPU index memory diagnostics.
- [x] Compile dev.8D.
- [x] Launch dev.8D.
- [x] Verify reduced seabed geometry.
- [x] Verify LOD0 and LOD1 counters.
- [x] Verify triangle accounting.
- [ ] Verify chunk border continuity in-game.
- [ ] Verify coastlines remain unchanged.
- [ ] Verify freshwater river geometry remains unchanged.
- [ ] Verify F7 performance comparison.
- [ ] Verify regeneration with active LOD.
- [ ] Replace per-frame viewport query with existing viewport height.
- [ ] Measure GPU performance improvement.

## Future terrain LOD development

- [ ] Exact geometric simplification error estimation.
- [ ] Conservative projected error bounds.
- [ ] LOD on terrestrial terrain.
- [ ] Protected freshwater river corridors.
- [ ] Protected banks and beaches.
- [ ] Mountain silhouette preservation.
- [ ] Multiple geometry detail levels.
- [ ] Geomorphing transitions.
- [ ] Adaptive ocean mesh.
- [ ] Wave displacement error estimation.
- [ ] Ocean horizon geometry.

## Future testing infrastructure

- [ ] Frustum unit tests.
- [ ] Terrain generation regression tests.
- [ ] Hydrology regression tests.
- [ ] World regeneration stress tests.
- [ ] Memory stability tests.
- [ ] Automated benchmark scenes.
- [ ] Focus-aware frame time diagnostics.
- [ ] Separate loading and gameplay timing.
- [ ] Automated screenshot comparison.
- [ ] CTest integration.


<!-- UPDATE-017-FIRST-STEPS -->

# ARCHIPELAGO v0.0.3-dev.1
# FIRST STEPS UPDATE

## Confirmed dev.8D

- [x] Successful compilation and launch.
- [x] Adaptive terrain LOD generation.
- [x] LOD0 and LOD1 visibility counters.
- [x] LOD triangle saving counters.
- [x] Combined triangle accounting.
- [x] F7 geometry toggle.
- [x] Verify 615 eligible chunks on reference seed.
- [x] Verify additional LOD index allocation.
- [ ] Verify visual continuity across LOD boundaries.
- [ ] Controlled GPU comparison with LOD ON/OFF.

Reference seed: 2884809002

Observed:
- Additional index memory: 1.52023 MiB
- LOD preparation: 7.1338 ms
- Eligible terrain chunks: 615
- Protected terrain chunks: 409
- Maximum observed LOD savings: 429624 triangles
- Maximum observed combined savings: 1593744 triangles

## First Steps - Terrain Physics

- [x] Persistent CPU terrain height surface.
- [x] Triangle-aware height interpolation.
- [x] Surface normal sampling.
- [x] Terrain bounds detection.
- [x] Terrain generation revision.
- [x] Full-resolution collision independent of rendering LOD.
- [x] Standalone terrain interpolation tests.
- [x] Standalone terrain regeneration tests.

## First Steps - Player Controller

### Implemented, pending runtime verification

- [x] First-person position controller.
- [x] Gravity.
- [x] Fixed 120 Hz simulation step.
- [x] Ground detection.
- [x] Walking.
- [x] Running.
- [x] Crouching.
- [x] Jumping.
- [x] Horizontal acceleration.
- [x] Ground braking.
- [x] Limited air control.
- [x] Basic steep slope restrictions.
- [x] Coyote time.
- [x] Jump buffer.
- [x] Subtle walking camera motion.
- [x] Landing camera response.
- [x] Automatic spawn search.
- [x] Preferred coastal spawn locations.
- [x] Player respawn.
- [x] World generation revision handling.
- [x] F8 developer camera switch.
- [x] F9 respawn.
- [x] Temporary marine movement boundary.
- [x] Compile v0.0.3-dev.1.
- [x] Verify first-person walking.
- [ ] Verify jumping and landing.
- [ ] Verify crouching.
- [ ] Verify slope restrictions.
- [ ] Verify player movement during regeneration.
- [ ] Verify terrain collision near rivers.
- [ ] Verify spawn across multiple climate profiles.

## Upcoming Player Physics

- [ ] Separate free-flight and player input pipelines.
- [ ] Physical capsule collision.
- [ ] Collision with static objects.
- [ ] Collision with buildings.
- [ ] Physical step climbing.
- [ ] Steep slope sliding.
- [ ] Reliable ledge detection.
- [ ] Moving ship deck support.
- [ ] Collision with moving objects.
- [ ] Fall damage.
- [ ] Adjustable camera motion.
- [ ] Player body rendering.
- [ ] First-person hands.

## Upcoming Water Gameplay

- [ ] Ocean water height queries.
- [ ] Freshwater surface height queries.
- [ ] Freshwater spawn exclusion.
- [ ] Shallow water walking.
- [ ] Swimming.
- [ ] Diving.
- [ ] Oxygen system.
- [ ] Underwater rendering.
- [ ] Underwater visibility.
- [ ] Water entry and exit effects.
- [ ] Shoreline movement transitions.
- [x] Remove temporary marine movement boundary.
- [ ] No water hypothermia mechanic.

## Upcoming Environment

- [ ] Ground material overhaul.
- [ ] Remove repeating grass patterns.
- [ ] Ground-level texture improvements.
- [ ] Near-field material normal maps.
- [ ] Procedural grass blades.
- [ ] Vegetation instancing.
- [ ] Wind response.
- [ ] Rocks and pebbles.
- [ ] Shrubs.
- [ ] Procedural tree species.
- [ ] Dynamic forests.
- [ ] Improved ocean horizon.
- [ ] Dynamic lighting and shadows.

## Pending Engine Work

- [ ] Land geometry LOD.
- [ ] Ocean geometry LOD.
- [ ] Background world generation.
- [ ] Safe world replacement.
- [ ] RAM and VRAM stress testing.
- [ ] Improved marine approaches.
- [ ] Focus-aware diagnostics.

## First Playable Alpha

- [ ] Character health.
- [ ] Inventory.
- [ ] Item interaction.
- [ ] Gathering branches and stones.
- [ ] Basic tools.
- [ ] Physical tree cutting.
- [ ] Resource collection.
- [ ] Shelter construction.
- [ ] Campfire.
- [ ] Food and drinking water.
- [ ] First raft.
- [ ] Island navigation.
- [ ] Multiple islands.
- [ ] Persistent world saving.
- [ ] Persistent character saving.
- [ ] Explore another island.

## Development policy

- [x] Singleplayer first.
- [ ] Multiplayer deferred.


<!-- UPDATE-018-MOVEMENT-V2 -->

# ARCHIPELAGO v0.0.3-dev.2
# MOVEMENT V2 - LAND AND WATER

## Confirmed First Steps

- [x] Compile and launch first-person controller.
- [x] Verify basic player walking.
- [x] Identify slow default walking speed.
- [x] Identify temporary invisible marine boundary.

## Movement V2 - Implemented, pending gameplay verification

- [x] Increase normal movement speed to 3.4 m/s.
- [x] Increase sprint speed to 7.2 m/s.
- [x] Increase crouch movement speed.
- [x] Add ALT slow walking.
- [x] Improve horizontal acceleration.
- [x] Improve braking.
- [x] Improve direction changes.
- [x] Improve airborne movement.
- [x] Improve ground snapping.
- [x] Improve slope movement.
- [x] Adjustable movement settings.
- [x] Interpolate fixed-step player positions.
- [x] Smooth crouching transitions.
- [x] Reduce excessive walking camera motion.
- [x] Improve landing response.
- [x] Preserve 120 Hz player simulation.
- [x] Remove temporary invisible marine wall.

## Water physics - Implemented

- [x] CPU ocean connectivity lookup.
- [x] Freshwater triangle interpolation.
- [x] Sparse freshwater spatial lookup.
- [x] Water depth sampling.
- [x] Water collision regeneration.
- [x] Water-aware spawn protection.
- [x] Shallow water movement resistance.
- [x] Walking to swimming transition.
- [x] Swimming to walking transition.
- [x] Basic automatic buoyancy.
- [x] Swimming.
- [x] Fast swimming.
- [x] Diving.
- [x] Ascending.
- [x] Automatic return toward surface.
- [x] Swimming camera motion.
- [x] Water entry diagnostics.
- [x] Preserve no-hypothermia design.

## Automated water tests

- [x] Ocean detection.
- [x] Dry land detection.
- [x] Freshwater detection.
- [x] Water depth calculation.
- [x] Isolated depression detection.
- [x] Old freshwater geometry cleanup.

## Runtime verification

- [x] Compile Movement V2.
- [ ] Verify normal movement speed.
- [ ] Verify sprint movement.
- [ ] Verify crouching.
- [ ] Verify jumping.
- [ ] Verify movement responsiveness.
- [ ] Verify ocean entry.
- [ ] Verify ocean swimming.
- [ ] Verify ocean exit.
- [ ] Verify freshwater swimming.
- [ ] Verify diving.
- [ ] Verify swimming after F5 regeneration.
- [ ] Verify steep coastline behavior.
- [ ] Verify water physics memory cost.

## Upcoming water improvements

- [ ] Underwater rendering.
- [ ] Waterline visual transition.
- [ ] Underwater fog.
- [ ] Depth-dependent light absorption.
- [ ] Underwater caustics.
- [ ] Water surface viewed from below.
- [ ] Wave-aware buoyancy.
- [ ] Swimming oxygen.
- [ ] Oxygen HUD.
- [ ] Swimming sounds.
- [ ] Water entry sounds.
- [ ] Water splashes.
- [ ] Swimming ripples.
- [ ] Ocean currents.
- [ ] Freshwater currents.
- [ ] Dynamic water levels.
- [ ] Tides.
- [ ] Marine ecosystem.

## Future movement improvements

- [ ] Separate free-flight input pipeline.
- [ ] Physical capsule collisions.
- [ ] Step climbing.
- [ ] Steep slope sliding.
- [ ] Vaulting.
- [ ] Climbing.
- [ ] Fall damage.
- [ ] Stamina.
- [ ] Carrying weight effects.
- [ ] Footstep sounds by surface material.
- [ ] Player body.
- [ ] First-person arms.
- [ ] Dynamic interaction animations.
- [ ] Moving ship deck support.

## Environmental priorities

- [ ] Remove grass texture repetition.
- [ ] Ground-level material realism.
- [ ] Grass geometry.
- [ ] Natural coastlines.
- [ ] Ground material normal maps.
- [ ] Trees and forests.
- [ ] Continuous ocean horizon.
- [ ] Dynamic lighting.


---

## MOVEMENT-V2-ACCEPTED

### v0.0.3-dev.2 - Movement V2

- [x] Movement V2 implementation.
- [x] Movement V2 compilation.
- [x] General runtime accepted by player.
- [x] Improved walking speed.
- [x] Improved sprint speed.
- [x] Improved movement acceleration.
- [x] Improved movement braking.
- [x] Camera movement interpolation.
- [x] Remove old underwater movement barrier.
- [x] Swimming implementation.
- [x] Diving implementation.
- [x] Water surface collision queries.
- [x] Water-aware player spawning.
- [ ] Dedicated freshwater swimming regression test.
- [ ] Validate steep shoreline exits.
- [ ] Physical interaction with animated waves.
- [ ] Underwater rendering.
- [ ] Oxygen system.
- [ ] Separate free-flight and player input pipelines.

Status: GENERAL RUNTIME ACCEPTED


---

## UPDATE-019-LIVING-WORLD

### v0.0.3-dev.3 - Living World / Vegetation V1

### Previous milestone: Movement V2

- [x] Movement V2 implementation.
- [x] Movement V2 compilation.
- [x] General runtime accepted by player.
- [x] Improved walking speed.
- [x] Improved sprint speed.
- [x] Improved acceleration and braking.
- [x] Camera movement interpolation.
- [x] Remove old underwater movement barrier.
- [x] Swimming implementation.
- [x] Diving implementation.
- [x] Water surface collision queries.
- [x] Water-aware player spawning.
- [ ] Dedicated freshwater swimming regression test.
- [ ] Validate steep shoreline exits.
- [ ] Physical interaction with animated waves.
- [ ] Separate free-flight and player input pipelines.

### Vegetation V1 - Implementation

- [x] Procedural grass generator.
- [x] Deterministic vegetation placement.
- [x] Explicit pseudorandom evaluation order.
- [x] Climate-dependent vegetation density.
- [x] Temperature-dependent vegetation growth.
- [x] Grass height variation.
- [x] Dry and moist grass colors.
- [x] Slope restrictions.
- [x] Water exclusion implementation.
- [x] Coastal grass transition.
- [x] Procedural vegetation patches.
- [x] GPU instancing.
- [x] Procedural blade geometry.
- [x] Wind animation implementation.
- [x] Vegetation distance fading.
- [x] Local vegetation chunk caching.
- [x] Vegetation regeneration on world changes.
- [x] Conservative vegetation chunk distance filtering.
- [x] Early vertex shader distance rejection.
- [x] F10 grass visibility toggle.
- [x] Integrate grass rendering into main render loop.
- [x] Standalone vegetation header test.
- [x] Standalone procedural distribution test.
- [x] Main.cpp syntax verification.

### Vegetation V1 - Verification

- [x] Compile Living World V1.
- [x] Confirm grass shader compilation at runtime.
- [x] Confirm visible 3D vegetation.
- [ ] Verify grass alignment with terrain.
- [ ] Verify wind animation.
- [ ] Verify vegetation reset after F5.
- [ ] Verify vegetation exclusion from freshwater.
- [ ] Verify vegetation placement on steep terrain.
- [ ] Verify F10 visibility toggle.
- [ ] Compare tropical and arid vegetation.

### Performance

- [ ] Benchmark GPU vegetation cost.
- [ ] Benchmark CPU vegetation streaming.
- [ ] Profile instance buffer upload stalls.
- [ ] Add separate vegetation GPU profiler.
- [ ] Implement asynchronous vegetation streaming.
- [ ] Implement vegetation quality presets.
- [ ] Implement vegetation frustum culling.
- [ ] Implement multi-distance vegetation LOD.

### Environment roadmap

- [ ] Ground material overhaul.
- [ ] Eliminate noticeable repeating terrain textures.
- [ ] Ground material normal maps.
- [ ] Ground material roughness maps.
- [ ] Small procedural stones.
- [ ] Ground debris and fallen branches.
- [ ] Procedural wildflowers.
- [ ] Procedural shrubs.
- [ ] Procedural trees.
- [ ] Tree species based on climate.
- [ ] Forest generation and density maps.
- [ ] Forest growth and competition.
- [ ] Vegetation LOD and distant impostors.
- [ ] Dynamic vegetation shadows.
- [ ] Grass interaction with player movement.
- [ ] Grass interaction with construction.
- [ ] Physical wind field shared by ocean and vegetation.

### Water and world generation backlog

- [ ] True submerged camera rendering.
- [ ] Underwater light absorption.
- [ ] Underwater fog.
- [ ] Underwater caustics.
- [ ] Oxygen HUD.
- [ ] Water entry and exit sounds.
- [ ] Water splashes.
- [ ] Marine entrance depth validation.
- [ ] Mixed freshwater regeneration stress test.
- [ ] Asynchronous island regeneration.
- [ ] Adaptive geometry LOD for land and ocean.


---

## UPDATE-020-GRASS-OVERHAUL

### v0.0.3-dev.4 - Realistic Grass Overhaul V2

### Vegetation V1 - Confirmed results

- [x] Grass V1 compilation confirmed.
- [x] Grass shaders working in game.
- [x] Visible geometric grass confirmed.
- [x] Vegetation streaming operational.
- [x] Tropical climate vegetation confirmed.
- [x] First runtime diagnostics received.

Reference hardware:
- NVIDIA GeForce GTX 970
- Intel Core i5-3470
- 24 GB DDR3

Reference seed: 84729521
Grass V1 initial streaming:
- 109 chunks
- 35775 instances
- 178875 blades submitted
- 1.63765 MiB instance buffer
- 10.5434 ms initial streaming CPU cost

### Grass Overhaul V2 - Implementation

- [x] Micro grass geometry.
- [x] Medium grass geometry.
- [x] Wild grass geometry.
- [x] Increase near grass blade count to 125 per instance.
- [x] Reduce individual blade width.
- [x] Improve irregular grass placement.
- [x] Increase wet climate coverage.
- [x] Independent grass layer heights.
- [x] Independent wind responses.
- [x] Updated grass colors.
- [x] Updated grass lighting.
- [x] GPU vegetation LOD selection by CPU chunk distance.
- [x] Three vegetation geometry levels.
- [x] Extend maximum geometry distance to 70 m.
- [x] Smooth geometry layer transitions.
- [x] Vegetation frustum culling.
- [x] Separate GPU buffers for vegetation chunks.
- [x] Recycle unused vegetation buffers.
- [x] Incremental vegetation streaming.
- [x] Prioritize nearby vegetation chunks.
- [x] Add streaming CPU budget.
- [x] Procedural ground grass material.
- [x] Distance-dependent grass ground compensation.
- [x] Fine ground detail filtering.
- [x] F10 geometry and material toggle.
- [x] Detailed Grass V2 diagnostics.
- [x] Standalone C++ generator tests.
- [x] Main.cpp syntax verification.

### Grass V2 - Runtime verification

- [x] Compile Grass Overhaul V2.
- [x] Confirm Grass V2 shader compilation.
- [ ] Confirm micro grass visibility.
- [ ] Confirm realistic near grass density.
- [ ] Confirm middle distance grass coverage.
- [ ] Verify distant vegetation transition.
- [ ] Verify grass colors match terrain.
- [ ] Verify no obvious grass rendering boundary.
- [ ] Check grass placement on slopes.
- [ ] Check grass placement near freshwater.
- [ ] Check grass placement near beaches.
- [ ] Check F5 regeneration.
- [ ] Check F10 visibility toggle.
- [ ] Benchmark Grass V2 enabled versus disabled.
- [ ] Benchmark vegetation CPU draw submission.
- [ ] Benchmark grass streaming frame-time spikes.

### Further improvements

- [ ] Individual grass blade curvature.
- [ ] Advanced grass self-shadowing.
- [ ] Grass bending under player movement.
- [ ] Grass flattening and persistent tracks.
- [ ] Detailed soil material replacement.
- [ ] Terrain normal maps.
- [ ] Terrain roughness maps.
- [ ] Rock and stone distribution.
- [ ] Procedural small flowers.
- [ ] Procedural bushes.
- [ ] Procedural forests.
- [ ] Distant forest impostors.
- [ ] Dynamic vegetation shadows.
- [ ] Separate GPU grass profiler.
- [ ] Vegetation quality presets.
- [ ] Asynchronous vegetation generation.
- [ ] GPU-driven vegetation multi-draw.


---

## UPDATE-021-NATURAL-ENVIRONMENT

### Previous milestone - Grass V2

- [x] Grass V2 compilation.
- [x] Grass V2 runtime accepted by player.
- [x] General vegetation appearance accepted.
- [x] Multilayer grass implementation.
- [x] Grass geometry LOD implementation.
- [x] Incremental vegetation streaming implementation.
- [ ] Controlled vegetation GPU benchmark.
- [ ] Detailed distant grass transition verification.
- [ ] Vegetation streaming stress test.

### Update 021A - Geological Environment

- [x] Environment object framework.
- [x] Deterministic environment object identifiers.
- [x] Procedural stone generation.
- [x] Procedural boulder generation.
- [x] Geological object variation.
- [x] Surface-dependent object placement.
- [x] Water-aware object placement.
- [x] Natural stone clustering.
- [x] Stone GPU instancing.
- [x] Stone distance culling.
- [x] Stone geometry LOD.
- [x] Environment object regeneration.
- [x] Geological object diagnostics.
- [x] Compile Natural Environment V1.
- [ ] Confirm geological objects at runtime.

### Update 021B - Ground Materials

- [ ] Improve ground texture repetition.
- [ ] Improve soil and grass blending.
- [ ] Improve beach material transitions.
- [ ] Add terrain normal maps.
- [ ] Add terrain roughness maps.
- [ ] Improve distant terrain appearance.
- [ ] Add geological ground variation.

### Update 021C - Small Vegetation

- [ ] Procedural flowers.
- [ ] Small leafy plants.
- [ ] Wild vegetation.
- [ ] Ferns.
- [ ] Shrubs.
- [ ] Coastal vegetation.
- [ ] Climate-dependent plant species.

### Update 022 - Forest System

- [ ] Procedural tree geometry.
- [ ] Tree trunk generation.
- [ ] Branch generation.
- [ ] Tree canopy generation.
- [ ] Climate-dependent tree species.
- [ ] Forest distribution.
- [ ] Natural clearings.
- [ ] Tree geometry LOD.
- [ ] Distant forest impostors.
- [ ] Tree collision.
- [ ] Tree growth.
- [ ] Physical tree cutting.


---

## UPDATE-021A-HOTFIX-2

### Grass V2 Recovery

- [x] Verify or recover GrassRenderer source.
- [x] Preserve original source before recovery.
- [x] Validate Grass V2 implementation markers.
- [x] Verify micro grass implementation.
- [x] Verify GrassRenderer and StoneRenderer compatibility.
- [x] Resolve SpawnFinder indentation warning.
- [x] Validate generated Main.cpp syntax.

### Geological Environment

- [x] Environment object identity framework.
- [x] Procedural stone clusters.
- [x] Procedural boulders.
- [x] Water-aware placement implementation.
- [x] Stone mesh generator.
- [x] Three stone geometry LOD levels.
- [x] Stone GPU instancing implementation.
- [x] Stone frustum culling implementation.
- [x] Geological environment cache.
- [x] Geological environment diagnostics.
- [x] Integrate stone rendering with Grass V2.
- [x] Geometry tests passed.
- [x] 1571 unique test object identifiers.
- [x] Compile Natural Environment V1.
- [x] Confirm stone shader compilation.
- [x] Confirm visible stones.
- [x] Confirm visible boulders.
- [x] Verify grass and stone coexistence.
- [ ] Verify stone placement on beaches.
- [ ] Verify geological regeneration after F5.
- [ ] Verify F12 stone toggle.
- [ ] Benchmark geological rendering.

### Engine maintenance

- [ ] Investigate Grass V2 maximum streaming cost of 15.6569 ms.
- [ ] Separate vegetation GPU profiling.
- [ ] Separate geology GPU profiling.
- [ ] Optimize vegetation draw submissions.
- [ ] Asynchronous environment streaming.
- [ ] Add source integrity checks to future updates.


---

## UPDATE-021B-GRASS-REALISM

### Previous milestone - Geological Environment

- [x] Geological Environment compilation.
- [x] Stone shaders working at runtime.
- [x] Visible stones confirmed by screenshot.
- [x] Visible boulders confirmed by screenshot.
- [x] Grass and stone rendering coexistence.

### 021B.1 - Grass Realism V3

- [x] Reduce micro grass height.
- [x] Reduce medium grass height.
- [x] Adjust individual blade proportions.
- [x] Improve distance-dependent blade width.
- [x] Reduce excessive wind bending.
- [x] Spatially correlated grass color variation.
- [x] Reduce grass lighting contrast.
- [x] Improve grass root lighting.
- [x] Reduce distant blade contrast.
- [x] Configurable MSAA implementation.
- [x] MSAA runtime diagnostics.
- [x] Compile Grass Realism V3.
- [x] Confirm updated shaders at runtime.
- [ ] Verify actual MSAA sample count.
- [ ] Evaluate grass aliasing.
- [ ] Evaluate grass appearance during movement.
- [ ] Benchmark MSAA OFF versus 2x versus 4x.

### 021B.2 - Boulder Collision System

- [ ] Implement independent geological collision queries.
- [ ] Implement large stone collision.
- [ ] Implement boulder collision.
- [ ] Match collision bounds to stone proportions.
- [ ] Match collision orientation to stone rotation.
- [ ] Player sliding along obstacles.
- [ ] Prevent sprint penetration.
- [ ] Support landing on low boulders.
- [ ] Keep free-flight mode collision-free.
- [ ] Reset geological collisions after F5.
- [ ] Keep collision independent of render LOD.
- [ ] Avoid spawning inside boulders.
- [ ] Collision regression tests.

### Further realism

- [ ] Curved grass blade geometry.
- [ ] Temporal anti-aliasing.
- [ ] Grass bending under player movement.
- [ ] Grass exclusion underneath large rocks.
- [ ] Rock contact shadows.
- [ ] Dynamic vegetation shadows.
- [ ] More realistic ground materials.
- [ ] Small plants and shrubs.
- [ ] Procedural forests.


---

## UPDATE-021B2-ROCK-REALISM-COLLISION

### Previous milestone - Grass Realism V3 (v0.0.3-dev.5B.1)

- [x] Grass Realism V3 visual improvement confirmed by screenshot.
- [ ] Confirm MSAA actual sample count from console log.
- [ ] Uncapped benchmark MSAA OFF vs 2x vs 4x (screenshot had VSync ON).

### 021B.2 - Rock Realism, Shadows & Collision Core (v0.0.3-dev.5B.2)

- [x] Replace boxy superellipsoid rock deformation with cleavage planes.
- [x] Lift stone albedo and add base moss/dirt weathering.
- [x] Add aerial perspective distance haze to stones.
- [x] Implement instanced contact and directional sun shadow quads.
- [x] Implement standalone StoneCollision oriented-ellipsoid solver.
- [x] Unit test side blocking, tangent sliding, landing on top, and reset.
- [ ] Confirm rock geometry and contact shadows visually at runtime.
- [ ] Integrate StoneCollision into PlayerController 120 Hz loop.
- [ ] Exclude boulder positions in SpawnFinder.
- [ ] Exclude grass blades directly inside boulders.


<!-- UPDATE-021B1-RUNTIME-CONFIRMED -->

## Update 021B.1 — Grass Realism V3 — Runtime verification

- [x] Compile Grass Realism V3.
- [x] Launch v0.0.3-dev.5B.1 successfully.
- [x] Verify grass shader rendering.
- [x] Verify coexistence of grass and geological objects.
- [x] Improve grass visual appearance.
- [x] Reduce excessive blade contrast.
- [x] User visual acceptance.
- [ ] Verify actual OpenGL MSAA sample count.
- [ ] Compare MSAA OFF / 2x / 4x performance.
- [ ] Verify grass appearance across different climates.

## Update 021B.2 — Boulder Collision System

- [x] Implement local obstacle collision queries.
- [x] Implement oriented boulder collision shapes.
- [x] Account for individual rock proportions.
- [x] Integrate collision into fixed physics timestep.
- [x] Implement obstacle sliding.
- [ ] Prevent sprint penetration.
- [ ] Support landing on sufficiently low boulders.
- [x] Ignore small decorative stones.
- [x] Prevent spawning inside boulders.
- [x] Keep collision independent of render visibility.
- [x] Keep collision independent of rendering LOD.
- [ ] Preserve developer free-flight mode.
- [x] Reset collision cache on world regeneration.
- [ ] Test chunk boundary collisions.
- [ ] Test Movement V2 regression.
- [ ] Test collision performance.


<!-- UPDATE-021B3-BOULDER-PHYSICS -->

## Update 021B.3 — Boulder Physics V1

### Implementation

- [x] Add BoulderShape.hpp.
- [x] Add BoulderCollision.hpp.
- [x] Implement oriented elliptical collision approximations.
- [x] Account for individual rock rotation and scale.
- [x] Integrate collision into Movement V2.
- [x] Implement 120 Hz collision resolution.
- [x] Implement horizontal obstacle sliding.
- [x] Implement boulder landing surfaces.
- [x] Implement shoreline collision queries.
- [x] Implement local 3x3 collision chunk cache.
- [x] Exclude decorative stones from physical collision.
- [x] Make physical collision independent of StoneRenderer.
- [x] Add spawn candidate collision checks.
- [x] Add cache invalidation for seed and terrain revision.

### Automated tests

- [x] Elliptical shape test.
- [x] Direct impact test.
- [x] Sliding velocity test.
- [x] Center recovery test.
- [x] Rotation test.
- [x] Straight sprint collision test.
- [x] Negative chunk coordinates test.
- [x] Compare cached boulders with generator.
- [x] Spawn rejection test.
- [x] Landing support query test.
- [x] Terrain regeneration cleanup test.
- [x] Full Main.cpp syntax validation.

### Runtime verification

- [x] Compile Boulder Physics V1 game build.
- [ ] Launch v0.0.3-dev.5B.3.
- [ ] Verify walking into boulders.
- [ ] Verify sprint collision in game.
- [ ] Verify diagonal sliding.
- [ ] Verify jumping onto low boulders.
- [ ] Verify walking off boulders.
- [ ] Verify decorative stones remain passable.
- [ ] Verify F8 developer free-flight behavior.
- [ ] Verify F9 safe respawn.
- [ ] Verify F5 world regeneration.
- [ ] Verify F12 collision independence.
- [ ] Verify shoreline swimming collision.
- [ ] Verify Movement V2 regression.
- [ ] Measure collision streaming performance.

### Future physics improvements

- [ ] Rounded boulder top collision surfaces.
- [ ] Better matching of deformed boulder silhouettes.
- [ ] Automatic stepping over medium stones.
- [ ] Continuous collision detection for high velocities.
- [ ] General environment collider registry.
- [ ] Tree trunk collisions.
- [ ] Fallen tree collisions.
- [ ] Movable and destructible environment objects.


<!-- UPDATE-021C-LIVING-MEADOWS -->

## Update 021B.3 — Boulder Physics acceptance

- [x] Basic gameplay acceptance by player.
- [x] Boulder collision implementation accepted.
- [ ] Complete detailed movement regression testing.
- [ ] Verify collision performance during extended exploration.

## Update 021C — Living Meadows V1

### Procedural generation

- [x] Implement MeadowGenerator.
- [x] Implement deterministic plant generation.
- [x] Implement clustered vegetation distribution.
- [x] Implement white wildflowers.
- [x] Implement yellow wildflowers.
- [x] Implement purple wildflowers.
- [x] Implement broadleaf meadow plants.
- [x] Implement individual plant height variation.
- [x] Implement plant orientation variation.
- [x] Implement climate-dependent distribution.
- [x] Exclude steep terrain.
- [x] Exclude submerged terrain.
- [x] Exclude boulder footprints.

### Rendering

- [x] Implement MeadowRenderer.
- [x] Implement GPU-generated plant geometry.
- [x] Implement procedural stems.
- [x] Implement procedural leaves.
- [x] Implement procedural flower petals.
- [x] Implement procedural flower centers.
- [x] Implement individual wind animation.
- [x] Implement distance-based visibility fading.
- [x] Implement frustum culling.
- [x] Implement GPU instancing.
- [x] Implement per-chunk static buffers.
- [x] Implement local vegetation streaming.
- [x] Implement world revision cache invalidation.
- [x] Implement M debug toggle.
- [x] Implement meadow diagnostics.

### Automated tests

- [x] Verify deterministic generation.
- [x] Verify climate distribution.
- [x] Verify four plant variants.
- [x] Verify boulder footprint exclusion.
- [x] Verify submerged terrain exclusion.
- [x] Verify Main.cpp C++ syntax.

### Runtime tests

- [x] Compile Living Meadows V1.
- [ ] Verify shader compilation.
- [ ] Verify wildflower appearance.
- [ ] Verify plant density.
- [x] Verify flowers coexist with Grass V3.
- [ ] Verify flower height relative to grass.
- [ ] Verify meadow wind animation.
- [x] Verify M debug toggle.
- [ ] Verify F5 cleanup.
- [ ] Compare M ON and OFF frame times.
- [ ] Verify visual result across different climates.
- [ ] Obtain player visual acceptance.

### Future vegetation

- [x] Add clover.
- [x] Add wild herbs.
- [x] Add meadow weeds.
- [x] Add ferns.
- [x] Add low shrubs.
- [ ] Add coastal plants.
- [ ] Add riverbank plants.
- [ ] Add reeds.
- [ ] Add procedural bushes.
- [ ] Add biome-specific flower species.
- [ ] Add vegetation contact shadows.
- [ ] Add player vegetation interaction.
- [ ] Add plant growth and reproduction.
- [ ] Add harvestable plants.
- [ ] Add procedural trees.
- [ ] Add forest ecosystems.


<!-- UPDATE-021D-VEGETATION-STREAMING -->

## Update 021C — Runtime verification

- [x] Launch Living Meadows V1.
- [x] Confirm meadow shader compilation.
- [x] Confirm rendering alongside grass and geology.
- [x] Confirm 49-chunk streaming.
- [x] Confirm meadow toggle M.
- [x] Collect preliminary meadow performance diagnostics.
- [x] Identify repeated streaming stalls around 14-15 ms.
- [ ] Verify flower appearance across different climates.
- [ ] Complete detailed visual acceptance.

## Update 021D — Vegetation Streaming V2

### Implementation

- [x] Separate meadow generation from OpenGL uploads.
- [x] Store generated chunk instances on CPU.
- [x] Replace per-chunk meadow GPU buffers.
- [x] Implement shared streaming instance buffer.
- [x] Implement single draw call for visible meadow plants.
- [x] Implement individual plant distance rejection.
- [x] Implement individual plant frustum rejection.
- [x] Implement geology lookup timing.
- [x] Implement plant generation timing.
- [x] Implement queue refresh timing.
- [x] Implement GPU upload CPU timing.
- [x] Implement render submission timing.
- [x] Implement procedural clover.
- [x] Implement clover climate distribution.
- [x] Prepare five-variant vegetation regression tests.
- [x] Run CPU-only synthetic generation benchmark.
- [x] Validate full Main.cpp C++ syntax.

### Runtime verification

- [x] Compile Vegetation Streaming V2.
- [x] Launch v0.0.3-dev.6B.
- [ ] Verify updated vertex shader compilation.
- [ ] Verify clover appearance.
- [x] Verify single meadow draw call.
- [ ] Compare meadow streaming V1 and V2.
- [ ] Identify remaining streaming stalls.
- [ ] Compare VSync ON and OFF behavior.
- [ ] Compare F3 frame time and 1 percent lows.
- [ ] Verify F5 cache regeneration.
- [ ] Confirm no visible vegetation regression.

### Next environment work

- [ ] Investigate grass streaming stalls.
- [ ] Optimize grass draw call count.
- [ ] Add shared environmental spatial data.
- [ ] Add background CPU generation jobs.
- [ ] Add separate GPU vegetation timings.
- [ ] Add persistent mapped streaming buffers if justified.
- [x] Add procedural weeds.
- [x] Add ferns.
- [x] Add low shrubs.
- [ ] Add riverbank vegetation.
- [ ] Add coastal vegetation.
- [ ] Add forest ecosystem generation.


<!-- UPDATE-021E-WILD-VEGETATION -->

## Update 021D — Runtime results

- [x] Confirm Vegetation Streaming V2 launch.
- [x] Confirm 49 cached meadow chunks.
- [x] Confirm single meadow draw call.
- [x] Confirm CPU-only chunk generation path.
- [x] Observe peak complete chunk CPU cost of 0.2022 ms.
- [x] Observe peak geology lookup of 0.1665 ms.
- [x] Observe peak plant generation of 0.0988 ms.
- [x] Confirm coexistence with grass and geological objects.
- [ ] Investigate occasional CPU submission stalls.
- [ ] Investigate grass streaming peak of 15.4275 ms.
- [ ] Complete controlled FPS and frame-time comparison.

## Update 021E — Wild Vegetation V1

### Generation

- [x] Implement wild vegetation generator.
- [x] Implement independent random stream.
- [x] Implement regional vegetation variation.
- [x] Implement local vegetation patches.
- [x] Implement procedural ferns.
- [x] Implement tall wild herbs.
- [x] Implement seed-bearing wild grasses.
- [x] Implement low procedural shrubs.
- [x] Implement moisture-dependent distribution.
- [x] Implement temperature-dependent distribution.
- [x] Implement local shrub spacing.
- [x] Implement boulder exclusion.
- [x] Implement underwater exclusion.

### Rendering

- [x] Add fern geometry.
- [x] Add herb stems and leaves.
- [x] Add wild grass seed heads.
- [x] Add shrub branches.
- [x] Add shrub leaf clusters.
- [x] Integrate wind animation.
- [x] Extend instance visibility bounds.
- [x] Preserve shared meadow streaming buffer.
- [x] Preserve single instanced draw command.
- [x] Preserve existing 108-vertex instance format.

### Automated verification

- [x] Verify generation of nine plant variants.
- [x] Verify deterministic generation.
- [x] Verify climate distribution.
- [x] Verify rock footprint exclusion.
- [x] Verify submerged terrain exclusion.
- [x] Run CPU-only vegetation benchmark.
- [x] Verify Main.cpp C++ integration.

### Runtime verification

- [x] Compile Wild Vegetation V1.
- [x] Launch v0.0.3-dev.6C.
- [x] Verify GLSL compilation.
- [ ] Verify fern appearance.
- [ ] Verify herb appearance.
- [ ] Verify seed grass appearance.
- [ ] Verify shrub appearance.
- [ ] Verify vegetation density.
- [ ] Verify vegetation scale relative to player.
- [ ] Verify wind behavior.
- [ ] Verify visibility transitions.
- [x] Verify one meadow draw call.
- [ ] Verify F5 regeneration.
- [ ] Measure streaming and rendering performance.
- [ ] Obtain player visual acceptance.

### Upcoming environment improvements

- [ ] Higher-detail near-field shrubs.
- [ ] Improved fern frond curvature.
- [ ] Vegetation contact shadows.
- [ ] Vegetation bending around player.
- [ ] Cross-chunk shrub spacing.
- [ ] Grass suppression under shrubs.
- [ ] Grass suppression under boulders.
- [ ] Coastal plants.
- [ ] Riverbank vegetation.
- [ ] Reeds and wetland vegetation.
- [ ] Shared environmental chunk data.
- [ ] Grass streaming optimization.
- [ ] Procedural 3D forest ecosystem.


<!-- UPDATE-021E1-SHRUB-REALISM -->

## Update 021E — Runtime results

- [x] Launch Wild Vegetation V1.
- [x] Confirm all nine generator variants.
- [x] Confirm meadow rendering.
- [x] Confirm single draw call in V1.
- [x] Confirm 6314 cached plants in reference scene.
- [x] Complete 4500-chunk synthetic CPU benchmark.
- [x] Record average CPU generation of 0.0260339 ms.
- [x] Identify unacceptable triangular shrub appearance.
- [ ] Obtain acceptance of improved shrub appearance.

## Update 021E.1 — Shrub Realism Overhaul

### Geometry implementation

- [x] Remove original single-triangle shrub leaves.
- [x] Implement eight primary branches.
- [x] Implement 32 secondary twigs.
- [x] Implement 224 individual leaves.
- [x] Implement eight-triangle leaf surfaces.
- [x] Implement curved leaf surfaces.
- [x] Implement individual leaf orientation.
- [x] Implement leaf size variation.
- [x] Implement leaf flutter.
- [x] Improve branch thickness.
- [x] Attach leaves directly to secondary twigs.

### Materials

- [x] Implement procedural primary leaf veins.
- [x] Implement procedural secondary leaf veins.
- [x] Implement leaf pigmentation variation.
- [x] Implement approximate leaf transmission.
- [x] Implement inner canopy darkening.
- [x] Implement distance-based leaf detail fading.

### Renderer

- [x] Separate shrub geometry from smaller vegetation.
- [x] Preserve existing instance data layout.
- [x] Preserve shared instance streaming buffer.
- [x] Implement base-instance drawing.
- [x] Limit meadow and shrub groups to two draw calls.
- [x] Update triangle diagnostics.
- [x] Implement visible shrub counters.

### Automated testing

- [x] Verify branch index calculations.
- [x] Verify twig index calculations.
- [x] Verify leaf index calculations.
- [x] Verify 5664 vertices per shrub.
- [x] Verify 1888 triangles per shrub.
- [x] Verify regular and shrub instance partition.
- [x] Verify C++ integration.

### Runtime verification

- [x] Compile Shrub Realism V2.
- [ ] Launch v0.0.3-dev.6C.1.
- [ ] Verify new GLSL shader compilation.
- [ ] Verify shrub geometry in game.
- [ ] Verify leaf appearance.
- [ ] Verify branch attachment.
- [ ] Verify wind animation.
- [ ] Verify two draw calls when shrubs are visible.
- [ ] Verify flowers and clover remain unchanged.
- [ ] Measure shrub GPU cost.
- [ ] Obtain visual acceptance.

### Future realism

- [ ] Implement distance-based shrub geometry LOD.
- [ ] Implement curved woody branches.
- [ ] Implement detailed leaf materials.
- [ ] Improve fern geometry.
- [ ] Improve wild herb geometry.
- [ ] Improve seed grass silhouettes.
- [ ] Implement shrub contact shadows.
- [ ] Implement dynamic vegetation shadows.
- [ ] Implement vegetation interaction.


<!-- UPDATE-021E1-RUNTIME-CONFIRMED -->
## Update 021E.1 — Shrub Realism V2 — Runtime

- [x] Launch v0.0.3-dev.6C.1.
- [x] Compile and link meadow shaders on GTX 970.
- [x] Confirm MSAA 2x.
- [x] Confirm separate shrub rendering.
- [x] Confirm two vegetation draw calls with shrubs visible.
- [x] Confirm procedural shrub triangle accounting.
- [x] Confirm meadow streaming and generation.
- [ ] Visually approve new shrub geometry.
- [ ] Improve fern geometry.
- [ ] Improve tall herb geometry.
- [ ] Improve seed grass geometry.
- [ ] Implement vegetation contact shadows.
- [ ] Implement shrub distance LOD.

<!-- UPDATE-021F-PERFORMANCE -->
## Update 021F — Vegetation Performance Overhaul

- [x] Separate grass generation from GPU buffer operations.
- [x] Implement CPU grass chunk cache.
- [x] Implement shared GPU grass buffer.
- [x] Group visible grass by LOD.
- [x] Limit grass rendering to three draw calls.
- [x] Avoid redundant instance uploads.
- [x] Measure grass queue refresh.
- [x] Measure grass CPU generation.
- [x] Measure grass instance packing.
- [x] Measure grass GPU upload submission.
- [x] Separate GPU stage diagnostics.
- [x] Compile v0.0.3-dev.6D.
- [ ] Verify grass density and rendering.
- [x] Verify streaming performance.
- [ ] Verify frame stability.
- [ ] Compare focused gameplay performance.
- [ ] Verify world regeneration and cache invalidation.


<!-- UPDATE-021F-RUNTIME-CONFIRMED -->

## Update 021F — Runtime Validation

- [x] Launch Grass Renderer V3.
- [x] Validate instance accounting.
- [x] Confirm three grass draw calls.
- [x] Confirm unchanged selection buffer reuse.
- [x] Confirm zero uploads in stationary sample.
- [x] Confirm 313 grass chunks cached.
- [x] Confirm initial streaming without spikes above 4 ms.
- [x] Confirm separate GPU rendering stage timings.
- [x] Confirm GTX 970 compatibility.
- [ ] Benchmark focused gameplay without FPS cap.
- [ ] Measure moving camera instance transfer cost.
- [ ] Add window focus information to profiling.
- [ ] Optimize terrain rendering materials.

<!-- UPDATE-021G-SHORELINES -->

## Update 021G — Living Shorelines

### 021G.1 — Shoreline Ecology
- [x] Implement shoreline habitat classification.
- [x] Differentiate freshwater and marine habitats.
- [x] Implement local water elevation sampling.
- [x] Implement shoreline proximity approximation.
- [x] Implement environmental suitability.
- [x] Implement deterministic shoreline patch distribution.
- [x] Validate synthetic freshwater river.
- [x] Validate synthetic coastal terrain.
- [x] Validate dry inland terrain.
- [x] Validate deterministic generation.
- [x] Compile Shoreline Ecology.

### 021G.2 — Freshwater Vegetation
- [ ] Procedural reed stalk geometry.
- [ ] Curved reed leaves.
- [ ] Cattail seed heads.
- [ ] Shoreline wind animation.
- [ ] Natural reed clusters.
- [ ] Vegetation LOD and culling.

### 021G.3 — Coastal Vegetation
- [ ] Dune grass.
- [ ] Salt tolerant coastal plants.
- [ ] Dry and humid shoreline variations.

### 021G.4 — Wild Vegetation Improvements
- [ ] Improve fern fronds.
- [ ] Improve wild herbs.
- [ ] Improve seed grass geometry.

### 021G.5 — Vegetation Exclusion
- [ ] Reduce grass growing through boulders.
- [ ] Reduce overlapping vegetation.
- [ ] Reduce grass beneath dense shrubs.

### 021G.6 — Vegetation Optimization
- [ ] Shrub geometry LOD.
- [ ] Shoreline vegetation performance benchmark.


<!-- UPDATE-021G2-LIVING-RIVERBANKS -->

## Update 021G.2 — Living Riverbanks

- [x] Validate shoreline ecological generator.
- [x] Validate 720 synthetic chunk benchmark.
- [x] Implement procedural reed geometry.
- [x] Implement curved leaf geometry.
- [x] Implement cattail seed heads.
- [x] Implement wet grass geometry.
- [x] Implement dune grass geometry.
- [x] Implement plant wind animation.
- [x] Implement three geometry LOD levels.
- [x] Implement shoreline streaming.
- [x] Implement shared GPU instance buffer.
- [x] Implement frustum and distance culling.
- [x] Implement shoreline diagnostics.
- [x] Implement optional developer shoreline preview.
- [x] Validate synthetic geometry addressing.
- [x] Compile Living Riverbanks.
- [ ] Validate shoreline shader compilation on GTX 970.
- [ ] Validate freshwater vegetation rendering.
- [ ] Validate coastal vegetation rendering.
- [ ] Validate vegetation height and ground attachment.
- [ ] Verify N visibility toggle.
- [ ] Verify F5 shoreline cache reset.
- [ ] Measure shoreline streaming performance.
- [ ] Visually approve reeds and cattails.
- [ ] Visually approve wet grass and dune grass.
- [ ] Separate shoreline GPU profiler stage.
- [ ] Exclude shoreline vegetation from boulders.
- [ ] Improve distant shoreline LOD transitions.


<!-- UPDATE-021G2-RUNTIME-CONFIRMED -->

### Update 021G.2 — Living Riverbanks

- [x] Launch Living Riverbanks.
- [x] Confirm shoreline renderer operation.
- [x] Confirm freshwater vegetation generation.
- [x] Confirm coastal vegetation rendering.
- [x] Confirm 121 cached shoreline chunks.
- [x] Confirm completed streaming queue.
- [x] Confirm all three geometry LOD batches.
- [x] Confirm shoreline GPU buffer reuse.
- [ ] Review freshwater vegetation appearance.
- [ ] Review coastal vegetation appearance.
- [ ] Validate roots on sloped terrain.
- [ ] Measure dedicated shoreline GPU timing.
- [ ] Stress-test fast shoreline traversal.


<!-- UPDATE-021G2-PERFORMANCE-REFERENCE -->

#### Shoreline performance reference

Test seed: 84729521

- Freshwater preview clusters: 43
- Cached chunks: 121
- Pending chunks: 0
- Cached clusters: 177
- Visible clusters in reference sample: 132
- Submitted triangles: 26316
- Draw calls: 3
- Average generation CPU: 0.696827 ms
- Peak generation CPU: 1.2907 ms
- Peak upload CPU: 0.0017 ms
- CPU instance payload: 8.29688 KiB


<!-- UPDATE-022A1-COMPATIBILITY -->

### 022A.1 — Source compatibility

- [x] Confirm actual source version.
- [x] Support Living Riverbanks 6E.2.
- [x] Remove unnecessary dependency on Coastal Vegetation V2.
- [x] Integrate Natural Color Pipeline.
- [x] Validate color mathematics.
- [x] Validate C++ integration.
- [x] Compile Natural Color Pipeline.
- [ ] Confirm runtime framebuffer operation.
- [ ] Confirm original image comparison.
- [ ] Confirm visual quality.
- [ ] Measure additional rendering cost.

### Deferred coastal vegetation work — 022F

- [ ] Verify installed dune grass geometry.
- [ ] Complete dedicated coastal grass geometry if missing.
- [ ] Repair automatic coastal vegetation preview.
- [ ] Validate close-range dune appearance.
- [ ] Validate freshwater vegetation appearance.


<!-- UPDATE-022B2-INTEGRATION -->

### Update 022B.2 — Atmospheric Renderer Integration

- [x] Confirm existing camera matrix assignment format.
- [x] Locate sky rendering pass.
- [x] Validate camera view integration.
- [x] Validate camera projection integration.
- [x] Insert atmospheric update before sky rendering.
- [x] Validate C++ syntax.
- [x] Generate atmospheric noise texture data.
- [x] Validate deterministic noise generation.
- [x] Validate seamless periodic noise.
- [x] Integrate World atmospheric shader.
- [x] Integrate Stone atmospheric shader.
- [x] Integrate Grass atmospheric shader.
- [x] Integrate Meadow atmospheric shader.
- [x] Integrate Shoreline atmospheric shader.
- [x] Install Atmospheric Renderer.
- [x] Compile Atmospheric World Overhaul.
- [ ] Confirm runtime shader compilation.
- [x] Confirm atmospheric renderer initialization.
- [x] Confirm atmosphere toggle.
- [ ] Review sky and sun appearance.
- [ ] Review atmospheric perspective.
- [ ] Review cloud shadow coverage.
- [ ] Review cloud movement.
- [ ] Measure atmospheric rendering performance.


<!-- UPDATE-022B-RUNTIME-CONFIRMED -->

## 022B — Atmospheric World Runtime Verification

- [x] Launch Atmospheric World.
- [x] Initialize atmospheric renderer.
- [x] Initialize 512x512 noise texture.
- [x] Configure ten atmospheric mip levels.
- [x] Confirm first atmospheric frame.
- [x] Confirm 112-byte uniform payload.
- [x] Confirm atmosphere disabling.
- [x] Confirm atmosphere re-enabling.
- [ ] Approve visual sky appearance.
- [ ] Approve atmospheric perspective.
- [ ] Approve cloud shadow appearance.
- [ ] Measure dedicated atmospheric GPU cost.
- [ ] Compare performance at identical resolution.


<!-- UPDATE-022C1-CSM-MATHEMATICS -->

# 022C — Dynamic Shadows

## 022C.1 — Cascaded Shadow Map Mathematics

- [x] Implement shadow quality presets.
- [x] Implement OFF shadow profile.
- [x] Implement LOW shadow profile.
- [x] Implement MEDIUM shadow profile.
- [x] Implement HIGH shadow profile.
- [x] Implement ULTRA shadow profile.
- [x] Implement shadow memory estimation.
- [x] Implement camera frustum slice reconstruction.
- [x] Implement directional light view matrices.
- [x] Implement orthographic shadow projections.
- [x] Implement stable cascade radii.
- [x] Implement light-space texel snapping.
- [x] Implement cascade overlap.
- [x] Implement cascade selection.
- [x] Test 4000 camera configurations.
- [x] Test 13000 calculated cascades.
- [x] Verify 104000 frustum corners.
- [x] Test full camera rotation.
- [x] Validate invalid sunlight rejection.
- [ ] Verify visual shadow stability in game.

## 022C.2 — Shadow GPU Renderer

- [x] Allocate depth texture arrays.
- [x] Create depth-only framebuffer.
- [x] Implement shadow rendering passes.
- [x] Implement shadow uniform buffer.
- [x] Connect shadow quality presets.
- [x] Implement shadow renderer diagnostics.
- [x] Implement runtime shadow toggle.
- [x] Add dedicated GPU timing.

## 022C.3 — Terrain and Geological Shadows

- [ ] Implement terrain shadow casting.
- [ ] Implement terrain shadow receiving.
- [ ] Implement boulder shadow casting.
- [ ] Implement boulder shadow receiving.
- [ ] Implement shadow caster visibility checks.
- [ ] Validate terrain self-shadowing.

## 022C.4 — Vegetation Shadow Receiving

- [ ] Implement grass shadow receiving.
- [ ] Implement meadow shadow receiving.
- [ ] Implement shrub shadow receiving.
- [ ] Implement shoreline shadow receiving.

## 022C.5 — Vegetation Shadow Casting

- [ ] Implement shrub shadow casting.
- [ ] Implement selected vegetation shadow casting.
- [ ] Implement shadow-specific vegetation LOD.
- [ ] Synchronize wind deformation with shadows.

## 022C.6 — Shadow Quality

- [ ] Implement PCF filtering.
- [ ] Implement slope-dependent bias.
- [ ] Implement cascade blending.
- [ ] Reduce shadow acne.
- [ ] Reduce detached shadow artifacts.
- [ ] Validate moving camera stability.

## 022C.7 — Performance

- [ ] Implement cascade update scheduling.
- [ ] Implement forced updates after teleportation.
- [ ] Invalidate shadows on terrain regeneration.
- [ ] Measure per-cascade GPU timing.
- [ ] Benchmark GTX 970.
- [ ] Optimize shadow draw calls.


<!-- UPDATE-022C2-DYNAMIC-RENDERER -->

## 022C.2 — Dynamic Shadow Renderer

### Confirmed mathematical tests

- [x] Validate 4000 camera configurations.
- [x] Validate 13000 shadow cascades.
- [x] Validate 104000 frustum corners.
- [x] Confirm camera rotation radius stability.
- [x] Confirm maximum measured snapping displacement below 0.80 texels.

### Implementation

- [x] Implement D32F texture array allocation.
- [x] Implement depth-only framebuffer setup.
- [x] Implement terrain depth shader.
- [x] Implement per-cascade caster visibility.
- [x] Implement shadow uniform buffer.
- [x] Implement terrain shadow casting.
- [x] Implement terrain shadow receiving.
- [x] Implement stone shadow receiving.
- [x] Implement grass shadow receiving.
- [x] Implement meadow shadow receiving.
- [x] Implement shoreline shadow receiving.
- [x] Implement initial PCF filtering.
- [x] Implement cascade transition blending.
- [x] Implement initial depth bias.
- [x] Implement cascade visualization.
- [x] Implement asynchronous depth GPU timer.

### Runtime verification

- [x] Compile Dynamic Shadow Renderer.
- [ ] Confirm runtime GLSL compilation.
- [ ] Confirm depth framebuffer completeness.
- [ ] Confirm first terrain depth pass.
- [ ] Confirm shadow diagnostics.
- [ ] Confirm cascade visualization.
- [ ] Confirm shadow toggle.
- [ ] Validate terrain shadows visually.
- [ ] Validate vegetation shadow receiving.
- [ ] Inspect shadow acne.
- [ ] Inspect detached shadows.
- [ ] Validate shadow stability while moving.
- [ ] Test F5 terrain regeneration.
- [ ] Measure shadow depth GPU time.
- [ ] Measure total shadow receiver cost.
- [ ] Check interaction with legacy terrain shading.

### Remaining shadow work

- [ ] Implement geometry-based boulder shadow casting.
- [ ] Replace redundant artificial stone shadows.
- [ ] Implement shrub shadow casting.
- [ ] Implement shadow-specific vegetation LOD.
- [ ] Implement cascade update scheduling.
- [ ] Implement per-cascade GPU measurements.
- [ ] Integrate directional shadows into PBR lighting.

