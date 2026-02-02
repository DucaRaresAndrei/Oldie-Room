#version 330 core

layout(lines) in;
layout(triangle_strip, max_vertices = 80) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

// parametri de generare
uniform int num_instances; // numarul de slices
uniform int num_vertical; // numarul de puncte pe inaltime

// unghi maxim
uniform float max_angle;

// puncte de control Bezier
uniform vec3 P0, P1, P2, P3;

in int instanceID[];

out vec3 frag_pos;
out vec3 frag_normal;
out vec2 frag_texcoord;

const float PI = 3.14159265359;

// evalueaza curba Bezier la t
vec3 bezier(float t) {
    float it = 1.0 - t;
    return it * it * it * P0 + 3 * it * it * t * P1 + 3 * it * t * t * P2 + t * t * t * P3;
}

// evalueaza derivata curbei Bezier la t (pentru calculul tangentei verticale)
vec3 bezierDeriv(float t) {
    float it = 1.0 - t;
    return 3 * it * it * (P1 - P0) + 6 * it * t * (P2 - P1) + 3 * t * t * (P3 - P2);
}

// roteste un punct p in jurul axei Y cu unghiul angle
vec3 rotateY(vec3 p, float angle) {
    float s = sin(angle);
    float c = cos(angle);
    return vec3(p.x * c + p.z * s, p.y, -p.x * s + p.z * c);
}

void main()
{
    // indexul feliei curente
    int i = instanceID[0];

    // folosim max_angle sau 2*PI
    float totalAngle = (max_angle > 0.001) ? max_angle : (2.0 * PI);

    // calculam unghiurile pentru slice
    float stepAngle = totalAngle / float(num_instances);
    float angle1 = float(i) * stepAngle;
    float angle2 = float(i + 1) * stepAngle;

    // generam banda de sus in jos, iterand t de la 0 la 1
    for (int j = 0; j <= num_vertical; j++) {
        float t = float(j) / float(num_vertical);

        // punctul pe profil
        vec3 p_local = bezier(t);
        
        // derivata
        vec3 d_local = bezierDeriv(t);

        // coordonatele rotite
        vec3 pos1 = rotateY(p_local, angle1);
        vec3 pos2 = rotateY(p_local, angle2);

        // normalele rotite
        vec3 n_local = normalize(vec3(d_local.y, -d_local.x, 0.0)); 
        
        // rotim normala odata cu suprafata
        vec3 norm1 = rotateY(n_local, angle1);
        vec3 norm2 = rotateY(n_local, angle2);

        vec4 worldPos1 = Model * vec4(pos1, 1.0);
        frag_pos = worldPos1.xyz;
        frag_normal = normalize(mat3(Model) * norm1); 
        frag_texcoord = vec2(float(i) / num_instances, t);
        gl_Position = Projection * View * worldPos1;
        EmitVertex();

        vec4 worldPos2 = Model * vec4(pos2, 1.0);
        frag_pos = worldPos2.xyz;
        frag_normal = normalize(mat3(Model) * norm2);
        frag_texcoord = vec2(float(i + 1) / num_instances, t);
        gl_Position = Projection * View * worldPos2;
        EmitVertex();
    }
    
    EndPrimitive();
}