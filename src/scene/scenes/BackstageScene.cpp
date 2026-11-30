#include "scene/scenes/BackstageScene.h"

#include "core/ResourceManager.h"
#include "interaction/Animation.h"
#include "interaction/Interactable.h"

#include <cmath>
#include <memory>
#include <string>

// =====================================================================
//  SCENE 2 - BACKSTAGE  (concept: the dressing-room image)
//
//  The clowns' dressing room: a cracked vanity mirror ringed with bulbs,
//  a make-up table, a mannequin in a ruffled clown costume, a rack of
//  costumes, a knife-throwing wheel, a jester doll sitting on a striped
//  trunk, a caged pendant lamp over a star rug. Peeling striped walls.
//
//  Layout: the room spans x -4..4, z -8..8. The player enters at z = +6.8
//  and looks down the room (-Z). Left wall = x -4, right wall = x +4.
//
//  Light budget (engine hard caps): <= 4 point lights, <= 2 spot lights.
// =====================================================================

void BackstageScene::Load(ResourceManager& res)
{
    m_name = "Backstage";
    m_bounds = Bounds::FromSize(8.0f, 16.0f, 3.2f);   // long narrow room, low ceiling
    m_spawnPosition = glm::vec3(0.0f, 0.0f, 6.8f);
    m_spawnYawDeg = -90.0f;                           // facing down the room (-Z)
    m_fogColor = glm::vec3(0.025f, 0.012f, 0.014f);   // stale blood-dust air
    m_fogDensity = 0.078f;
    m_musicPath = "assets/sounds/backstage_ambience.mp3";

    // ---------------------------------------------------------------- the room
    AddGround(res, "assets/textures/backstage/wood_planks.jpg", 2.4f);
    {
        const Bounds& b = m_bounds;
        const glm::vec3 size = b.Size();
        const glm::vec3 c = b.Center();
        const float h = b.height;
        const float t = 0.2f;
        const float wallTile = 1.6f;
        AddBox(res, "Wall -Z", glm::vec3(size.x + 2 * t, h, t), glm::vec3(c.x, h * 0.5f, b.min.y - t * 0.5f),
               "assets/textures/backstage/striped_wallpaper_peeling.jpg", wallTile);
        SceneObject& front = AddBox(res, "Wall +Z", glm::vec3(size.x + 2 * t, h, t),
               glm::vec3(c.x, h * 0.5f, b.max.y + t * 0.5f),
               "assets/textures/backstage/striped_wallpaper_peeling.jpg", wallTile);
        AddBox(res, "Wall -X", glm::vec3(t, h, size.z), glm::vec3(b.min.x - t * 0.5f, h * 0.5f, c.z),
               "assets/textures/backstage/striped_wallpaper_peeling.jpg", wallTile);
        SceneObject& right = AddBox(res, "Wall +X", glm::vec3(t, h, size.z),
               glm::vec3(b.max.x + t * 0.5f, h * 0.5f, c.z),
               "assets/textures/backstage/striped_wallpaper_peeling.jpg", wallTile);
        SceneObject& ceil = AddBox(res, "Ceiling", glm::vec3(size.x + 2 * t, t, size.z + 2 * t),
               glm::vec3(c.x, h + t * 0.5f, c.z), "assets/textures/backstage/dirty_ceiling.jpg", 3.5f);
        ceil.HideInView(ViewMode::Top);
        front.HideInView(ViewMode::Front);
        right.HideInView(ViewMode::Side);
    }

    // Baseboards + slim ceiling joists — keep overhead mass from dominating spawn FOV.
    AddBox(res, "Baseboard L", glm::vec3(0.08f, 0.18f, 15.6f), glm::vec3(-3.92f, 0.09f, 0.0f),
           "assets/textures/backstage/prop_wood.jpg", 1.4f);
    AddBox(res, "Baseboard R", glm::vec3(0.08f, 0.18f, 15.6f), glm::vec3(3.92f, 0.09f, 0.0f),
           "assets/textures/backstage/prop_wood.jpg", 1.4f);
    // Flush joists at the ceiling plane — readable structure without eating spawn FOV.
    AddBox(res, "Beam near", glm::vec3(7.8f, 0.05f, 0.1f), glm::vec3(0.0f, 3.16f, 2.4f),
           "assets/textures/backstage/prop_wood.jpg", 1.5f);
    AddBox(res, "Beam mid", glm::vec3(7.8f, 0.05f, 0.1f), glm::vec3(0.0f, 3.16f, -1.0f),
           "assets/textures/backstage/prop_wood.jpg", 1.5f);
    AddBox(res, "Beam far", glm::vec3(7.8f, 0.05f, 0.1f), glm::vec3(0.0f, 3.16f, -4.4f),
           "assets/textures/backstage/prop_wood.jpg", 1.5f);

    // Back wall: heavy curtain + side legs for depth.
    AddBox(res, "Back curtain", glm::vec3(7.2f, 3.15f, 0.1f), glm::vec3(0.0f, 1.55f, -7.95f),
           "assets/textures/backstage/red_curtain.jpg", 1.0f);
    AddBox(res, "Curtain leg L", glm::vec3(0.85f, 3.15f, 0.12f), glm::vec3(-3.35f, 1.55f, -7.7f),
           "assets/textures/backstage/red_curtain.jpg", 1.0f);
    AddBox(res, "Curtain leg R", glm::vec3(0.85f, 3.15f, 0.12f), glm::vec3(3.35f, 1.55f, -7.7f),
           "assets/textures/backstage/red_curtain.jpg", 1.0f);

    // Creepy posters / notices — corridor storytelling without blocking the aisle.
    // Base JPGs are V-flipped for CreateBox UVs; *_R.jpg adds H-flip for +X-wall faces.
    AddBox(res, "Circus poster", glm::vec3(0.02f, 1.2f, 0.9f), glm::vec3(3.97f, 1.9f, -1.5f),
           "assets/textures/backstage/circus_poster_R.jpg", 0.0f);
    AddBox(res, "Poster left far", glm::vec3(0.02f, 1.05f, 0.75f), glm::vec3(-3.97f, 1.95f, -5.0f),
           "assets/textures/backstage/poster_dont_look.jpg", 0.0f);
    AddBox(res, "Poster right near", glm::vec3(0.02f, 0.95f, 0.7f), glm::vec3(3.97f, 1.75f, 3.7f),
           "assets/textures/backstage/poster_casting_R.jpg", 0.0f);
    AddBox(res, "Casting notice vanity", glm::vec3(0.02f, 0.85f, 0.6f), glm::vec3(-3.97f, 2.05f, 5.1f),
           "assets/textures/backstage/poster_casting.jpg", 0.0f);
    AddBox(res, "Dont look notice mid", glm::vec3(0.02f, 0.9f, 0.65f), glm::vec3(3.97f, 2.0f, -4.4f),
           "assets/textures/backstage/poster_dont_look_R.jpg", 0.0f);
    AddBox(res, "Missing flyer back L", glm::vec3(0.02f, 0.8f, 0.55f), glm::vec3(-3.97f, 1.7f, -6.8f),
           "assets/textures/backstage/circus_poster.jpg", 0.0f);

    // Atmosphere dressing (generated): high thin pennants + fabric scraps — not imported models.
    AddBox(res, "Bunting", glm::vec3(7.6f, 0.11f, 0.03f), glm::vec3(0.0f, 3.1f, -1.2f),
           "assets/textures/backstage/bunting.jpg", 0.0f);
    AddBox(res, "Bunting far", glm::vec3(7.2f, 0.11f, 0.03f), glm::vec3(0.0f, 3.1f, -5.0f),
           "assets/textures/backstage/bunting.jpg", 0.0f);
    AddBox(res, "Wall scrap L", glm::vec3(0.04f, 0.75f, 0.5f), glm::vec3(-3.97f, 1.9f, -3.6f),
           "assets/textures/backstage/red_curtain.jpg", 0.8f);
    AddBox(res, "Wall scrap R", glm::vec3(0.04f, 0.65f, 0.4f), glm::vec3(3.97f, 2.0f, 1.6f),
           "assets/textures/backstage/vanity_cloth.jpg", 0.0f);

    // Side floor runners + debris clusters (keep centre aisle clear).
    AddBox(res, "Runner L", glm::vec3(0.85f, 0.02f, 5.5f), glm::vec3(-2.85f, 0.012f, 1.2f),
           "assets/textures/backstage/vanity_cloth.jpg", 0.0f);
    AddBox(res, "Runner R", glm::vec3(0.75f, 0.02f, 4.2f), glm::vec3(2.7f, 0.012f, -0.8f),
           "assets/textures/backstage/vanity_cloth.jpg", 0.0f);
    AddBox(res, "Floor debris L", glm::vec3(0.65f, 0.09f, 0.4f), glm::vec3(-2.55f, 0.045f, -5.3f),
           "assets/textures/backstage/prop_wood.jpg", 0.6f);
    AddBox(res, "Floor debris R", glm::vec3(0.45f, 0.07f, 0.55f), glm::vec3(2.55f, 0.035f, -5.0f),
           "assets/textures/backstage/prop_fabric.jpg", 0.6f);
    AddBox(res, "Floor crate scrap", glm::vec3(0.5f, 0.22f, 0.4f), glm::vec3(2.9f, 0.11f, 2.6f),
           "assets/textures/backstage/prop_wood.jpg", 0.8f);
    AddBox(res, "Floor crate scrap 2", glm::vec3(0.35f, 0.18f, 0.55f), glm::vec3(-2.9f, 0.09f, -2.8f),
           "assets/textures/backstage/prop_wood.jpg", 0.8f);
    AddBox(res, "Back prop stack", glm::vec3(0.7f, 0.45f, 0.55f), glm::vec3(-2.7f, 0.225f, -6.4f),
           "assets/textures/backstage/prop_wood.jpg", 0.9f);
    AddBox(res, "Back prop stack 2", glm::vec3(0.55f, 0.35f, 0.45f), glm::vec3(2.75f, 0.175f, -6.5f),
           "assets/textures/backstage/prop_wood.jpg", 0.9f);
    AddBox(res, "Side curtain mid L", glm::vec3(0.1f, 2.4f, 1.2f), glm::vec3(-3.9f, 1.3f, -6.2f),
           "assets/textures/backstage/red_curtain.jpg", 1.0f);
    AddBox(res, "Side curtain mid R", glm::vec3(0.1f, 2.4f, 1.2f), glm::vec3(3.9f, 1.3f, -6.2f),
           "assets/textures/backstage/red_curtain.jpg", 1.0f);

    // Vanity set dressing: raised platform + cloth; cursed-corner accents.
    AddBox(res, "Vanity platform", glm::vec3(2.2f, 0.08f, 1.6f), glm::vec3(-2.55f, 0.04f, 4.05f),
           "assets/textures/backstage/prop_wood.jpg", 1.2f);
    AddBox(res, "Vanity cloth", glm::vec3(1.75f, 0.02f, 0.9f), glm::vec3(-2.55f, 0.095f, 4.05f),
           "assets/textures/backstage/vanity_cloth.jpg", 0.0f);
    AddBox(res, "Mirror crack panel", glm::vec3(0.03f, 1.15f, 0.7f), glm::vec3(-3.88f, 1.55f, 4.05f),
           "assets/textures/backstage/poster_dont_look.jpg", 0.0f);
    AddBox(res, "Vanity stain", glm::vec3(0.55f, 0.015f, 0.4f), glm::vec3(-2.35f, 0.11f, 3.55f),
           "assets/textures/backstage/red_curtain.jpg", 0.0f);
    AddBox(res, "Doll head shelf scrap", glm::vec3(0.22f, 0.22f, 0.22f), glm::vec3(-3.55f, 1.55f, 3.15f),
           "assets/textures/backstage/prop_fabric.jpg", 0.0f);

    // Knife-wheel zone: chalk circle + low plinth — interesting without clutter.
    AddBox(res, "Wheel chalk", glm::vec3(2.0f, 0.015f, 2.0f), glm::vec3(2.85f, 0.01f, -1.85f),
           "assets/textures/backstage/chalk_circle.jpg", 0.0f);
    AddBox(res, "Wheel plinth", glm::vec3(0.85f, 0.1f, 0.55f), glm::vec3(3.05f, 0.05f, -1.85f),
           "assets/textures/backstage/prop_wood.jpg", 1.0f);

    // Fake vanity bulbs — sickly warm, some already "dead".
    for (int i = 0; i < 5; ++i)
    {
        const float y = 1.4f + i * 0.22f;
        SceneObject& bulb = AddBox(res, "Vanity bulb " + std::to_string(i),
               glm::vec3(0.07f, 0.07f, 0.07f), glm::vec3(-3.42f, y, 4.05f),
               "assets/textures/backstage/prop_fabric.jpg", 0.0f);
        if (i == 2)
            bulb.Glow(0.15f, 0.08f, 0.05f);  // burnt-out bulb
        else
            bulb.Glow(1.55f, 0.95f, 0.55f);
    }

    // Fluorescent tube prop on the right wall (visual only; light is the point light below).
    SceneObject& tube = AddBox(res, "Fluoro tube", glm::vec3(0.08f, 0.06f, 1.6f),
           glm::vec3(3.88f, 2.7f, -0.8f), "assets/textures/backstage/prop_fabric.jpg", 0.0f);
    tube.Glow(0.55f, 0.85f, 0.7f);

    const unsigned int woodTex = res.GetTexture("assets/textures/backstage/prop_wood.jpg");

    // ---------------------------------------------------------------- set dressing
    // Keep centre aisle open (spawn at z=+6.8 looking -Z).
    // Left: vanity corner — pulled slightly toward aisle for spawn readability
    AddObject("Make-up table", res.GetModel("assets/models/backstage/makeup_table/makeup_table.glb"))
        .At(-2.75f, 0.08f, 4.05f).RotateY(90.0f).FitInside(glm::vec3(1.5f, 0.95f, 0.68f)).Solid(0.55f);
    AddObject("Vanity chair", res.GetModel("assets/models/backstage/vanity_chair/vanity_chair.glb"))
        .At(-1.65f, 0.08f, 3.85f).RotateY(-100.0f).FitToHeight(0.98f).Solid(0.32f);
    AddObject("Clown mannequin", res.GetModel("assets/models/backstage/clown_mannequin/clown_mannequin.glb"))
        .At(-2.95f, 0.0f, 0.85f).RotateY(40.0f).FitToHeight(1.95f).Solid(0.4f);
    // Right: props storage — trunk/jester as spawn-right hero cluster
    AddObject("Striped trunk", res.GetModel("assets/models/backstage/striped_trunk/striped_trunk.glb"))
        .At(2.15f, 0.0f, 4.65f).RotateY(-95.0f).FitInside(glm::vec3(1.4f, 0.72f, 0.72f)).Solid(0.65f);
    AddObject("Prop shelf", res.GetModel("assets/models/backstage/prop_shelf/prop_shelf.glb"))
        .At(3.5f, 0.0f, 0.55f).RotateY(-90.0f).FitInside(glm::vec3(1.55f, 1.95f, 0.52f)).Solid(0.5f).UseTexture(woodTex);
    AddObject("Hula hoop", res.GetModel("assets/models/backstage/hula_hoop/hula_hoop.glb"))
        .At(2.55f, 0.0f, -0.85f).RotateY(15.0f).FitToHeight(1.08f);
    // Centre: rug under pendant — frames mid-room without blocking the aisle
    AddObject("Star rug", res.GetModel("assets/models/backstage/star_rug/star_rug.glb"))
        .At(0.1f, 0.0f, 1.0f).FitInside(glm::vec3(2.4f, 0.03f, 2.4f));
    AddObject("Pendant lamp", res.GetModel("assets/models/backstage/pendant_lamp/pendant_lamp.glb"))
        .At(0.1f, 2.35f, 1.0f).FitToHeight(0.52f).Glow(0.45f, 0.28f, 0.16f);

    // Horror set dressing — teddy/music non-interactable; wardrobe registered below.
    AddObject("Music box", res.GetModel("assets/models/backstage/music_box/music_box.glb"))
        .At(-2.55f, 0.1f, 3.35f).RotateY(20.0f).FitToHeight(0.28f);
    AddObject("Abandoned teddy", res.GetModel("assets/models/backstage/abandoned_teddy/abandoned_teddy.glb"))
        .At(3.15f, 0.0f, 2.85f).RotateY(-55.0f).FitToHeight(0.55f);

    // ---------------------------------------------------------------- interactive models (original 4 + wardrobe scare)
    {   // 1) Vanity mirror scare: violent red pulse + screech (face overlay PLANNED for WP2)
        SceneObject& mirror = AddObject("Vanity mirror", res.GetModel("assets/models/backstage/vanity_mirror/vanity_mirror.glb"));
        mirror.At(-3.15f, 1.0f, 4.05f).RotateY(90.0f).FitToHeight(1.35f);
        mirror.tint = glm::vec4(0.92f, 0.78f, 0.82f, 1.0f);
        InteractableSettings s;
        s.prompt = "Press E to look in the mirror";
        s.triggerDistance = 2.0f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 1.5f;
        s.camera.yawDeg = 90.0f;      // the mirror faces +X
        s.camera.pitchDeg = 4.0f;
        s.camera.fovDeg = 38.0f;
        s.duration = 2.6f;
        s.cameraMoveTime = 0.4f;
        s.sound = "assets/sounds/mirror_screech.wav";
        mirror.MakeInteractable(s, std::unique_ptr<Animation>(
            new ColorAnimation(glm::vec4(1.0f), glm::vec4(2.0f, 0.15f, 0.15f, 1.0f), 4.0f, true)));
    }
    {   // 2) Costume rack: slides aside to show what is behind it (Translate once)
        SceneObject& rack = AddObject("Costume rack", res.GetModel("assets/models/backstage/costume_rack/costume_rack.glb"));
        rack.At(-3.15f, 0.0f, -1.65f).RotateY(90.0f).FitInside(glm::vec3(1.8f, 1.95f, 0.55f)).Solid(0.55f);
        InteractableSettings s;
        s.prompt = "Press E to push the costumes aside";
        s.triggerDistance = 2.2f;
        s.triggerAngleDeg = 30.0f;
        s.camera.distance = 3.0f;
        s.camera.yawDeg = 90.0f;
        s.camera.pitchDeg = 10.0f;
        s.duration = 2.5f;
        s.sound = "assets/sounds/rack_slide.wav";
        // Slides toward -Z but stops short of the wardrobe at z=-4.55.
        rack.MakeInteractable(s, std::unique_ptr<Animation>(
            new TranslateAnimation(glm::vec3(0.0f, 0.0f, -0.9f), 1.2f, false)));
    }
    {   // 3) Knife-throwing wheel: spins (Rotate around its own centre)
        SceneObject& wheel = AddObject("Knife wheel", res.GetModel("assets/models/backstage/knife_wheel/knife_wheel.glb"));
        wheel.At(3.05f, 0.1f, -1.85f).RotateY(-90.0f).FitToHeight(1.85f).Solid(0.5f);
        wheel.pivot = glm::vec3(0.0f, 0.925f, 0.0f);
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
            new RotateAnimation(glm::vec3(0.0f, 0.0f, 1.0f), 240.0f)));
    }
    {   // 4) Jester doll scare: sudden swell + disturbing giggle
        SceneObject& jester = AddObject("Jester doll", res.GetModel("assets/models/backstage/jester_doll/jester_doll.glb"));
        jester.At(2.15f, 0.72f, 4.65f).RotateY(-130.0f).FitToHeight(1.05f);
        InteractableSettings s;
        s.prompt = "Press E to pick up the jester doll";
        s.triggerDistance = 1.8f;
        s.triggerAngleDeg = 35.0f;
        s.camera.distance = 1.25f;
        s.camera.yawDeg = -90.0f;
        s.camera.pitchDeg = 12.0f;
        s.camera.fovDeg = 36.0f;
        s.duration = 2.4f;
        s.cameraMoveTime = 0.35f;
        s.sound = "assets/sounds/jester_scare_giggle.wav";
        // Sharp scale jump (position lunge is PLANNED — Scale API has no offset field).
        jester.MakeInteractable(s, std::unique_ptr<Animation>(new ScaleAnimation(1.0f, 1.55f, 2.4f)));
    }
    {   // 5) Old wardrobe scare (NEW). E-configured slam/open; true door mesh hinge PLANNED.
        SceneObject& wardrobe = AddObject("Old wardrobe", res.GetModel("assets/models/backstage/old_wardrobe/old_wardrobe.glb"));
        wardrobe.At(-3.05f, 0.0f, -4.55f).RotateY(90.0f).FitInside(glm::vec3(1.35f, 2.15f, 0.85f)).Solid(0.7f);
        // Pivot near the left door edge (object-space) for HingeAnimation.
        wardrobe.pivot = glm::vec3(-0.55f, 1.0f, 0.0f);
        InteractableSettings s;
        s.prompt = "Press E to open the wardrobe";
        s.triggerDistance = 2.2f;
        s.triggerAngleDeg = 40.0f;
        s.camera.distance = 2.4f;
        s.camera.yawDeg = 90.0f;
        s.camera.pitchDeg = 6.0f;
        s.camera.fovDeg = 45.0f;
        s.duration = 2.2f;
        s.cameraMoveTime = 0.4f;
        s.sound = "assets/sounds/wardrobe_slam.wav";
        // Whole-object hinge approximates a door slam open (per-door meshes need WP2).
        wardrobe.MakeInteractable(s, std::unique_ptr<Animation>(
            new HingeAnimation(75.0f, 0.35f)));
    }

    // ---------------------------------------------------------------- lights (hard cap: 4 point, 2 spot)
    DirectionalLight& leak = m_lights.Directional();
    leak.direction = glm::vec3(0.15f, -1.0f, 0.1f);
    leak.color = glm::vec3(0.22f, 0.26f, 0.42f);
    leak.intensity = 0.06f;
    leak.ambient = 0.11f;

    // 1) Vanity bulbs — cursed warm key (spawn-left mirror corner)
    PointLight vanityBulbs;
    vanityBulbs.position = glm::vec3(-2.15f, 1.7f, 4.05f);
    vanityBulbs.color = glm::vec3(1.0f, 0.62f, 0.42f);
    vanityBulbs.intensity = 1.7f;
    vanityBulbs.linear = 0.13f;
    vanityBulbs.quadratic = 0.055f;
    m_lights.AddPointLight(vanityBulbs);

    // 2) Jester / trunk key — spawn-right hero cluster
    PointLight jesterFill;
    jesterFill.position = glm::vec3(1.7f, 1.4f, 4.55f);
    jesterFill.color = glm::vec3(1.0f, 0.58f, 0.4f);
    jesterFill.intensity = 1.55f;
    jesterFill.linear = 0.13f;
    jesterFill.quadratic = 0.06f;
    m_lights.AddPointLight(jesterFill);

    // 3) Sick fluorescent — shelf / hoop / knife-wheel / wardrobe gloom
    PointLight fluorescent;
    fluorescent.position = glm::vec3(2.85f, 2.4f, -2.0f);
    fluorescent.color = glm::vec3(0.55f, 0.9f, 0.72f);
    fluorescent.intensity = 1.15f;
    fluorescent.linear = 0.11f;
    fluorescent.quadratic = 0.048f;
    m_lights.AddPointLight(fluorescent);

    // 4) Mid corridor wash — mannequin / rack / wardrobe silhouette readable
    PointLight corridorLamp;
    corridorLamp.position = glm::vec3(-1.0f, 2.15f, -1.2f);
    corridorLamp.color = glm::vec3(1.0f, 0.45f, 0.32f);
    corridorLamp.intensity = 1.15f;
    corridorLamp.linear = 0.1f;
    corridorLamp.quadratic = 0.042f;
    m_lights.AddPointLight(corridorLamp);

    // Spot 1: pendant pool on the star rug — tight so corners stay dark
    SpotLight pendant;
    pendant.position = glm::vec3(0.1f, 2.65f, 1.0f);
    pendant.direction = glm::vec3(0.0f, -1.0f, 0.0f);
    pendant.color = glm::vec3(1.0f, 0.7f, 0.42f);
    pendant.intensity = 0.95f;
    pendant.cutOffDeg = 15.0f;
    pendant.outerCutOffDeg = 26.0f;
    pendant.linear = 0.11f;
    pendant.quadratic = 0.05f;
    m_lights.AddSpotLight(pendant);

    // Spot 2: player flashlight
    SpotLight flashlight;
    flashlight.attachToPlayer = true;
    flashlight.intensity = 2.0f;
    m_lights.AddSpotLight(flashlight);

    m_lights.CaptureBaseState();  // keep last
}

void BackstageScene::Update(float dt, float timeSeconds)
{
    (void)dt;

    if (SceneObject* lamp = FindObject("Pendant lamp"))
        lamp->emissive = glm::vec3(0.45f, 0.28f, 0.16f) * (0.85f + 0.15f * std::sin(timeSeconds * 2.2f));

    // Vanity bulbs pulse unevenly; one stays dead; fluoro flickers hard.
    const float vanityPulse = 0.75f + 0.25f * std::sin(timeSeconds * 4.1f) * std::sin(timeSeconds * 1.3f);
    for (auto& obj : Objects())
    {
        if (obj->name == "Vanity bulb 2")
            continue;  // burnt out
        if (obj->name.rfind("Vanity bulb ", 0) == 0)
            obj->emissive = glm::vec3(1.55f, 0.95f, 0.55f) * vanityPulse;
    }
    if (SceneObject* tube = FindObject("Fluoro tube"))
    {
        const float flicker = 0.55f + 0.45f * std::sin(timeSeconds * 19.0f) * std::sin(timeSeconds * 6.1f);
        tube->emissive = glm::vec3(0.5f, 0.85f, 0.65f) * flicker;
    }

    // Ambient life on non-interactables (safe: does not fight WP2 interaction anims).
    if (SceneObject* mannequin = FindObject("Clown mannequin"))
        mannequin->interactionAnim.rotationDeg.y = 5.0f * std::sin(timeSeconds * 0.35f);
    if (SceneObject* hoop = FindObject("Hula hoop"))
        hoop->interactionAnim.rotationDeg.z = 4.0f * std::sin(timeSeconds * 0.7f);
    if (SceneObject* teddy = FindObject("Abandoned teddy"))
        teddy->interactionAnim.rotationDeg.z = 2.5f * std::sin(timeSeconds * 0.9f);
    if (SceneObject* music = FindObject("Music box"))
        music->interactionAnim.rotationDeg.y = 8.0f * std::sin(timeSeconds * 0.55f);

    Scene::Update(dt, timeSeconds);
}

void BackstageScene::OnEnter()
{
    Scene::OnEnter();
}
