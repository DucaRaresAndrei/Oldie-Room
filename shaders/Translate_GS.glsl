#version 330 core

layout(lines) in;
layout(triangle_strip, max_vertices = 80) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int num_instances;
uniform int num_vertical;
uniform float length;      
uniform vec3 P0, P1, P2, P3; 

in int instanceID[];

out vec3 frag_pos;
out vec3 frag_normal;
out vec2 frag_texcoord;

vec3 bezier (float t) {
    float it = 1.0 - t;
    return it * it * it * P0 + 3 * it * it * t * P1 + 3 * it * t * t * P2 + t * t * t * P3;
}

vec3 bezierDeriv (float t) {
    float it = 1.0 - t;
    return 3 * it * it * (P1 - P0) + 6 * it * t * (P2 - P1) + 3 * t * t * (P3 - P2);
}

void main()
{
    int i = instanceID[0];
    float u1 = float(i) / float(num_instances);
    float u2 = float(i+1) / float(num_instances);
    
    float x1 = (u1 - 0.5) * length;
    float x2 = (u2 - 0.5) * length;

    // scalam U pentru a se repeta textura pe lungime
    float texU1 = u1 * length * 1.0;
    float texU2 = u2 * length * 1.0;

    for (int j = 0; j <= num_vertical; j++) {
        float v = float(j) / float(num_vertical);
        
        vec3 p_prof = bezier(v);
        vec3 d_prof = bezierDeriv(v);
        
        // mapare
        float z = p_prof.x; 
        float y = p_prof.y; 
        
        // calcul normale
        // tangenta orizontala
        vec3 T_horiz = vec3(1.0, 0.0, 0.0);
        
        // tangenta verticala
        vec3 T_vert = normalize(vec3(0.0, d_prof.y, d_prof.x)); 
        
        // normala
        vec3 n = normalize(cross(T_horiz, T_vert));

        vec3 pos1 = vec3(x1, y, z);
        vec3 pos2 = vec3(x2, y, z);

        // scalam V pentru inaltime
        float texV = v * 0.5;

        vec4 wp1 = Model * vec4(pos1, 1.0);
        frag_pos = wp1.xyz;
        frag_normal = normalize(mat3(Model) * n);
        frag_texcoord = vec2(texU1, texV);
        gl_Position = Projection * View * wp1;
        EmitVertex();

        vec4 wp2 = Model * vec4(pos2, 1.0);
        frag_pos = wp2.xyz;
        frag_normal = normalize(mat3(Model) * n);
        frag_texcoord = vec2(texU2, texV);
        gl_Position = Projection * View * wp2;
        EmitVertex();
    }
    EndPrimitive();
}