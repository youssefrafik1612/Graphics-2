#version 330 core
// HUD: rectangles (unit quad scaled to w x h) and text (stb_easy_font vertices).
// Pixel coordinates, origin top-left (see HUD::BeginUI).
layout (location = 0) in vec2 aPos;

out vec2 vUV;

uniform mat4 projection;
uniform vec2 offset;   // top-left position in pixels
uniform vec2 scale;    // rectangle size, or text scale

void main()
{
    vUV = aPos;
    gl_Position = projection * vec4(aPos * scale + offset, 0.0, 1.0);
}
