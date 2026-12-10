#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec4      color;
uniform bool      useTexture;
uniform sampler2D image;

void main()
{
    vec4 c = color;
    if (useTexture)
        c *= texture(image, vUV);
    FragColor = c;
}
