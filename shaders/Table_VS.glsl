#version 330 core

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;
layout(location = 2) in vec2 a_texcoord;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform mat3 NormalMatrix;

out vec3 v_worldPos;
out vec3 v_normal;
out vec2 v_texcoord;

void main()
{
    vec4 worldPos = Model * vec4(a_position, 1.0);
    v_worldPos = worldPos.xyz;
    v_normal   = normalize(NormalMatrix * a_normal);
    v_texcoord = a_texcoord;

    gl_Position = Projection * View * worldPos;
}
