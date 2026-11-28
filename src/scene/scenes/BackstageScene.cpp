#include "scene/scenes/BackstageScene.h"

#include "core/ResourceManager.h"
#include "interaction/Animation.h"
#include "interaction/Interactable.h"

#include <memory>

// =====================================================================
//  SCENE 2 - BACKSTAGE  (concept: the dressing-room image)
//
//  The clowns' dressing room: a cracked vanity mirror ringed with bulbs,
//  a make-up table, a mannequin in a ruffled clown costume, a rack of
//  costumes, a knife-throwing wheel, a jester doll sitting on a striped
//  trunk, a caged pendant lamp over a star rug. Peeling striped walls.
//
//  TODO(WP4): get every model below (see "Asset list" in README.md).
//  None of these files may also be used in the Big Top.
//  Lines marked (extra) are optional realism.
//  Layout: the room spans x -4..4, z -8..8. The player enters at z = +6.8
//  and looks down the room (-Z). Left wall = x -4, right wall = x +4.
// =====================================================================

void BackstageScene::Load(ResourceManager& res)
{
    m_name = "Backstage";
    m_bounds = Bounds::FromSize(8.0f, 16.0f, 3.2f);   // long narrow room, low ceiling
    m_spawnPosition = glm::vec3(0.0f, 0.0f, 6.8f);
    m_spawnYawDeg = -90.0f;                           // facing down the room (-Z)
    m_fogColor = glm::vec3(0.045f, 0.03f, 0.02f);     // warm, dusty brown
    m_fogDensity = 0.05f;
    m_musicPath = "assets/sounds/backstage_ambience.mp3";

    // ---------------------------------------------------------------- the room
    AddGround(res, "assets/textures/backstage/wood_planks.jpg", 1.5f);
    AddRoomShell(res, "assets/textures/backstage/striped_wallpaper_peeling.jpg",
                 "assets/textures/backstage/dirty_ceiling.jpg");
    AddBox(res, "Circus poster", glm::vec3(0.02f, 1.0f, 0.7f), glm::vec3(3.97f, 1.8f, -1.7f),
           "assets/textures/backstage/circus_poster.jpg", 0.0f);
    AddBox(res, "Back curtain", glm::vec3(5.0f, 3.0f, 0.05f), glm::vec3(0.0f, 1.5f, -7.95f),
           "assets/textures/backstage/red_curtain.jpg", 0.0f);

    // ---------------------------------------------------------------- set dressing
    // Left side: make-up corner
    AddObject("Make-up table", res.GetModel("assets/models/backstage/makeup_table/makeup_table.glb"))
        .At(-3.3f, 0.0f, 3.0f).RotateY(90.0f).FitInside(glm::vec3(1.6f, 0.85f, 0.6f)).Solid(0.6f);
    AddObject("Vanity chair", res.GetModel("assets/models/backstage/vanity_chair/vanity_chair.glb"))
        .At(-2.5f, 0.0f, 3.0f).RotateY(-90.0f).FitToHeight(1.0f).Solid(0.35f);
    AddObject("Clown mannequin", res.GetModel("assets/models/backstage/clown_mannequin/clown_mannequin.glb"))
        .At(-3.2f, 0.0f, 0.4f).RotateY(60.0f).FitToHeight(1.8f).Solid(0.4f);
    // Right side: props
    AddObject("Striped trunk", res.GetModel("assets/models/backstage/striped_trunk/striped_trunk.glb"))
        .At(3.3f, 0.0f, 3.5f).RotateY(-90.0f).FitInside(glm::vec3(1.4f, 0.75f, 0.7f)).Solid(0.7f);
    AddObject("Prop shelf", res.GetModel("assets/models/backstage/prop_shelf/prop_shelf.glb"))           // (extra)
        .At(3.55f, 0.0f, 0.2f).RotateY(-90.0f).FitInside(glm::vec3(1.6f, 2.0f, 0.5f)).Solid(0.5f);
    AddObject("Hula hoop", res.GetModel("assets/models/backstage/hula_hoop/hula_hoop.glb"))              // (extra)
        .At(1.6f, 0.0f, -1.6f).RotateY(30.0f).FitToHeight(0.9f);
    // Centre
    AddObject("Star rug", res.GetModel("assets/models/backstage/star_rug/star_rug.glb"))                 // (extra)
        .At(0.0f, 0.0f, 0.8f).FitInside(glm::vec3(3.0f, 0.03f, 3.0f));
    AddObject("Pendant lamp", res.GetModel("assets/models/backstage/pendant_lamp/pendant_lamp.glb"))     // (extra)
        .At(0.0f, 2.3f, 0.8f).FitToHeight(0.5f).Glow(1.0f, 0.8f, 0.5f);

    // ---------------------------------------------------------------- 4 interactive models
    {   // 1) Vanity mirror: the bulbs flicker and the glass glows red (Color)
        SceneObject& mirror = AddObject("Vanity mirror", res.GetModel("assets/models/backstage/vanity_mirror/vanity_mirror.glb"));
        mirror.At(-3.75f, 0.85f, 3.0f).RotateY(90.0f).FitToHeight(1.1f).Glow(0.6f, 0.45f, 0.25f);  // stands on the table
        InteractableSettings s;
        s.prompt = "Press E to look in the mirror";
        s.triggerDistance = 2.0f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 1.8f;
        s.camera.yawDeg = 90.0f;      // the mirror faces +X
        s.camera.pitchDeg = 5.0f;
        s.duration = 3.0f;
        s.sound = "assets/sounds/mirror_whisper.wav";
        mirror.MakeInteractable(s, std::unique_ptr<Animation>(
            new ColorAnimation(glm::vec4(1.0f), glm::vec4(1.8f, 0.45f, 0.45f, 1.0f), 3.0f, true)));
    }
    {   // 2) Costume rack: slides aside to show what is behind it (Translate once)
        SceneObject& rack = AddObject("Costume rack", res.GetModel("assets/models/backstage/costume_rack/costume_rack.glb"));
        rack.At(-3.1f, 0.0f, -2.0f).RotateY(90.0f).FitInside(glm::vec3(1.8f, 1.9f, 0.6f)).Solid(0.6f);
        InteractableSettings s;
        s.prompt = "Press E to push the costumes aside";
        s.triggerDistance = 2.2f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 3.0f;
        s.camera.yawDeg = 90.0f;
        s.camera.pitchDeg = 10.0f;
        s.duration = 2.5f;
        s.sound = "assets/sounds/rack_slide.wav";
        rack.MakeInteractable(s, std::unique_ptr<Animation>(
            new TranslateAnimation(glm::vec3(0.0f, 0.0f, -0.9f), 1.2f, false)));
    }
    {   // 3) Knife-throwing wheel: spins (Rotate around its own centre)
        SceneObject& wheel = AddObject("Knife wheel", res.GetModel("assets/models/backstage/knife_wheel/knife_wheel.glb"));
        wheel.At(3.6f, 0.0f, -3.5f).RotateY(-90.0f).FitToHeight(1.8f).Solid(0.5f);
        wheel.pivot = glm::vec3(0.0f, 0.9f, 0.0f);  // the hub (adjust to the real model)
        InteractableSettings s;
        s.prompt = "Press E to spin the wheel";
        s.triggerDistance = 2.2f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 2.6f;
        s.camera.yawDeg = -90.0f;     // the wheel faces -X
        s.camera.pitchDeg = 5.0f;
        s.duration = 3.0f;
        s.sound = "assets/sounds/wheel_spin.wav";
        wheel.MakeInteractable(s, std::unique_ptr<Animation>(
            new RotateAnimation(glm::vec3(0.0f, 0.0f, 1.0f), 240.0f)));  // local Z = the way it faces
    }
    {   // 4) Jester doll on the trunk: it "breathes" / swells (Scale)
        SceneObject& jester = AddObject("Jester doll", res.GetModel("assets/models/backstage/jester_doll/jester_doll.glb"));
        jester.At(3.3f, 0.75f, 3.5f).RotateY(-90.0f).FitToHeight(0.8f);  // sits on the trunk
        InteractableSettings s;
        s.prompt = "Press E to pick up the jester doll";
        s.triggerDistance = 1.8f;
        s.triggerAngleDeg = 35.0f;
        s.camera.distance = 1.4f;
        s.camera.yawDeg = -90.0f;
        s.camera.pitchDeg = 10.0f;
        s.camera.fovDeg = 40.0f;
        s.duration = 3.0f;
        s.sound = "assets/sounds/jester_giggle.wav";
        jester.MakeInteractable(s, std::unique_ptr<Animation>(new ScaleAnimation(1.0f, 1.25f, 1.2f)));
    }

    // ---------------------------------------------------------------- lights (all 3 types)
    DirectionalLight& leak = m_lights.Directional();  // faint cold light leaking through the cracked walls
    leak.direction = glm::vec3(0.2f, -1.0f, 0.3f);
    leak.color = glm::vec3(0.4f, 0.45f, 0.6f);
    leak.intensity = 0.12f;
    leak.ambient = 0.35f;

    PointLight vanityBulbs;                           // the bulbs around the mirror
    vanityBulbs.position = glm::vec3(-3.5f, 1.7f, 3.0f);
    vanityBulbs.color = glm::vec3(1.0f, 0.8f, 0.5f);
    vanityBulbs.intensity = 1.1f;
    vanityBulbs.linear = 0.14f;
    vanityBulbs.quadratic = 0.07f;
    m_lights.AddPointLight(vanityBulbs);

    PointLight fluorescent;                           // buzzing tube on the right wall (WP3: make it flicker)
    fluorescent.position = glm::vec3(3.6f, 2.7f, -1.0f);
    fluorescent.color = glm::vec3(0.75f, 1.0f, 0.85f);
    fluorescent.intensity = 0.8f;
    fluorescent.linear = 0.14f;
    fluorescent.quadratic = 0.07f;
    m_lights.AddPointLight(fluorescent);

    PointLight corridorLamp;                          // dim lamp at the far end of the room
    corridorLamp.position = glm::vec3(0.0f, 2.5f, -6.5f);
    corridorLamp.color = glm::vec3(1.0f, 0.7f, 0.4f);
    corridorLamp.intensity = 0.7f;
    m_lights.AddPointLight(corridorLamp);

    SpotLight pendant;                                // the caged pendant lamp: a pool of light on the rug
    pendant.position = glm::vec3(0.0f, 2.75f, 0.8f);
    pendant.direction = glm::vec3(0.0f, -1.0f, 0.0f);
    pendant.color = glm::vec3(1.0f, 0.85f, 0.6f);
    pendant.intensity = 1.8f;
    pendant.cutOffDeg = 25.0f;
    pendant.outerCutOffDeg = 40.0f;
    m_lights.AddSpotLight(pendant);

    SpotLight flashlight;
    flashlight.attachToPlayer = true;
    flashlight.intensity = 2.0f;
    m_lights.AddSpotLight(flashlight);

    m_lights.CaptureBaseState();  // keep last
}

void BackstageScene::Update(float dt, float timeSeconds)
{
    // TODO(WP4, optional): ambient life, e.g. the pendant lamp swinging slightly
    //   (rotationDeg.z on its interactionAnim, pivot at the top of the cord).
    Scene::Update(dt, timeSeconds);
}

void BackstageScene::OnEnter()
{
    Scene::OnEnter();
}
