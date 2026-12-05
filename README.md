# The Last Show: a haunted circus (DMET 502 Project 2)

A night visitor sneaks into an abandoned circus. Scene 1 is **The Big Top** (the ring and stage under the tent).
Scene 2 is **Backstage** (the clowns' dressing room). The project uses modern OpenGL 3.3 core and is split so **4 people** can work in parallel.

Every header (`.h`) is the **contract**: all classes and method signatures are already defined.
Every `.cpp` compiles and runs today. Each person fills in the `TODO(WP#)` parts they own.

> Search the code for `TODO(WP1)` … `TODO(WP4)` to find your tasks.

---

## 1. Build and run

| Setup | Steps |
|---|---|
| **Visual Studio 2022** (needs the *Desktop development with C++* workload) | Open `Project2.sln` → **x64 / Debug** → F5 |
| **CMake + MinGW** (e.g. VS Code) | `cmake --preset mingw` → `cmake --build --preset mingw` → run `build/mingw/Project2.exe` |
| **CMake + Visual Studio** | `cmake --preset vs2022` → open `build/vs2022/Project2.sln` |

* Visual Studio uses the prebuilt libraries in `external/` (copied from the course template).
* MinGW builds GLFW 3.4 + Assimp 6.0.5 from the sources in `external/glfw-src` and `external/assimp-src`.
  This needs no internet; the first build takes a few minutes. If `external/assimp-src` is missing,
  CMake downloads the full Assimp archive (~200 MB of test models included). It's much faster to
  recreate the code-only copy (~25 MB):
  ```
  cd external
  git clone --depth 1 --branch v6.0.5 --filter=blob:none --sparse https://github.com/assimp/assimp.git assimp-src
  cd assimp-src && git sparse-checkout set code include contrib cmake-modules
  ```
* The exe finds `shaders/` and `assets/` by itself, no matter where it is started from.
* At startup the console prints a **requirement checklist** (8 models per scene, no reused models,
  textures, 4 interactables, light types). Keep it green.
* Command-line options:
  * `--scene 2` starts in Backstage; `--view third|top|front|side` starts in that camera view.
  * `--frames 300` quits after 300 frames (smoke test).
  * `--screenshot shot.bmp` (with `--frames`) saves the last frame, for the report and the video thumbnail.

Missing model files show up as **magenta checker cubes**, so the rooms can be laid out before the models exist.

---

## 2. Folder structure

```
Project2/
├── src/                          ← all our code (this is what gets submitted)
│   ├── main.cpp                  entry point
│   ├── core/                     WP1  window, input, main loop, config, resources
│   │   ├── Application.h/.cpp    owns every system, runs the frame, wires modules together
│   │   ├── Config.h              ALL constants + ALL key bindings
│   │   ├── GL.h                  include OpenGL through this (glad before glfw)
│   │   ├── Input.h/.cpp          IsDown / WasPressed / mouse
│   │   ├── MathUtils.h           lerp, smoothstep, noise, yaw/pitch → direction
│   │   ├── Paths.h/.cpp          finds the project root
│   │   ├── ResourceManager.h/.cpp loads each model / texture once
│   │   └── Window.h/.cpp         GLFW window + GL 3.3 core context
│   ├── render/                   WP1  Shader, Texture, Mesh, Model (Assimp), Primitives, Renderer
│   ├── scene/                    WP1  Scene base, SceneObject, SceneManager, Transform, Bounds, AnimState
│   │   └── scenes/               WP4  BigTopScene.cpp / BackstageScene.cpp (the two rooms)
│   ├── player/                   WP1  Player (movement, boundaries, body model)
│   ├── camera/                   WP1  CameraController (1st/3rd person, Top/Front/Side, focus), CameraTransition
│   ├── interaction/              WP2  Animation types, Interactable, InteractionSystem
│   ├── ui/                       WP2  HUD (4 buttons, prompt), TextRenderer, UIButton
│   ├── lighting/                 WP3  Lights.h structs, LightManager
│   ├── effects/                  WP3  HorrorEffect
│   ├── audio/                    WP4  AudioManager (bonus sounds)
│   └── vendor/                   third-party single files: glad, stb_image, stb_easy_font, miniaudio
├── shaders/                      scene.vert/.frag (lighting, WP3), light_cube.*, ui.*
├── docs/                         concept art for the two rooms
├── assets/                       NOT submitted
│   ├── models/player/  models/bigtop/  models/backstage/
│   ├── textures/bigtop/  textures/backstage/
│   ├── sounds/   ui/
├── external/                     NOT submitted
│   ├── include/glm/              GLM (header-only)
│   ├── glfw/  assimp/            prebuilt MSVC libraries from the course template (Visual Studio)
│   └── glfw-src/  assimp-src/    library sources for MinGW builds (no download needed)
├── CMakeLists.txt  CMakePresets.json
└── Project2.sln  Project2.vcxproj  Project2.vcxproj.filters
```

---

## 3. Work packages (4 people)

| WP | Owner | Owns | Delivers |
|---|---|---|---|
| **WP1** Player, Camera & Core | ______ | `core/`, `render/`, `scene/` (base classes), `player/`, `camera/`, build files | Boundaries + collisions, sprint, **third person** (upper body visible), **Top / Front / Side views framing the whole room** (orthographic), returning to normal navigation, applying the camera shake. Also: merges everyone's work, keeps the build green, checks the Visual Studio build |
| **WP2** Interactions & HUD | ______ | `interaction/`, `ui/` | The 5 animation types, the **distance + viewing-angle** trigger test, per-object camera pose, the fly-in → animate → fly-out → **reset** state machine, highlight + "Press E" prompt, the **4 on-screen buttons** (keys + mouse) and HUD text |
| **WP3** Lighting & Horror | ______ | `lighting/`, `effects/`, `shaders/scene.frag` | Light keys (brightness / colour / flashlight / moon), automatic light animation (flickering tube, pulsing string lights), the flashlight following the player, **horror: camera shake + red flickering lights + objects moving on their own**. Also edits the **video** |
| **WP4** Circus Scenes & Audio | ______ | `scene/scenes/`, `audio/`, `assets/` | Finds every model / texture / sound in the **asset list below**, builds both rooms to match the concept art, tunes the 8 interactables and the light positions, keeps the credits list |

**Timeline (deadline Sat 12 Dec):**
* **by Dec 5:** everyone finishes their TODOs, and WP4 has most models in.
* **Dec 6:** merge day (WP1).
* **Dec 7–10:** polish and fix bugs.
* **Dec 11:** record the video.
* **Dec 12:** zip, test a clean build, submit.

---

## 4. The theme and the asset list (WP4)

The concept art is in `docs/concept_bigtop.png` and `docs/concept_backstage.png`. The rooms in code already follow it: positions, sizes, which objects are interactive, light colours, fog.
Each path below is exactly what the code loads, so **drop the file there and it appears**.
Every model file may be used **once** in the whole game. "Extra" items are optional realism.

### Scene 1: The Big Top (`assets/models/bigtop/<name>/<name>.glb`)
| Object | `<name>` | Interactive (E) | Search terms |
|---|---|---|---|
| Stage with bulb-lit marquee arch + curtains | `circus_stage` | ✔ **marquee bulbs flash** (Color) | circus stage, theatre stage curtains |
| Giant clown statue | `clown_statue` | ✔ **turns around to face you, eyes go red** (Hinge + Color) | clown statue, creepy clown bust |
| Striped circus ball | `circus_ball` | ✔ **rolls across the ring** (Translate + Rotate) | circus ball, striped ball |
| Animal cage wagon | `cage_wagon` | ✔ **something rattles the bars** (Translate shake) | circus wagon, animal cage wagon |
| Painted ring floor | `circus_ring` | | circus ring, arena floor |
| Star drum pedestal | `drum_pedestal` | | circus pedestal, circus podium |
| Stack of crates | `crate_stack` | | wooden crates |
| Hay bales | `hay_bales` | | hay bale |
| Ticket booth (extra) | `ticket_booth` | | carnival ticket booth |
| Red balloons (extra) | `balloons` | | balloon bunch |
| String lights (extra, glows) | `string_lights` | | festoon lights, string light bulbs |

### Scene 2: Backstage (`assets/models/backstage/<name>/<name>.glb`)
| Object | `<name>` | Interactive (E) | Search terms |
|---|---|---|---|
| Vanity mirror with bulbs | `vanity_mirror` | ✔ **bulbs flicker, glass glows red** (Color) | vanity mirror bulbs, dressing room mirror |
| Costume rack | `costume_rack` | ✔ **slides aside** (Translate) | clothes rack costumes |
| Knife-throwing wheel | `knife_wheel` | ✔ **spins** (Rotate) | knife throwing wheel, circus target wheel |
| Jester doll | `jester_doll` | ✔ **"breathes" / swells** (Scale) | jester doll, harlequin puppet |
| Make-up table | `makeup_table` | | vanity desk, dressing table |
| Wooden chair | `vanity_chair` | | old wooden chair |
| Mannequin in clown costume | `clown_mannequin` | | mannequin clown costume |
| Striped trunk | `striped_trunk` | | old trunk chest |
| Prop shelf (extra) | `prop_shelf` | | shelf with props |
| Hula hoop (extra) | `hula_hoop` | | hula hoop |
| Star rug (extra) | `star_rug` | | round rug |
| Caged pendant lamp (extra, glows) | `pendant_lamp` | | industrial cage pendant lamp |

**Player:** `assets/models/player/player.glb`, a human visitor or night guard about 1.8 m tall (search: survivor character, low poly man).

**Textures** (`assets/textures/...`, tileable from ambientCG or Poly Haven, CC0):
* `bigtop/sawdust_floor.jpg`, `bigtop/tent_stripes.jpg` (red/cream vertical stripes), `bigtop/tent_roof.jpg`, and `bigtop/clown_banner.jpg` + `clown_banner_2.jpg` (any clown poster image)
* `backstage/wood_planks.jpg`, `backstage/striped_wallpaper_peeling.jpg`, `backstage/dirty_ceiling.jpg`, `backstage/circus_poster.jpg`, `backstage/red_curtain.jpg`

**Sounds** (`assets/sounds/`, freesound.org / pixabay, .wav or .mp3):
* events: `footstep.wav`, `interact.wav`, `bump.wav`, `click.wav`, `whoosh.wav`, `horror_on.wav`, `horror_off.wav`, `switch.wav`
* music: `bigtop_music_box.mp3` (slow, detuned carnival music), `backstage_ambience.mp3` (creaks, dripping)
* objects: `marquee_buzz.wav`, `clown_laugh.wav`, `ball_roll.wav`, `cage_rattle.wav`, `mirror_whisper.wav`, `rack_slide.wav`, `wheel_spin.wav`, `jester_giggle.wav`

**Tips:** prefer `.glb` (textures inside the file). Sources: Sketchfab (Downloadable filter), Poly Pizza, Fab.com free assets, CGTrader free.
Keep each model under ~50k triangles. Keep `assets/CREDITS.txt` (author + licence + link): CC-BY models need credit, and the end of the video is a good place for it.

---

## 5. How the modules talk

Frame order (`Application::Update`): player → scene → interactions → horror → lights → **camera last** → sounds.

| Caller | Calls | Purpose |
|---|---|---|
| InteractionSystem (WP2) | `CameraController::BeginFocus / EndFocus / IsMoving / IsFocusActive` (WP1) | fly to the object, then back |
| InteractionSystem (WP2) | `Interactable::CanTrigger / ComputeCameraPose / Start / Update / Reset` | range + angle, camera pose, animation |
| HorrorEffect (WP3) | `CameraController::SetShake` (WP1), `LightManager::SetEffectParams`, `SceneObject::horrorAnim` | the 3 horror parts |
| Scenes (WP4) | `Scene::AddObject / AddGround / AddRoomShell / AddBox`, `SceneObject::MakeInteractable`, `LightManager::Add*Light` | build the rooms |
| Renderer (WP1) | `LightManager::Upload`, `HorrorEffect::ApplyToShader`, `SceneObject::Draw` | shader uniforms |

**Animation layers.** A `SceneObject` has a base `transform` that never changes after `Load()`, plus two `AnimState` layers.
`interactionAnim` is written by WP2 and `horrorAnim` by WP3. Resetting an object (spec) means resetting its layers, so the reset is always exact.

**Glow.** `SceneObject::emissive` (or `.Glow(r,g,b)`) makes bulbs, marquee lights and lamps look lit without spending one of the
4 point lights per bulb.

**Shader uniform names** in `shaders/scene.frag` must match `LightManager::Upload`, `Mesh::Draw` and `SceneObject::Draw`.

---

## 6. Rules for working in parallel

1. **Only edit the `.cpp` files you own.** Headers are shared. You may **add** methods/members to your own headers.
   **Never rename or remove a signature** without telling the team (it breaks other people's code).
2. **Keys live only in `core/Config.h`** (`Keys::...`), so no two features share a key.
3. Asset paths are project-relative with forward slashes: `"assets/models/bigtop/circus_ball/circus_ball.glb"`.
4. **No model file may be used twice**, in the same scene or across scenes. The startup checklist reports duplicates.
5. New files: CMake picks them up automatically. Visual Studio users: *Add → Existing Item*, and commit the updated `.vcxproj`.
6. Use git with one branch per WP, and merge often. Before merging, make sure it **compiles** (a compile error = grade 0).

---

## 7. Recipes

**Add a model** (inside `BigTopScene::Load`):
```cpp
AddObject("Crate stack", res.GetModel("assets/models/bigtop/crate_stack/crate_stack.glb"))
    .At(-5.5f, 0.0f, -7.5f)       // feet position (metres)
    .RotateY(15.0f)
    .FitToHeight(1.6f)            // or .FitInside({w, h, d}) for flat / wide things
    .Solid(0.9f);                 // the player can't walk through it
// Model has no texture? Every model must be textured:
//   .UseTexture(res.GetTexture("assets/textures/bigtop/wood.jpg"))
// A bulb / lamp model:  .Glow(1.2f, 0.9f, 0.5f)
```

**Make it interactable** (own distance, angle and camera):
```cpp
SceneObject& wheel = AddObject("Knife wheel", res.GetModel("assets/models/backstage/knife_wheel/knife_wheel.glb"));
wheel.At(3.6f, 0, -3.5f).RotateY(-90).FitToHeight(1.8f);
wheel.pivot = glm::vec3(0, 0.9f, 0);                   // spin around the hub
InteractableSettings s;
s.prompt = "Press E to spin the wheel";
s.triggerDistance = 2.2f;  s.triggerAngleDeg = 30;     // spec: distance AND viewing angle
s.camera.distance = 2.6f;  s.camera.yawDeg = -90;  s.camera.pitchDeg = 5;
wheel.MakeInteractable(s, std::unique_ptr<Animation>(new RotateAnimation(glm::vec3(0, 0, 1), 240.0f)));
```
Animation types: `RotateAnimation`, `TranslateAnimation`, `ScaleAnimation`, `ColorAnimation`, `HingeAnimation`, `CompositeAnimation` (several at once).

**Cheap wall decoration** (banners, posters, not counted as models): `AddBox(res, "Poster", {0.02f, 1.0f, 0.7f}, {3.97f, 1.8f, -1.7f}, "assets/textures/backstage/circus_poster.jpg", 0.0f);`

**Add a light:** `PointLight p; p.position = {...}; m_lights.AddPointLight(p);` (max 4 point + 2 spot per scene) and call `m_lights.CaptureBaseState()` at the end of `Load()`.

---

## 8. Controls

| Key | Action | Key | Action |
|---|---|---|---|
| W / S | forward / backward | A / D | left / right |
| ← / → | turn | ↑ / ↓ | look up / down |
| E | interact (only in range + angle) | Shift | sprint |
| 1 / 2 | Big Top / Backstage (any time, any order) | H | horror on / off |
| Z / X / C | Top / Front / Side view (press again = back) | V | Perspective: 1st ↔ 3rd person |
| F | flashlight | + / − | light brightness |
| B | light colour (carnival palette) | L | automatic light animation |
| K | moonlight on / off | G | light gizmos |
| F1 | help | Esc | quit |

---

## 9. Spec checklist → where it lives

| Requirement | Where |
|---|---|
| Imported textured models, own model matrix, ground, boundaries | `render/Model`, `SceneObject::GetModelMatrix`, `Scene::AddGround`, `Bounds` + `Player::Update` |
| 2 scenes, ≥ 8 different models each, realistic | `scene/scenes/BigTopScene.cpp`, `BackstageScene.cpp`, checked by `SceneManager::ValidateRequirements` |
| Keyboard navigation, time-based | `Player::Update` (speed × dt) |
| 4 interactive objects, several animation types, own range + angle + camera, reset | `interaction/*`, `CameraController::BeginFocus/EndFocus` |
| Player model | `Player::SetModel` (`Config::kPlayerModelPath`) |
| Scene switching by key, any time | `Application::SwitchScene` |
| 1st + 3rd person camera | `CameraController` |
| 4 buttons: Top / Front / Side / Perspective, keys + mouse, whole scene framed, can still move | `ui/HUD`, `CameraController::ComputePlanar / ComputeOrtho` |
| ≥ 3 lights of different types, computed in shaders, intensity changes | `shaders/scene.frag`, `LightManager` |
| Horror key: camera movement + light effects + object animations | `effects/HorrorEffect` |
| Bonus: 5 sounds | `audio/AudioManager` + calls in `Application` |
| OpenGL 3.3 core, own shaders | `core/Window.cpp`, `shaders/` |

**Ambiguities, read safely:** we use **4 interactables per scene** (not 4 in total). The player model is shared by both scenes, since it is the player, not a scene model.

---

## 10. Submission (deadline Sat 12 Dec 2026, 11:59 PM)

* Zip **`src/`, `shaders/`, `CMakeLists.txt`, `CMakePresets.json`, `Project2.sln`, `Project2.vcxproj`, `Project2.vcxproj.filters`, `README.md`**.
  Do **not** include `external/`, `assets/` or `build/`.
* Name it `[Team name]-[Name of one team member].zip`, upload it to Drive and grant access.
* Before zipping, build from a **clean copy**. Files with compilation errors get **zero**.
* Video: 2–5 min with voice-over (description, aim, how to play), in this order:
  university name + logo → course + semester → project name → students' names → content → thank you.
