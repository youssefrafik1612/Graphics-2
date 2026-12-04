#version 330 core
// =====================================================================
//  Phong lighting with 1 directional + up to 4 point + up to 2 spot lights
//  (same structs / functions as Lab 5 "multiple lights").
//  Uniform names are a contract with:
//    LightManager::Upload   (dirLight, pointLights[], spotLights[], counts)
//    Mesh::Draw             (material.diffuse / specular / baseColor)
//    SceneObject::Draw      (model, objectTint, emissive, highlight, material.shininess)
//    Renderer / HorrorEffect(view, projection, viewPos, fog*, horrorAmount, time)
//  Owner: WP3 (Lighting & Horror) - keep the names in sync with the C++ side.
// =====================================================================
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float     shininess;
    vec3      baseColor;   // used when the mesh has no diffuse texture (white texture bound)
};

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3  position;
    float constant;
    float linear;
    float quadratic;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
};

struct SpotLight {
    vec3  position;
    vec3  direction;
    float cutOff;        // cos(inner angle)
    float outerCutOff;   // cos(outer angle)
    float constant;
    float linear;
    float quadratic;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
};

#define MAX_POINT_LIGHTS 4   // = LightManager::kMaxPointLights
#define MAX_SPOT_LIGHTS  2   // = LightManager::kMaxSpotLights

uniform Material   material;
uniform DirLight   dirLight;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int        numPointLights;
uniform SpotLight  spotLights[MAX_SPOT_LIGHTS];
uniform int        numSpotLights;
uniform vec3       viewPos;

uniform vec4  objectTint;    // colour animation / permanent tint (rgb multiply, a = opacity)
uniform vec3  emissive;      // self-glow (bulbs, marquee lights): SceneObject::emissive
uniform float highlight;     // 0..1 glow on the interactable you are looking at
uniform vec3  fogColor;
uniform float fogDensity;    // exponential-squared fog, 0 = off
uniform float horrorAmount;  // 0..1 (HorrorEffect::Amount)
uniform float time;          // seconds

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 albedo, vec3 specMap);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specMap);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specMap);

void main()
{
    vec4 texColor = texture(material.diffuse, TexCoords);
    if (texColor.a < 0.1)
        discard;   // cut-out textures (leaves, fences, cobwebs)

    vec3 albedo  = texColor.rgb * material.baseColor * objectTint.rgb;
    vec3 specMap = texture(material.specular, TexCoords).rgb;

    vec3 norm = normalize(Normal);
    if (!gl_FrontFacing) norm = -norm;   // thin / single-sided meshes are lit on both sides
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = CalcDirLight(dirLight, norm, viewDir, albedo, specMap);
    for (int i = 0; i < MAX_POINT_LIGHTS; ++i)
    {
        if (i >= numPointLights) break;
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir, albedo, specMap);
    }
    for (int i = 0; i < MAX_SPOT_LIGHTS; ++i)
    {
        if (i >= numSpotLights) break;
        result += CalcSpotLight(spotLights[i], norm, FragPos, viewDir, albedo, specMap);
    }

    // Self-glow (light bulbs look lit without needing a light each) + "you can interact" glow.
    result += albedo * emissive;
    result += albedo * highlight * 0.35;

    // Horror colour grade: drain the colour and push it towards red.
    // TODO(WP3, optional): vignette, pulsing darkness using `time`, film grain...
    float grey = dot(result, vec3(0.299, 0.587, 0.114));
    result = mix(result, vec3(grey) * vec3(1.25, 0.7, 0.7), horrorAmount * 0.6);

    // Fog.
    float dist = length(viewPos - FragPos);
    float density = fogDensity + 0.08 * horrorAmount;
    float fogFactor = 1.0 - exp(-(density * dist) * (density * dist));
    result = mix(result, fogColor, clamp(fogFactor, 0.0, 1.0));

    FragColor = vec4(result, texColor.a * objectTint.a);
}

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 albedo, vec3 specMap)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), max(material.shininess, 1.0));

    vec3 ambient  = light.ambient * albedo;
    vec3 diffuse  = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * specMap;
    return ambient + diffuse + specular;
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specMap)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), max(material.shininess, 1.0));

    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    vec3 ambient  = light.ambient * albedo;
    vec3 diffuse  = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * specMap;
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, vec3 specMap)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), max(material.shininess, 1.0));

    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / max(epsilon, 0.0001), 0.0, 1.0);

    vec3 ambient  = light.ambient * albedo;
    vec3 diffuse  = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * specMap;
    return (ambient + (diffuse + specular) * intensity) * attenuation;
}
