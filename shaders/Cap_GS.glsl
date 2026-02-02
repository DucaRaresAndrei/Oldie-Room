#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

// dimensiunile capacului mesei
uniform float capWidth;
uniform float capDepth;

out vec3 frag_pos;
out vec3 frag_normal;
out vec2 frag_texcoord;

void main()
{
    float hw = capWidth / 2.0;
    float hd = capDepth / 2.0;
  
    // normala
    vec3 localNormal = vec3(0, 1, 0);
    vec3 worldNormal = normalize(mat3(Model) * localNormal);

    // definim colturile
    // stanga fata
    vec3 p1 = vec3(-hw, 0.0, hd);
    gl_Position = Projection * View * Model * vec4(p1, 1.0);
    frag_pos = vec3(Model * vec4(p1, 1.0));
    frag_normal = worldNormal;
    frag_texcoord = vec2(0.0, capDepth); 
    EmitVertex();

    // dreapta fata
    vec3 p2 = vec3(hw, 0.0, hd);
    gl_Position = Projection * View * Model * vec4(p2, 1.0);
    frag_pos = vec3(Model * vec4(p2, 1.0));
    frag_normal = worldNormal;
    frag_texcoord = vec2(capWidth, capDepth);
    EmitVertex();

    // stanga spate
    vec3 p3 = vec3(-hw, 0.0, -hd);
    gl_Position = Projection * View * Model * vec4(p3, 1.0);
    frag_pos = vec3(Model * vec4(p3, 1.0));
    frag_normal = worldNormal;
    frag_texcoord = vec2(0.0, 0.0);
    EmitVertex();

    // dreapta spate
    vec3 p4 = vec3(hw, 0.0, -hd);
    gl_Position = Projection * View * Model * vec4(p4, 1.0);
    frag_pos = vec3(Model * vec4(p4, 1.0));
    frag_normal = worldNormal;
    frag_texcoord = vec2(capWidth, 0.0);
    EmitVertex();

    EndPrimitive();
}