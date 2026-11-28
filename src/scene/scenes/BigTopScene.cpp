#include "scene/scenes/BigTopScene.h"

#include "core/ResourceManager.h"
#include "interaction/Animation.h"
#include "interaction/Interactable.h"

#include <memory>

// =====================================================================
//  SCENE 1 - THE BIG TOP  (concept: the circus-ring image)
//
//  An abandoned circus tent at night: striped canvas, sawdust and hay on
//  the floor, a stage with a bulb-lit marquee arch, an animal cage wagon,
//  a giant clown statue, red balloons, string lights.
//
//  TODO(WP4): get every model below (see "Asset list" in README.md) and
//  tune positions / sizes until the room looks like the concept image.
//  Rules: every model file used ONCE in the whole game (both scenes),
//  every model textured, >= 8 imported models per scene.
//  Lines marked (extra) are optional realism: drop them if no model is found.
//  Layout: the tent spans x -12..12, z -10..10. The player enters at z = +8.5
//  and looks toward the stage at z = -8 (-Z).
// =====================================================================

void BigTopScene::Load(ResourceManager& res)
{
    m_name = "The Big Top";
    m_bounds = Bounds::FromSize(24.0f, 20.0f, 9.0f);  // inside the tent: 24 m x 20 m, 9 m high
    m_spawnPosition = glm::vec3(0.0f, 0.0f, 8.5f);    // at the entrance
    m_spawnYawDeg = -90.0f;                           // facing the stage (-Z)
    m_fogColor = glm::vec3(0.06f, 0.02f, 0.025f);     // dusty red haze
    m_fogDensity = 0.035f;
    m_musicPath = "assets/sounds/bigtop_music_box.mp3";

    // ---------------------------------------------------------------- the tent
    // Generated room shell (does not count as an imported model).
    // TODO(WP4, optional): a real big-top tent model (cone roof, poles) can replace
    //   AddRoomShell. Keep m_bounds as the walkable area and hide the roof in the Top view.
    AddGround(res, "assets/textures/bigtop/sawdust_floor.jpg", 3.0f);
    AddRoomShell(res, "assets/textures/bigtop/tent_stripes.jpg", "assets/textures/bigtop/tent_roof.jpg");

    // Cheap wall decoration: textured thin boxes (generated, free to repeat).
    AddBox(res, "Clown banner left", glm::vec3(0.02f, 2.0f, 1.3f), glm::vec3(-11.97f, 4.5f, -1.5f),
           "assets/textures/bigtop/clown_banner.jpg", 0.0f);
    AddBox(res, "Clown banner right", glm::vec3(0.02f, 2.0f, 1.3f), glm::vec3(11.97f, 4.5f, 1.5f),
           "assets/textures/bigtop/clown_banner_2.jpg", 0.0f);

    // ---------------------------------------------------------------- set dressing
    // .At(x, y, z) = feet position, .RotateY(deg), .FitToHeight / .FitInside = size in metres,
    // .Solid(r) = the player can't walk through it, .Glow(r, g, b) = self-lit (bulbs).
    AddObject("Circus ring", res.GetModel("assets/models/bigtop/circus_ring/circus_ring.glb"))
        .At(0.0f, 0.0f, 0.5f).FitInside(glm::vec3(10.0f, 0.4f, 10.0f));             // painted ring floor
    AddObject("Drum pedestal", res.GetModel("assets/models/bigtop/drum_pedestal/drum_pedestal.glb"))
        .At(8.5f, 0.0f, 5.0f).FitInside(glm::vec3(2.4f, 1.0f, 2.4f)).Solid(1.2f);  // star/triangle podium
    AddObject("Crate stack", res.GetModel("assets/models/bigtop/crate_stack/crate_stack.glb"))
        .At(-5.5f, 0.0f, -7.5f).RotateY(15.0f).FitToHeight(1.6f).Solid(0.9f);
    AddObject("Hay bales", res.GetModel("assets/models/bigtop/hay_bales/hay_bales.glb"))
        .At(10.5f, 0.0f, 8.0f).RotateY(-20.0f).FitInside(glm::vec3(2.0f, 1.0f, 1.2f)).Solid(0.9f);
    AddObject("Ticket booth", res.GetModel("assets/models/bigtop/ticket_booth/ticket_booth.glb"))  // (extra)
        .At(9.0f, 0.0f, -5.0f).RotateY(-35.0f).FitToHeight(2.4f).Solid(1.0f);
    AddObject("Balloons", res.GetModel("assets/models/bigtop/balloons/balloons.glb"))              // (extra)
        .At(6.0f, 0.0f, -6.5f).FitToHeight(3.2f);                                   // perfect for horror drifting
    AddObject("String lights", res.GetModel("assets/models/bigtop/string_lights/string_lights.glb")) // (extra)
        .At(0.0f, 6.0f, 0.0f).FitInside(glm::vec3(22.0f, 2.0f, 18.0f)).Glow(1.2f, 0.9f, 0.5f);

    // ---------------------------------------------------------------- 4 interactive models
    {   // 1) The stage: its marquee bulbs flash on (Color)
        SceneObject& stage = AddObject("Stage", res.GetModel("assets/models/bigtop/circus_stage/circus_stage.glb"));
        stage.At(0.0f, 0.0f, -8.0f).FitInside(glm::vec3(8.0f, 4.5f, 4.0f)).Solid(3.0f);
        InteractableSettings s;
        s.prompt = "Press E to switch on the stage lights";
        s.triggerDistance = 6.0f;
        s.triggerAngleDeg = 25.0f;
        s.camera.distance = 8.0f;
        s.camera.yawDeg = 0.0f;
        s.camera.pitchDeg = 8.0f;
        s.camera.fovDeg = 50.0f;
        s.duration = 3.5f;
        s.sound = "assets/sounds/marquee_buzz.wav";
        stage.MakeInteractable(s, std::unique_ptr<Animation>(
            new ColorAnimation(glm::vec4(1.0f), glm::vec4(1.9f, 1.5f, 0.9f, 1.0f), 2.0f, true)));
    }
    {   // 2) Clown statue: stands facing the canvas, slowly turns around to face you, eyes going red
        //    (Hinge = turn to an angle and hold, + Color)
        SceneObject& clown = AddObject("Clown statue", res.GetModel("assets/models/bigtop/clown_statue/clown_statue.glb"));
        clown.At(-8.5f, 0.0f, 5.5f).RotateY(-120.0f).FitToHeight(2.2f).Solid(0.9f);
        InteractableSettings s;
        s.prompt = "Press E to look closer at the clown";
        s.triggerDistance = 2.5f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 3.0f;
        s.camera.yawDeg = 60.0f;      // where its face ends up after turning
        s.camera.pitchDeg = 10.0f;
        s.duration = 4.0f;
        s.sound = "assets/sounds/clown_laugh.wav";
        std::unique_ptr<CompositeAnimation> anim(new CompositeAnimation());
        anim->Add(std::unique_ptr<Animation>(new HingeAnimation(180.0f, 2.0f)))
             .Add(std::unique_ptr<Animation>(new ColorAnimation(glm::vec4(1.0f), glm::vec4(1.6f, 0.35f, 0.35f, 1.0f), 0.5f, false)));
        clown.MakeInteractable(s, std::move(anim));
    }
    {   // 3) Circus ball: rolls across the ring (Translate + Rotate)
        SceneObject& ball = AddObject("Circus ball", res.GetModel("assets/models/bigtop/circus_ball/circus_ball.glb"));
        ball.At(-2.0f, 0.0f, 1.5f).FitToHeight(0.9f).Solid(0.45f);
        ball.pivot = glm::vec3(0.0f, 0.45f, 0.0f);  // spin around its centre
        InteractableSettings s;
        s.prompt = "Press E to kick the ball";
        s.triggerDistance = 1.8f;
        s.triggerAngleDeg = 35.0f;
        s.camera.distance = 4.0f;
        s.camera.yawDeg = 0.0f;
        s.camera.pitchDeg = 20.0f;
        s.camera.targetOffset = glm::vec3(1.5f, 0.0f, 0.0f);  // look at the middle of the roll
        s.duration = 3.0f;
        s.sound = "assets/sounds/ball_roll.wav";
        std::unique_ptr<CompositeAnimation> anim(new CompositeAnimation());
        anim->Add(std::unique_ptr<Animation>(new TranslateAnimation(glm::vec3(3.0f, 0.0f, 0.0f), 2.5f, false)))
             .Add(std::unique_ptr<Animation>(new RotateAnimation(glm::vec3(0.0f, 0.0f, -1.0f), 150.0f)));  // rolling toward +X
        ball.MakeInteractable(s, std::move(anim));
    }
    {   // 4) Cage wagon: something inside rattles the bars (fast tiny Translate)
        SceneObject& cage = AddObject("Cage wagon", res.GetModel("assets/models/bigtop/cage_wagon/cage_wagon.glb"));
        cage.At(-8.0f, 0.0f, -3.5f).RotateY(70.0f).FitInside(glm::vec3(4.5f, 3.0f, 2.2f)).Solid(1.8f);
        InteractableSettings s;
        s.prompt = "Press E to check the cage";
        s.triggerDistance = 3.2f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 5.0f;
        s.camera.yawDeg = 70.0f;      // in front of the wagon
        s.camera.pitchDeg = 12.0f;
        s.duration = 2.5f;
        s.sound = "assets/sounds/cage_rattle.wav";
        cage.MakeInteractable(s, std::unique_ptr<Animation>(
            new TranslateAnimation(glm::vec3(0.06f, 0.0f, 0.04f), 0.12f, true)));
    }

    // ---------------------------------------------------------------- lights (all 3 types)
    DirectionalLight& moon = m_lights.Directional();  // cold moonlight through holes in the canvas
    moon.direction = glm::vec3(-0.3f, -1.0f, -0.4f);
    moon.color = glm::vec3(0.45f, 0.5f, 0.75f);
    moon.intensity = 0.25f;
    moon.ambient = 0.3f;

    PointLight stringLeft;                            // warm string lights, left side
    stringLeft.position = glm::vec3(-7.0f, 6.5f, 0.0f);
    stringLeft.color = glm::vec3(1.0f, 0.7f, 0.4f);
    stringLeft.linear = 0.045f;                       // longer reach for the big tent
    stringLeft.quadratic = 0.0075f;
    m_lights.AddPointLight(stringLeft);

    PointLight stringRight = stringLeft;              // warm string lights, right side
    stringRight.position = glm::vec3(7.0f, 6.5f, 0.0f);
    m_lights.AddPointLight(stringRight);

    PointLight marquee;                               // glow of the stage's marquee bulbs
    marquee.position = glm::vec3(0.0f, 3.5f, -6.5f);
    marquee.color = glm::vec3(1.0f, 0.6f, 0.3f);
    marquee.intensity = 1.2f;
    m_lights.AddPointLight(marquee);

    SpotLight stageSpot;                              // red follow-spot on the stage (as in the concept)
    stageSpot.position = glm::vec3(-6.0f, 7.5f, 2.0f);
    stageSpot.direction = glm::vec3(0.0f, 1.5f, -8.0f) - stageSpot.position;
    stageSpot.color = glm::vec3(1.0f, 0.25f, 0.3f);
    stageSpot.intensity = 3.0f;
    stageSpot.cutOffDeg = 10.0f;
    stageSpot.outerCutOffDeg = 15.0f;
    stageSpot.linear = 0.022f;
    stageSpot.quadratic = 0.0019f;
    m_lights.AddSpotLight(stageSpot);

    SpotLight flashlight;                             // the player's flashlight (WP3 makes it follow)
    flashlight.attachToPlayer = true;
    flashlight.intensity = 2.0f;
    m_lights.AddSpotLight(flashlight);

    m_lights.CaptureBaseState();  // keep last
}

void BigTopScene::Update(float dt, float timeSeconds)
{
    // TODO(WP4, optional): ambient life that always runs here, e.g. the balloons
    //   bobbing gently: if (SceneObject* b = FindObject("Balloons"))
    //       b->interactionAnim.offset.y = 0.05f * std::sin(timeSeconds);
    //   (only for objects that are NOT interactable).
    Scene::Update(dt, timeSeconds);
}

void BigTopScene::OnEnter()
{
    Scene::OnEnter();
}
