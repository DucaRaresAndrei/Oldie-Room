#version 430
layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

in vec3 v_color[];
out vec3 geom_color;
out vec2 texCoord;

void main()
{
    // daca culoarea e neagra, nu desenam
    if (length(v_color[0]) < 0.01)
        return;

    geom_color = v_color[0];
    vec3 pos = gl_in[0].gl_Position.xyz;
    
    // marimea particulei
    float size = 0.02;

    gl_Position = vec4(pos + vec3(-size, -size, 0), 1.0); texCoord=vec2(0,0); EmitVertex();
    gl_Position = vec4(pos + vec3( size, -size, 0), 1.0); texCoord=vec2(1,0); EmitVertex();
    gl_Position = vec4(pos + vec3(-size,  size, 0), 1.0); texCoord=vec2(0,1); EmitVertex();
    gl_Position = vec4(pos + vec3( size,  size, 0), 1.0); texCoord=vec2(1,1); EmitVertex();
    EndPrimitive();
}