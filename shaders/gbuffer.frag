#version 450 core

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

layout(location = 0) out vec4 gPosition;
layout(location = 1) out vec4 gNormal;
layout(location = 2) out vec4 gAlbedo;
layout(location = 3) out vec4 gMetallicRoughness;

uniform vec3 uAlbedo;
uniform float uMetallic;
uniform float uRoughness;
uniform float uAO;

void main() {
    gPosition = vec4(fs_in.FragPos, 1.0);
    gNormal = vec4(normalize(fs_in.Normal), 1.0);
    gAlbedo = vec4(uAlbedo, 1.0);
    gMetallicRoughness = vec4(uMetallic, uRoughness, uAO, 1.0);
}
