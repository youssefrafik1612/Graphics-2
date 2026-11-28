#version 330 core
// Lit, textured world objects. Vertex layout = struct Vertex in src/render/Mesh.h
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 world = model * vec4(aPos, 1.0);
    FragPos   = world.xyz;
    Normal    = mat3(transpose(inverse(model))) * aNormal;  // correct with non-uniform scale
    TexCoords = aTexCoords;
    gl_Position = projection * view * world;
}
