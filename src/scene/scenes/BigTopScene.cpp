#include "scene/scenes/BigTopScene.h"

#include "core/ResourceManager.h"
#include "interaction/Animation.h"
#include "interaction/Interactable.h"
#include "render/Model.h"
#include "render/Texture.h"

#include <cmath>
#include <memory>
#include <string>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// =====================================================================
//  SCENE 1 - THE BIG TOP  (concept: the circus-ring image)
//
//  An abandoned circus tent at night: striped canvas, sawdust and hay on
//  the floor, a stage with a bulb-lit marquee arch, an animal cage wagon,
//  a giant clown statue, red balloons, string lights.
//
//  Layout: the tent spans x -12..12, z -10..10. The player enters at z = +8.5
//  and looks toward the stage at z = -8 (-Z).
//
//  Light budget (engine hard caps): <= 4 point lights, <= 2 spot lights.
// =====================================================================

void BigTopScene::Load(ResourceManager& res)
{
    m_name = "The Big Top";
    m_bounds = Bounds::FromSize(24.0f, 20.0f, 9.0f);  // inside the tent: 24 m x 20 m, 9 m high
    m_spawnPosition = glm::vec3(0.0f, 0.0f, 8.5f);    // at the entrance
    m_spawnYawDeg = -90.0f;                           // facing the stage (-Z)
    m_fogColor = glm::vec3(0.028f, 0.006f, 0.01f);    // blood-dust fog
    m_fogDensity = 0.048f;
    m_musicPath = "assets/sounds/bigtop_music_box.mp3";

    // ---------------------------------------------------------------- the tent
    AddGround(res, "assets/textures/bigtop/sawdust_floor.jpg", 2.6f);
    {
        const Bounds& b = m_bounds;
        const glm::vec3 size = b.Size();
        const glm::vec3 c = b.Center();
        const float h = b.height;
        const float t = 0.2f;
        const float wallTile = 3.6f;
        AddBox(res, "Wall -Z", glm::vec3(size.x + 2 * t, h, t), glm::vec3(c.x, h * 0.5f, b.min.y - t * 0.5f),
               "assets/textures/bigtop/tent_stripes.jpg", wallTile);
        SceneObject& front = AddBox(res, "Wall +Z", glm::vec3(size.x + 2 * t, h, t),
               glm::vec3(c.x, h * 0.5f, b.max.y + t * 0.5f), "assets/textures/bigtop/tent_stripes.jpg", wallTile);
        AddBox(res, "Wall -X", glm::vec3(t, h, size.z), glm::vec3(b.min.x - t * 0.5f, h * 0.5f, c.z),
               "assets/textures/bigtop/tent_stripes.jpg", wallTile);
        SceneObject& right = AddBox(res, "Wall +X", glm::vec3(t, h, size.z),
               glm::vec3(b.max.x + t * 0.5f, h * 0.5f, c.z), "assets/textures/bigtop/tent_stripes.jpg", wallTile);
        SceneObject& ceil = AddBox(res, "Ceiling", glm::vec3(size.x + 2 * t, t, size.z + 2 * t),
               glm::vec3(c.x, h + t * 0.5f, c.z), "assets/textures/bigtop/tent_roof.jpg", 7.0f);
        ceil.HideInView(ViewMode::Top);
        front.HideInView(ViewMode::Front);
        right.HideInView(ViewMode::Side);
    }

    // Sloped canopy panels so the upper volume reads as a tent, not a flat room.
    {
        SceneObject& canopyL = AddBox(res, "Canopy left", glm::vec3(12.5f, 0.1f, 20.5f),
               glm::vec3(-5.8f, 7.55f, 0.0f), "assets/textures/bigtop/tent_roof.jpg", 5.0f);
        canopyL.transform.rotationDeg.z = 16.0f;
        canopyL.HideInView(ViewMode::Top);

        SceneObject& canopyR = AddBox(res, "Canopy right", glm::vec3(12.5f, 0.1f, 20.5f),
               glm::vec3(5.8f, 7.55f, 0.0f), "assets/textures/bigtop/tent_roof.jpg", 5.0f);
        canopyR.transform.rotationDeg.z = -16.0f;
        canopyR.HideInView(ViewMode::Top);

        SceneObject& canopyF = AddBox(res, "Canopy front", glm::vec3(24.0f, 0.1f, 10.5f),
               glm::vec3(0.0f, 7.45f, 4.8f), "assets/textures/bigtop/tent_roof.jpg", 5.0f);
        canopyF.transform.rotationDeg.x = -14.0f;
        canopyF.HideInView(ViewMode::Top);

        SceneObject& canopyB = AddBox(res, "Canopy back", glm::vec3(24.0f, 0.1f, 10.5f),
               glm::vec3(0.0f, 7.45f, -4.8f), "assets/textures/bigtop/tent_roof.jpg", 5.0f);
        canopyB.transform.rotationDeg.x = 14.0f;
        canopyB.HideInView(ViewMode::Top);
    }

    // Hanging valances along the upper walls (tent skirt / fringe).
    AddBox(res, "Valance -Z", glm::vec3(23.5f, 1.5f, 0.08f), glm::vec3(0.0f, 7.75f, -9.85f),
           "assets/textures/bigtop/tent_valance.jpg", 0.0f);
    AddBox(res, "Valance +Z", glm::vec3(23.5f, 1.5f, 0.08f), glm::vec3(0.0f, 7.75f, 9.85f),
           "assets/textures/bigtop/tent_valance.jpg", 0.0f);
    AddBox(res, "Valance -X", glm::vec3(0.08f, 1.5f, 19.5f), glm::vec3(-11.85f, 7.75f, 0.0f),
           "assets/textures/bigtop/tent_valance.jpg", 0.0f);
    AddBox(res, "Valance +X", glm::vec3(0.08f, 1.5f, 19.5f), glm::vec3(11.85f, 7.75f, 0.0f),
           "assets/textures/bigtop/tent_valance.jpg", 0.0f);

    // Corner + mid support poles (candy-cane feel via stripe texture).
    const float poleH = 8.6f;
    const float poleY = poleH * 0.5f;
    AddBox(res, "Pole FL", glm::vec3(0.28f, poleH, 0.28f), glm::vec3(-10.5f, poleY, 8.5f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);
    AddBox(res, "Pole FR", glm::vec3(0.28f, poleH, 0.28f), glm::vec3(10.5f, poleY, 8.5f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);
    AddBox(res, "Pole BL", glm::vec3(0.28f, poleH, 0.28f), glm::vec3(-10.5f, poleY, -8.5f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);
    AddBox(res, "Pole BR", glm::vec3(0.28f, poleH, 0.28f), glm::vec3(10.5f, poleY, -8.5f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);
    AddBox(res, "Pole mid L", glm::vec3(0.22f, poleH, 0.22f), glm::vec3(-10.6f, poleY, 0.0f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);
    AddBox(res, "Pole mid R", glm::vec3(0.22f, poleH, 0.22f), glm::vec3(10.6f, poleY, 0.0f),
           "assets/textures/bigtop/tent_stripes.jpg", 1.2f);

    // Horror posters / banners — spawn-readable and stage-flanking.
    // Base JPGs are V-flipped (CreateBox V=0 samples file-top with stbi flip off).
    // *_R.jpg variants add an H-flip for +X-wall into-room faces. +Z-wall flyer uses RotateY(180).
    AddBox(res, "Clown banner left", glm::vec3(0.02f, 2.7f, 1.8f), glm::vec3(-11.97f, 2.55f, 2.4f),
           "assets/textures/bigtop/poster_creepy_clown.jpg", 0.0f);
    AddBox(res, "Clown banner right", glm::vec3(0.02f, 2.7f, 1.8f), glm::vec3(11.97f, 2.55f, 2.4f),
           "assets/textures/bigtop/poster_last_show_R.jpg", 0.0f);
    AddBox(res, "Stage banner L", glm::vec3(1.7f, 2.3f, 0.02f), glm::vec3(-6.2f, 3.3f, -9.88f),
           "assets/textures/bigtop/poster_missing.jpg", 0.0f);
    AddBox(res, "Stage banner R", glm::vec3(1.7f, 2.3f, 0.02f), glm::vec3(6.2f, 3.3f, -9.88f),
           "assets/textures/bigtop/poster_faded_performer.jpg", 0.0f);
    AddBox(res, "Missing notice aisle", glm::vec3(1.35f, 1.85f, 0.02f), glm::vec3(-9.6f, 2.15f, -9.88f),
           "assets/textures/bigtop/poster_missing.jpg", 0.0f);
    AddBox(res, "Last Show banner mid L", glm::vec3(0.02f, 2.1f, 1.4f), glm::vec3(-11.97f, 2.3f, -4.2f),
           "assets/textures/bigtop/poster_last_show.jpg", 0.0f);
    AddBox(res, "Creepy ad mid R", glm::vec3(0.02f, 2.1f, 1.4f), glm::vec3(11.97f, 2.3f, -3.8f),
           "assets/textures/bigtop/poster_creepy_clown_R.jpg", 0.0f);
    SceneObject& spawnFlyer = AddBox(res, "Faded flyer near spawn", glm::vec3(1.1f, 1.5f, 0.02f),
           glm::vec3(8.8f, 1.9f, 9.88f), "assets/textures/bigtop/poster_faded_performer.jpg", 0.0f);
    spawnFlyer.RotateY(180.0f);

    // ---------------------------------------------------------------- stage focal set
    AddBox(res, "Stage platform", glm::vec3(8.4f, 0.48f, 3.8f), glm::vec3(0.0f, 0.24f, -8.05f),
           "assets/textures/bigtop/prop_wood.jpg", 1.6f);
    AddBox(res, "Stage step", glm::vec3(3.2f, 0.22f, 0.85f), glm::vec3(0.0f, 0.11f, -6.25f),
           "assets/textures/bigtop/prop_wood.jpg", 1.4f);
    AddBox(res, "Stage backdrop", glm::vec3(7.6f, 4.2f, 0.1f), glm::vec3(0.0f, 2.5f, -9.72f),
           "assets/textures/bigtop/tent_stripes.jpg", 2.8f);
    // Slim side legs — frame the proscenium without blocking ring/stage sightlines.
    AddBox(res, "Stage curtain L", glm::vec3(0.95f, 3.55f, 0.12f), glm::vec3(-4.85f, 2.15f, -9.52f),
           "assets/textures/bigtop/stage_curtain.jpg", 1.0f);
    AddBox(res, "Stage curtain R", glm::vec3(0.95f, 3.55f, 0.12f), glm::vec3(4.85f, 2.15f, -9.52f),
           "assets/textures/bigtop/stage_curtain.jpg", 1.0f);
    AddBox(res, "Stage skirt", glm::vec3(8.3f, 0.55f, 0.08f), glm::vec3(0.0f, 0.55f, -6.18f),
           "assets/textures/bigtop/tent_valance.jpg", 0.0f);
    AddBox(res, "Marquee board", glm::vec3(2.8f, 0.95f, 0.06f), glm::vec3(0.0f, 3.55f, -9.35f),
           "assets/textures/bigtop/marquee_sign.jpg", 0.0f);

    // Painted ring accent under/around the imported ring (stronger floor read).
    AddBox(res, "Ring paint", glm::vec3(11.0f, 0.02f, 11.0f), glm::vec3(0.0f, 0.015f, 0.0f),
           "assets/textures/bigtop/ring_paint.jpg", 0.0f);

    // Raised ring curb — overlapping segments so it reads as one ring, aisle open to spawn.
    {
        const float curbR = 5.0f;
        const int segments = 24;
        for (int i = 0; i < segments; ++i)
        {
            const float ang = (static_cast<float>(i) / segments) * static_cast<float>(M_PI) * 2.0f;
            const float x = curbR * std::cos(ang);
            const float z = curbR * std::sin(ang);
            // Keep the +Z aisle open for spawn approach.
            if (z > 4.25f && std::fabs(x) < 1.9f) continue;
            SceneObject& curb = AddBox(res, "Ring curb " + std::to_string(i),
                   glm::vec3(1.45f, 0.2f, 0.32f), glm::vec3(x, 0.1f, z),
                   "assets/textures/bigtop/prop_wood.jpg", 1.0f);
            curb.transform.rotationDeg.y = -ang * 180.0f / static_cast<float>(M_PI) + 90.0f;
        }
    }

    // Clown plinth — left ring edge (readable but not spawn-center dominant).
    AddBox(res, "Clown plinth", glm::vec3(1.25f, 0.38f, 1.25f), glm::vec3(-6.55f, 0.19f, 6.15f),
           "assets/textures/bigtop/prop_wood.jpg", 1.2f);
    AddBox(res, "Clown plinth rim", glm::vec3(1.4f, 0.07f, 1.4f), glm::vec3(-6.55f, 0.415f, 6.15f),
           "assets/textures/bigtop/prop_canvas.jpg", 0.0f);

    // String-light bulbs along two ceiling arcs (generated emissive boxes).
    {
        const float bulbY = 5.45f;
        int bulbId = 0;
        for (int ring = 0; ring < 2; ++ring)
        {
            const float radius = (ring == 0) ? 7.0f : 4.0f;
            const int count = (ring == 0) ? 12 : 8;
            for (int i = 0; i < count; ++i)
            {
                const float ang = (static_cast<float>(i) / count) * static_cast<float>(M_PI) * 2.0f
                                  + (ring * 0.2f);
                const float x = radius * std::cos(ang) * 0.95f;
                const float z = radius * std::sin(ang) * 0.7f - 0.5f;
                SceneObject& bulb = AddBox(res, "Bulb " + std::to_string(bulbId++),
                       glm::vec3(0.14f, 0.14f, 0.14f),
                       glm::vec3(x, bulbY + 0.1f * std::sin(ang * 2.0f), z),
                       "assets/textures/bigtop/marquee_sign.jpg", 0.0f);
                bulb.Glow(1.9f, 1.3f, 0.5f);
                bulb.HideInView(ViewMode::Top);
            }
        }
    }

    // Abandoned toys / damaged prop scraps along the edges (generated dressing).
    AddBox(res, "Broken toy crate", glm::vec3(0.7f, 0.35f, 0.55f), glm::vec3(-6.4f, 0.18f, 6.2f),
           "assets/textures/bigtop/prop_wood.jpg", 0.9f);
    AddBox(res, "Torn prop canvas", glm::vec3(0.9f, 0.08f, 0.55f), glm::vec3(6.8f, 0.04f, 5.5f),
           "assets/textures/bigtop/prop_canvas.jpg", 0.0f);
    AddBox(res, "Dropped mask prop", glm::vec3(0.35f, 0.28f, 0.22f), glm::vec3(-5.2f, 0.14f, 3.4f),
           "assets/textures/bigtop/clown_harlequin.jpg", 0.0f);
    AddBox(res, "Ring blood stain", glm::vec3(1.8f, 0.012f, 1.1f), glm::vec3(-1.6f, 0.018f, -1.2f),
           "assets/textures/bigtop/stage_curtain.jpg", 0.0f);

    const unsigned int woodTex = res.GetTexture("assets/textures/bigtop/prop_wood.jpg");

    // ---------------------------------------------------------------- set dressing
    // Spawn (0,0,8.5) facing -Z. Keep centre aisle + ring interior clear.
    AddObject("Circus ring", res.GetModel("assets/models/bigtop/circus_ring/circus_ring.glb"))
        .At(0.0f, 0.02f, 0.0f).FitInside(glm::vec3(9.8f, 0.28f, 9.8f));
    AddObject("Drum pedestal", res.GetModel("assets/models/bigtop/drum_pedestal/drum_pedestal.glb"))
        .At(3.55f, 0.0f, 2.35f).RotateY(-40.0f).FitInside(glm::vec3(1.15f, 0.8f, 1.15f)).Solid(0.58f);
    AddObject("Crate stack", res.GetModel("assets/models/bigtop/crate_stack/crate_stack.glb"))
        .At(-8.0f, 0.0f, -6.4f).RotateY(18.0f).FitToHeight(1.65f).Solid(0.95f).UseTexture(woodTex);
    AddObject("Hay bales", res.GetModel("assets/models/bigtop/hay_bales/hay_bales.glb"))
        .At(2.85f, 0.0f, 6.95f).RotateY(-18.0f).FitInside(glm::vec3(2.05f, 1.15f, 1.35f)).Solid(0.9f);
    AddObject("Ticket booth", res.GetModel("assets/models/bigtop/ticket_booth/ticket_booth.glb"))
        .At(5.85f, 0.0f, 4.45f).RotateY(-72.0f).FitToHeight(2.4f).Solid(1.05f).UseTexture(woodTex);
    AddObject("Balloons", res.GetModel("assets/models/bigtop/balloons/balloons.glb"))
        .At(4.35f, 0.0f, -6.55f).FitToHeight(3.15f);
    AddObject("String lights", res.GetModel("assets/models/bigtop/string_lights/string_lights.glb"))
        .At(0.0f, 5.25f, -0.6f).FitInside(glm::vec3(17.5f, 1.6f, 13.5f)).Glow(1.55f, 0.85f, 0.45f);

    // Horror props (unique paths; keep aisle clear).
    AddObject("Cymbal monkey", res.GetModel("assets/models/bigtop/cymbal_monkey/cymbal_monkey.glb"))
        .At(6.35f, 0.0f, 2.15f).RotateY(-110.0f).FitToHeight(0.55f);
    AddObject("Creepy puppet", res.GetModel("assets/models/bigtop/creepy_puppet/creepy_puppet.glb"))
        .At(-8.35f, 0.0f, 4.1f).RotateY(25.0f).FitToHeight(1.15f).Solid(0.4f);

    // ---------------------------------------------------------------- interactive models (original 4 + scare prop)
    {   // 1) The stage lights: they stutter like dying bulbs, everything goes black... then
        //    they SLAM on blood red, and a giant clown face is on the backdrop that wasn't
        //    there a second ago. The red light pulses like a heartbeat until you look away.
        SceneObject& stage = AddObject("Stage", res.GetModel("assets/models/bigtop/circus_stage/circus_stage.glb"));
        stage.At(0.0f, 0.48f, -8.0f).FitInside(glm::vec3(7.4f, 4.6f, 2.7f)).Solid(2.7f);

        const float stutter = 1.4f;   // seconds of dying-bulb flicker
        const float blackout = 0.5f;  // seconds of total darkness
        const glm::vec4 warmOn(1.9f, 1.5f, 0.9f, 1.0f);
        const glm::vec4 bloodRed(2.2f, 0.25f, 0.2f, 1.0f);
        auto flicker = [&]() {
            return std::unique_ptr<Animation>(new FlickerAnimation(warmOn, bloodRed, stutter, blackout));
        };

        // The face: hidden just BEHIND the backdrop panel, it bursts through at the red slam.
        SceneObject& face = AddBox(res, "Stage scare face", glm::vec3(3.4f, 3.4f, 0.01f),
                                   glm::vec3(0.0f, 2.25f, -9.80f), "assets/textures/backstage/scare_face.png", 0.0f);
        face.tint = glm::vec4(1.0f, 0.4f, 0.35f, 1.0f);  // already stained red
        face.Glow(0.7f, 0.7f, 0.7f);

        InteractableSettings s;
        s.prompt = "Press E to switch on the stage lights";
        s.triggerDistance = 6.0f;
        s.triggerAngleDeg = 25.0f;
        s.camera.distance = 8.0f;
        s.camera.yawDeg = 0.0f;
        s.camera.pitchDeg = 8.0f;
        s.camera.fovDeg = 50.0f;
        s.duration = stutter + blackout + 2.4f;  // ~4.3 s: long enough to stare at the face
        s.sound = "assets/sounds/marquee_buzz.wav";
        Interactable* lights = stage.MakeInteractable(s, flicker());

        // Every lit piece of the stage flickers in sync with the stage model.
        for (const char* piece : { "Stage backdrop", "Stage curtain L", "Stage curtain R",
                                   "Stage skirt", "Marquee board" })
            if (SceneObject* obj = FindObject(piece))
                lights->AddLinked(*obj, flicker());
        // At the slam: the face jumps 0.18 m forward, through the backdrop, in 0.04 s.
        lights->AddLinked(face, std::unique_ptr<Animation>(new DelayedAnimation(stutter + blackout,
            std::unique_ptr<Animation>(new PopAnimation(glm::vec3(0.0f, 0.0f, 0.18f), 1.0f, 0.04f)))));
    }
    {   // 2) Clown statue: it stares at you... then its head SNAPS to a broken-neck angle
        //    and its eyes flare blood red, with a laugh.
        // The model is one solid piece, so we cut it at the neck (SplitByHeight) and draw
        // it as two objects from the same file: the body (head hidden) + the head (+ hat).
        Model* statueModel = res.GetModel("assets/models/bigtop/clown_statue/clown_statue.glb");
        const float neckY = 1.31f;  // model units: arms end at 1.30, the head starts above
        statueModel->SplitByHeight(neckY, "head");

        SceneObject& clown = AddObject("Clown statue", statueModel);
        clown.At(-6.55f, 0.42f, 6.15f).RotateY(135.0f).FitToHeight(2.1f).Solid(0.85f)
            .Glow(0.1f, 0.02f, 0.02f);
        clown.tint = glm::vec4(1.25f, 0.72f, 0.68f, 1.0f);
        clown.hidePart = "head";

        // The head: same placement as the body, only the head part, pivoting at the neck.
        SceneObject& head = AddObject("Clown statue head", statueModel);
        head.transform = clown.transform;
        head.modelOffset = clown.modelOffset;
        head.tint = clown.tint;
        head.emissive = clown.emissive;
        head.onlyPart = "head";
        head.countsAsImportedModel = false;  // same file as the body
        head.followHorrorOf = &clown;        // turns with the body in horror mode
        head.pivot = clown.ModelToObjectSpace(glm::vec3(0.0f, neckY, 0.0f));

        // Two glowing red eyes, hidden just inside the head (behind the painted eyes),
        // moving with the head: same transform + pivot, eye position given as modelOffset.
        auto makeEye = [&](const char* name, float x) -> SceneObject& {
            // A small round glowing disc (red glow image with a see-through background).
            SceneObject& eye = AddBox(res, name, glm::vec3(0.045f, 0.045f, 0.003f), clown.transform.position,
                                      "assets/textures/bigtop/red_eye_glow.png", 0.0f);
            eye.transform.rotationDeg = clown.transform.rotationDeg;
            eye.modelOffset = clown.ModelToObjectSpace(glm::vec3(x, 1.465f, 0.085f));  // just under the painted eye
            eye.pivot = head.pivot;
            eye.Glow(2.5f, 2.5f, 2.5f);                      // glows in the dark
            eye.followHorrorOf = &clown;
            return eye;
        };
        SceneObject& eyeL = makeEye("Clown eye left", -0.045f);
        SceneObject& eyeR = makeEye("Clown eye right", 0.045f);

        InteractableSettings s;
        s.prompt = "Press E to look closer at the clown";
        s.triggerDistance = 2.6f;
        s.triggerAngleDeg = 35.0f;
        s.camera.distance = 1.7f;                            // close on the face
        s.camera.yawDeg = 140.0f;                            // in front of it
        s.camera.pitchDeg = 4.0f;
        s.camera.fovDeg = 40.0f;
        s.camera.targetOffset = glm::vec3(0.0f, 0.55f, 0.0f);  // look at the head, not the belly
        s.duration = 3.2f;
        s.cameraMoveTime = 0.45f;
        s.sound = "assets/sounds/clown_scare_laugh.wav";
        Interactable* scare = clown.MakeInteractable(s, nullptr);  // the body stays still

        // A calm beat (0.6 s), then everything at once: the head snaps in 0.12 s to a crooked
        // tilt (mostly sideways, a little twist and nod) and the eyes pop out glowing.
        const float snapDelay = 0.6f;
        const glm::vec3 snapAxis(0.25f, 0.35f, 1.0f);
        auto snap = [&]() {
            return std::unique_ptr<Animation>(new DelayedAnimation(snapDelay,
                std::unique_ptr<Animation>(new HingeAnimation(-42.0f, 0.12f, snapAxis))));
        };
        const float yaw = glm::radians(clown.transform.rotationDeg.y);
        const glm::vec3 forward(std::sin(yaw), 0.0f, std::cos(yaw));
        auto eyeAnim = [&]() {
            std::unique_ptr<CompositeAnimation> c(new CompositeAnimation());
            c->Add(snap())  // turn with the head
              .Add(std::unique_ptr<Animation>(new DelayedAnimation(snapDelay,
                  std::unique_ptr<Animation>(new PopAnimation(forward * 0.04f, 1.6f, 0.1f)))));
            return c;
        };
        scare->AddLinked(head, snap());
        scare->AddLinked(eyeL, eyeAnim());
        scare->AddLinked(eyeR, eyeAnim());
    }
    {   // 3) Circus ball: rolls across the ring (Translate + Rotate)
        SceneObject& ball = AddObject("Circus ball", res.GetModel("assets/models/bigtop/circus_ball/circus_ball.glb"));
        ball.At(2.35f, 0.0f, 2.55f).FitToHeight(0.55f).Solid(0.3f);
        ball.pivot = glm::vec3(0.0f, 0.275f, 0.0f);
        InteractableSettings s;
        s.prompt = "Press E to kick the ball";
        s.triggerDistance = 1.8f;
        s.triggerAngleDeg = 35.0f;
        s.camera.distance = 4.0f;
        s.camera.yawDeg = 0.0f;
        s.camera.pitchDeg = 20.0f;
        s.camera.targetOffset = glm::vec3(1.5f, 0.0f, 0.0f);
        s.duration = 3.0f;
        s.sound = "assets/sounds/ball_roll.wav";
        std::unique_ptr<CompositeAnimation> anim(new CompositeAnimation());
        anim->Add(std::unique_ptr<Animation>(new TranslateAnimation(glm::vec3(3.0f, 0.0f, 0.0f), 2.5f, false)))
             .Add(std::unique_ptr<Animation>(new RotateAnimation(glm::vec3(0.0f, 0.0f, -1.0f), 150.0f)));
        ball.MakeInteractable(s, std::move(anim));
    }
    {   // 4) Cage wagon: violent shake / rattle scare
        SceneObject& cage = AddObject("Cage wagon", res.GetModel("assets/models/bigtop/cage_wagon/cage_wagon.glb"));
        cage.At(-7.6f, 0.0f, -2.2f).RotateY(42.0f).FitInside(glm::vec3(4.4f, 2.85f, 2.2f)).Solid(1.65f).UseTexture(woodTex);
        InteractableSettings s;
        s.prompt = "Press E to check the cage";
        s.triggerDistance = 3.2f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 4.5f;
        s.camera.yawDeg = 55.0f;
        s.camera.pitchDeg = 10.0f;
        s.camera.fovDeg = 48.0f;
        s.duration = 2.8f;
        s.cameraMoveTime = 0.5f;
        s.sound = "assets/sounds/cage_violent_rattle.wav";
        // Larger / faster ping-pong = violent bars shake (whole-object approx).
        cage.MakeInteractable(s, std::unique_ptr<Animation>(
            new TranslateAnimation(glm::vec3(0.14f, 0.05f, 0.1f), 0.08f, true)));
    }
    {   // 5) Jack-in-the-box scare prop (NEW). E-configured; auto proximity is PLANNED for WP2.
        SceneObject& jack = AddObject("Jack-in-the-box", res.GetModel("assets/models/bigtop/jack_in_the_box/jack_in_the_box.glb"));
        jack.At(-4.6f, 0.0f, 3.35f).RotateY(55.0f).FitToHeight(0.85f).Solid(0.35f);
        InteractableSettings s;
        s.prompt = "Press E to wind the jack-in-the-box";
        s.triggerDistance = 2.0f;   // matches intended ~2 m approach radius
        s.triggerAngleDeg = 50.0f;  // wide so approach from aisle works
        s.camera.distance = 1.8f;
        s.camera.yawDeg = 40.0f;
        s.camera.pitchDeg = 18.0f;
        s.camera.fovDeg = 40.0f;
        s.duration = 2.4f;
        s.cameraMoveTime = 0.35f;
        s.sound = "assets/sounds/jack_in_box_sting.wav";
        // Burst upward + flash (lid-open multi-mesh not supported — whole-object Translate).
        std::unique_ptr<CompositeAnimation> anim(new CompositeAnimation());
        anim->Add(std::unique_ptr<Animation>(new TranslateAnimation(glm::vec3(0.0f, 0.95f, 0.0f), 0.55f, false)))
             .Add(std::unique_ptr<Animation>(new ColorAnimation(glm::vec4(1.0f), glm::vec4(1.9f, 0.35f, 0.25f, 1.0f), 1.5f, false)));
        jack.MakeInteractable(s, std::move(anim));
    }

    // ---------------------------------------------------------------- lights (hard cap: 4 point, 2 spot)
    DirectionalLight& moon = m_lights.Directional();
    moon.direction = glm::vec3(-0.45f, -1.0f, -0.55f);  // slanted: clear lit side + shadow side
    moon.color = glm::vec3(0.28f, 0.32f, 0.55f);
    moon.intensity = 0.45f;   // clearly visible (spec), still cold and dim
    moon.ambient = 0.15f;

    // 1) Dim sickly canopy wash — deep shadows between props
    PointLight stringWash;
    stringWash.position = glm::vec3(0.0f, 6.2f, 0.2f);
    stringWash.color = glm::vec3(1.0f, 0.42f, 0.28f);
    stringWash.intensity = 0.55f;
    stringWash.linear = 0.045f;
    stringWash.quadratic = 0.008f;
    m_lights.AddPointLight(stringWash);

    // 2) Marquee / stage glow — blood-red key on the performance focal
    PointLight marquee;
    marquee.position = glm::vec3(0.0f, 3.4f, -6.4f);
    marquee.color = glm::vec3(1.0f, 0.28f, 0.18f);
    marquee.intensity = 2.55f;
    marquee.linear = 0.04f;
    marquee.quadratic = 0.007f;
    m_lights.AddPointLight(marquee);

    // 3) Clown key — cold rim + red fill so the face reads from spawn
    PointLight clownKey;
    clownKey.position = glm::vec3(-5.2f, 2.4f, 7.1f);
    clownKey.color = glm::vec3(1.0f, 0.4f, 0.3f);
    clownKey.intensity = 1.7f;
    clownKey.linear = 0.13f;
    clownKey.quadratic = 0.065f;
    m_lights.AddPointLight(clownKey);

    // 4) Soft ring pool — slight red cast, keeps path readable
    PointLight ringPool;
    ringPool.position = glm::vec3(0.15f, 5.2f, 0.1f);
    ringPool.color = glm::vec3(1.0f, 0.48f, 0.32f);
    ringPool.intensity = 0.8f;
    ringPool.linear = 0.055f;
    ringPool.quadratic = 0.012f;
    m_lights.AddPointLight(ringPool);

    // Spot 1: harsh red follow-spot on the stage
    SpotLight stageSpot;
    stageSpot.position = glm::vec3(-3.8f, 7.4f, 0.2f);
    stageSpot.direction = glm::vec3(0.0f, 2.4f, -8.0f) - stageSpot.position;
    stageSpot.color = glm::vec3(1.0f, 0.08f, 0.12f);
    stageSpot.intensity = 6.2f;
    stageSpot.cutOffDeg = 8.5f;
    stageSpot.outerCutOffDeg = 14.0f;
    stageSpot.linear = 0.016f;
    stageSpot.quadratic = 0.0012f;
    m_lights.AddSpotLight(stageSpot);

    // Spot 2: player flashlight (must stay within the 2-spot cap)
    SpotLight flashlight;
    flashlight.attachToPlayer = true;
    flashlight.intensity = 2.0f;
    m_lights.AddSpotLight(flashlight);

    m_lights.CaptureBaseState();  // keep last
}

void BigTopScene::Update(float dt, float timeSeconds)
{
    (void)dt;

    // Ambient life: drifting balloons + uneasy toy fidget (non-interactable).
    if (SceneObject* balloons = FindObject("Balloons"))
    {
        balloons->interactionAnim.offset.y = 0.07f * std::sin(timeSeconds * 1.4f);
        balloons->interactionAnim.rotationDeg.y = 6.0f * std::sin(timeSeconds * 0.55f);
    }
    if (SceneObject* monkey = FindObject("Cymbal monkey"))
        monkey->interactionAnim.rotationDeg.y = 4.0f * std::sin(timeSeconds * 2.2f);
    if (SceneObject* jack = FindObject("Jack-in-the-box"))
        jack->interactionAnim.offset.y = 0.015f * std::sin(timeSeconds * 5.5f);

    // Uneasy bulb flicker — irregular enough to feel haunted.
    const float flicker = 0.78f + 0.22f * std::sin(timeSeconds * 7.3f) * std::sin(timeSeconds * 2.1f);
    for (auto& obj : Objects())
    {
        if (obj->name.rfind("Bulb ", 0) == 0)
            obj->emissive = glm::vec3(1.5f, 0.7f, 0.35f) * flicker;
    }
    if (SceneObject* lights = FindObject("String lights"))
    {
        lights->emissive = glm::vec3(1.55f, 0.85f, 0.45f) * (0.82f + 0.18f * std::sin(timeSeconds * 3.4f));
        lights->interactionAnim.offset.y = 0.04f * std::sin(timeSeconds * 1.1f);
    }

    Scene::Update(dt, timeSeconds);
}

void BigTopScene::OnEnter()
{
    Scene::OnEnter();
}
