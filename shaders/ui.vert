#version 330 core

layout (location = 0) in vec2 aPos;

out vec2 vUV;

uniform mat4 projection;
uniform vec2 offset;
uniform vec2 scale;

void main()
{
    vUV = aPos;
    gl_Position = projection * vec4(aPos * scale + offset, 0.0, 1.0);
}
