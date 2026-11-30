# WP4 → WP2 Horror Interaction Handoff

**Project:** The Last Show — Haunted Circus  
**From:** Person 4 (WP4 — scenes / assets)  
**To:** Person 2 (WP2 — interactions / HUD)  
**Also relevant:** WP1 (camera), WP3 (horror lighting effects)

## API capability summary (read-only inspection)

`InteractableSettings` / `SceneObject::MakeInteractable()` currently support:

| Setting | Supported |
|---------|-----------|
| E-key interaction | Yes (WP2 `Interactable` / `InteractionSystem`) |
| `triggerDistance` | Yes |
| `triggerAngleDeg` | Yes |
| `prompt` | Yes |
| `sound` path (wav/mp3) | Yes (Application plays on trigger) |
| `duration`, `cameraMoveTime` | Yes |
| `InteractionCamera` (distance/yaw/pitch/fov/targetOffset) | Yes |
| Animations: Rotate / Translate / Scale / Color / Hinge / Composite | Yes |
| `SceneObject::pivot` for hinge | Yes |
| Automatic proximity trigger (no E) | **No** |
| One-shot-per-scene-entry flag | **No** |
| Camera shake | **No** |
| On-screen scare overlay / mirror face | **No** |
| Per-mesh door/lid animation | **No** (whole `SceneObject` only) |
| Per-scare lighting pulse hook | **No** (WP3 `HorrorEffect` is separate) |

**Status legend used below**

- **CONFIGURED** — present in WP4 scene code via existing APIs  
- **PLANNED** — intended behaviour that WP2/WP1/WP3 must implement  
- **WORKING** — never claimed here; jump scares are not verified as complete gameplay

---

## Scare 1 — Jack-in-the-box

| Field | Value |
|-------|--------|
| Scene | The Big Top |
| Exact object name | `Jack-in-the-box` |
| Model path | `assets/models/bigtop/jack_in_the_box/jack_in_the_box.glb` |
| Position | `(-4.6, 0.0, 3.35)`, `RotateY(55)`, `FitToHeight(0.85)`, `Solid(0.35)` |
| Intended activation | **Automatic proximity** ~2 m (preferred). E interim also configured. |
| Trigger distance | `2.0` m (CONFIGURED) |
| Viewing angle | `50` deg (CONFIGURED, wide for aisle approach) |
| Desired animation | Lid opens + clown bursts upward |
| CONFIGURED animation | `Composite(Translate(0, 0.95, 0) once 0.55s + Color flash red)` |
| Sound | `assets/sounds/jack_in_box_sting.wav` (CONFIGURED) |
| Camera | distance `1.8`, yaw `40`, pitch `18`, fov `40`, move `0.35s`, duration `2.4s` (CONFIGURED) |
| Lighting | Brief red flash / spotlight punch (PLANNED — WP3) |
| Duration / reset | Play ~2.4s then reset to initial (CONFIGURED via Interactable reset). **Once per scene entry** then ignore until re-enter (PLANNED — WP2) |
| WP4 configured | Placement, E registration, distance/angle, camera, Translate+Color, sting sound |
| WP2 must implement | Auto proximity without E; one-shot latch per scene entry; optional true lid/spring sub-mesh anim if splitting model |
| WP1 dependency | Existing focus-camera fly-to (`InteractionCamera`) |
| WP3 dependency | Optional scare lighting pulse when this object fires |

---

## Scare 2 — Clown statue

| Field | Value |
|-------|--------|
| Scene | The Big Top |
| Exact object name | `Clown statue` |
| Model path | `assets/models/bigtop/clown_statue/clown_statue.glb` |
| Position | `(-3.05, 0.5, 5.15)`, `RotateY(48)`, `FitToHeight(2.55)`, `Solid(0.95)` |
| Intended activation | Sudden scare on approach **or** E (identity preserved as E interactable) |
| Trigger distance | `2.8` m (CONFIGURED) |
| Viewing angle | `35` deg (CONFIGURED) |
| Desired animation | Sudden head/body turn + creepy laugh |
| CONFIGURED animation | `Composite(Hinge 165° in 0.55s + Color → blood red)` |
| Sound | `assets/sounds/clown_scare_laugh.wav` (CONFIGURED; replaces softer laugh for scare) |
| Camera | distance `2.6`, yaw `45`, pitch `8`, fov `42`, move `0.45s`, duration `3.2s` (CONFIGURED) |
| Lighting | Optional red rim flash (PLANNED — WP3) |
| Duration / reset | ~3.2s then Interactable reset (CONFIGURED). Optional scare cooldown (PLANNED — WP2) |
| WP4 configured | Enhanced E settings, faster hinge scare, scare laugh path |
| WP2 must implement | Optional proximity auto-scare; cooldown; keep E identity |
| WP1 dependency | Focus camera |
| WP3 dependency | Optional horror jolt timed with laugh |

---

## Scare 3 — Cage wagon

| Field | Value |
|-------|--------|
| Scene | The Big Top |
| Exact object name | `Cage wagon` |
| Model path | `assets/models/bigtop/cage_wagon/cage_wagon.glb` |
| Position | `(-7.6, 0.0, -2.2)`, `RotateY(42)`, `FitInside(4.4, 2.85, 2.2)`, `Solid(1.65)` |
| Intended activation | E (preserve identity); optional proximity if something “wakes” inside |
| Trigger distance | `3.2` m (CONFIGURED) |
| Viewing angle | `30` deg (CONFIGURED) |
| Desired animation | Violent shaking / bar rattle |
| CONFIGURED animation | `Translate(0.14, 0.05, 0.1)` ping-pong cycle `0.08s` |
| Sound | `assets/sounds/cage_violent_rattle.wav` (CONFIGURED) |
| Camera | distance `4.5`, yaw `55`, pitch `10`, fov `48`, move `0.5s`, duration `2.8s` (CONFIGURED) |
| Lighting | None required; optional flicker (PLANNED — WP3) |
| Duration / reset | ~2.8s then reset (CONFIGURED) |
| WP4 configured | Stronger shake amplitude/speed, violent rattle sound, tighter scare camera |
| WP2 must implement | Optional proximity wake; keep E identity |
| WP1 dependency | Focus camera |
| WP3 dependency | Optional |

---

## Scare 4 — Vanity mirror

| Field | Value |
|-------|--------|
| Scene | Backstage |
| Exact object name | `Vanity mirror` |
| Model path | `assets/models/backstage/vanity_mirror/vanity_mirror.glb` |
| Position | `(-3.15, 1.0, 4.05)`, `RotateY(90)`, `FitToHeight(1.35)` |
| Intended activation | E (preserve identity) |
| Trigger distance | `2.0` m (CONFIGURED) |
| Viewing angle | `30` deg (CONFIGURED) |
| Desired animation | Frightening clown face appears briefly + screech |
| CONFIGURED animation | Aggressive `Color` pulse to blood red (`4.0` Hz ping-pong) |
| Sound | `assets/sounds/mirror_screech.wav` (CONFIGURED) |
| Camera | distance `1.5`, yaw `90`, pitch `4`, fov `38`, move `0.4s`, duration `2.6s` (CONFIGURED) |
| Lighting | Vanity bulbs spike / red wash (PLANNED — WP3) |
| Duration / reset | ~2.6s then reset (CONFIGURED) |
| WP4 configured | Scare sound, tighter FOV/camera, harsher Color pulse |
| WP2 must implement | **Clown-face overlay / material swap** (not representable with Color alone) |
| WP1 dependency | Focus camera filling the mirror |
| WP3 dependency | Optional vanity light surge |

---

## Scare 5 — Jester doll

| Field | Value |
|-------|--------|
| Scene | Backstage |
| Exact object name | `Jester doll` |
| Model path | `assets/models/backstage/jester_doll/jester_doll.glb` |
| Position | `(2.15, 0.72, 4.65)`, `RotateY(-130)`, `FitToHeight(1.05)` (on striped trunk) |
| Intended activation | E (preserve identity) |
| Trigger distance | `1.8` m (CONFIGURED) |
| Viewing angle | `35` deg (CONFIGURED) |
| Desired animation | Sudden scale **and** position lunge + disturbing giggle |
| CONFIGURED animation | `ScaleAnimation(1.0 → 1.55, 2.4 Hz)` |
| Sound | `assets/sounds/jester_scare_giggle.wav` (CONFIGURED) |
| Camera | distance `1.25`, yaw `-90`, pitch `12`, fov `36`, move `0.35s`, duration `2.4s` (CONFIGURED) |
| Lighting | Optional |
| Duration / reset | ~2.4s then reset (CONFIGURED) |
| WP4 configured | Bigger scale scare, scare giggle, closer FOV |
| WP2 must implement | Composite Scale+**Translate** lunge toward player (WP4 left Scale-only to avoid fighting trunk placement); keep E identity |
| WP1 dependency | Focus camera |
| WP3 dependency | Optional |

---

## Scare 6 — Old wardrobe

| Field | Value |
|-------|--------|
| Scene | Backstage |
| Exact object name | `Old wardrobe` |
| Model path | `assets/models/backstage/old_wardrobe/old_wardrobe.glb` |
| Position | `(-3.05, 0.0, -4.55)`, `RotateY(90)`, `FitInside(1.35, 2.15, 0.85)`, `Solid(0.7)` |
| Pivot | `(-0.55, 1.0, 0.0)` object-space (CONFIGURED for hinge) |
| Intended activation | **E-based** (CONFIGURED). Proximity optional alternative (PLANNED). |
| Trigger distance | `2.2` m (CONFIGURED) |
| Viewing angle | `40` deg (CONFIGURED) |
| Desired animation | Door slams open, reveals something frightening |
| CONFIGURED animation | `HingeAnimation(75°, 0.35s)` on whole object |
| Sound | `assets/sounds/wardrobe_slam.wav` (CONFIGURED) |
| Camera | distance `2.4`, yaw `90`, pitch `6`, fov `45`, move `0.4s`, duration `2.2s` (CONFIGURED) |
| Lighting | Dark interior flash / silhouette (PLANNED — WP3) |
| Duration / reset | ~2.2s then reset (CONFIGURED) |
| Clearance note | Costume rack slides to ~`z=-2.55`; wardrobe at `z=-4.55` — no overlap |
| WP4 configured | New interactable registration, hinge pivot, slam sound, camera |
| WP2 must implement | True per-door mesh hinge if available; spawn/reveal scare prop inside; optional proximity |
| WP1 dependency | Focus camera |
| WP3 dependency | Optional interior flash |

---

## Sound assets (WP4)

| File | Use | Licence |
|------|-----|---------|
| `assets/sounds/jack_in_box_sting.wav` | Jack-in-the-box | WP4 synthesized, CC0 |
| `assets/sounds/clown_scare_laugh.wav` | Clown statue | WP4 synthesized, CC0 |
| `assets/sounds/cage_violent_rattle.wav` | Cage wagon | WP4 synthesized, CC0 |
| `assets/sounds/mirror_screech.wav` | Vanity mirror | WP4 synthesized, CC0 |
| `assets/sounds/jester_scare_giggle.wav` | Jester doll | WP4 synthesized, CC0 |
| `assets/sounds/wardrobe_slam.wav` | Old wardrobe | WP4 synthesized, CC0 |

Format: mono PCM WAV 22.05 kHz 16-bit (compatible with miniaudio).

---

## Original eight interactables — preserved

| Scene | Object | Still registered |
|-------|--------|------------------|
| Big Top | Stage | Yes |
| Big Top | Clown statue | Yes (scare-enhanced) |
| Big Top | Circus ball | Yes |
| Big Top | Cage wagon | Yes (scare-enhanced) |
| Backstage | Vanity mirror | Yes (scare-enhanced) |
| Backstage | Costume rack | Yes |
| Backstage | Knife wheel | Yes |
| Backstage | Jester doll | Yes (scare-enhanced) |

**New registrations:** `Jack-in-the-box`, `Old wardrobe`.

---

## Integration blockers for WP2

1. **No proximity-auto API** — `Interactable` is E-gated (`CanTrigger` + InteractionSystem). Auto jack-in-box / optional proximity scares need WP2 logic.
2. **No one-shot latch** — Interactable resets and can be E-triggered again; “once per scene entry” needs WP2 state.
3. **No overlay / face reveal** — mirror clown face cannot be done with Color alone.
4. **Whole-object animation only** — wardrobe doors / jack lid need multi-node control or a dedicated scare animation path in WP2.
5. **No scare lighting hook** — coordinate with WP3 if flashes should sync to interaction start.
6. **Do not claim WORKING** until WP2 verifies E + planned proximity paths in gameplay.

---

## Suggested WP2 acceptance checks

- [ ] E on all 10 interactables (8 original + 2 new) still fires camera + anim + sound  
- [ ] Jack-in-the-box auto-proximity (~2 m) once per Big Top entry  
- [ ] Mirror shows a frightening face (overlay or material) during its scare window  
- [ ] Wardrobe open reveals an interior scare beat  
- [ ] Objects reset cleanly; no soft-locks on camera focus  
- [ ] ValidateRequirements still passes after WP2 changes  
