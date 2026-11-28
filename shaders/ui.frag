#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec4      color;
uniform bool      useTexture;  // optional image on a button (assets/ui/...)
uniform sampler2D image;

void main()
{
    vec4 c = color;
    if (useTexture)
        c *= texture(image, vUV);
    FragColor = c;
}
