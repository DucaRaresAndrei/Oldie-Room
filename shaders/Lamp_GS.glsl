#version 330 core

layout(lines) in;
layout(triangle_strip, max_vertices = 80) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int num_instances;
uniform int num_vertical;

// 0 = baza lampei, 1 = abajurul
uniform int objectType; 

const float PI = 3.14159265359;

// parametri bazei
const float h_base = 0.55;
const float rBase = 0.14;
const float rTop = 0.022;

const float r0 = rBase;
const float h1 = 0.15;
const float r1 = rBase * 0.85;
const float h2 = 0.30;
const float r2 = rBase * 0.60;
const float h3 = 0.45;
const float r3 = rTop * 1.5;
const float h4 = 1.00;
const float r4 = rTop;
                       
const float twist_base = radians(60.0);

// parametri abajurului
const float h_shade = 0.28; 
const float rMax_shade = 0.15; 

const float hs1 = 0.25; 
const float hs2 = 0.75; 

const float rs0 = 0.0;   
const float rs1 = 0.05;  
const float rs2 = 0.10;  
const float rs3 = rMax_shade; 

in int instanceID[]; 

out vec3 frag_pos;
out vec3 frag_normal;
out vec2 frag_texcoord;

// definim forma
float get_radius_and_height (float v, out float out_y) {
    float r = 0.0;
    
    if (objectType == 0) {
        // baza lampei
        out_y = v * h_base;
        if (v >= 1.0 - 0.0001)
            return 0.0; 

        if (v < h1) {
            float t = v / h1;
            r = mix(r0, r1, t);
        } else if (v < h2) {
            float t = (v - h1) / (h2 - h1);
            r = mix(r1, r2, t);
        } else if (v < h3) {
            float t = (v - h2) / (h3 - h2);
            r = mix(r2, r3, t);
        } else {
            float t = (v - h3) / (h4 - h3);
            r = mix(r3, r4, t);
        }
    } 
    else {
        // abajurul
        out_y = v * h_shade;
        if (v <= 0.0001)
            return 0.0; 

        if (v < hs1) {
            float t = v / hs1;
            r = mix(rs0, rs1, t);
        } 
        else if (v < hs2) {
            float t = (v - hs1) / (hs2 - hs1);
            r = mix(rs1, rs2, t);
        } 
        else {
            float t = (v - hs2) / (1.0 - hs2);
            r = rs2 + (rs3 - rs2) * (t * t);
        }
    }

    return r;
}

void main()
{
    int i = instanceID[0];
    float u1 = float(i) / float(num_instances);
    float u2 = float(i + 1) / float(num_instances);
    float angleBase1 = u1 * 2.0 * PI;
    float angleBase2 = u2 * 2.0 * PI;

    for (int j = 0; j <= num_vertical; j++) {
        float v = float(j) / float(num_vertical);
        
        float y_curr;
        float r = get_radius_and_height(v, y_curr);
        
        float currentTwist = (objectType == 0) ? (twist_base * v) : 0.0;
        float angle1 = angleBase1 + currentTwist;
        float angle2 = angleBase2 + currentTwist;

        vec3 p1 = vec3(r * cos(angle1), y_curr, r * sin(angle1));
        vec3 p2 = vec3(r * cos(angle2), y_curr, r * sin(angle2));

        // calcul normale
        vec3 n1, n2;
        // caz special - varfuri ascutite
        if (r <= 0.0001 && v < 0.5) { 
             n1 = n2 = vec3(0, -1, 0); // varful abajurului
        } else if (r <= 0.0001 && v > 0.5) {
             n1 = n2 = vec3(0, 1, 0); // varful bazei
        } else {
            float eps = 0.005;

            // tangenta orizontala
            vec3 p1_u = vec3(r * cos(angle1 + 0.01), y_curr, r * sin(angle1 + 0.01));
            vec3 T = normalize(p1_u - p1);
            vec3 p2_u = vec3(r * cos(angle2 + 0.01), y_curr, r * sin(angle2 + 0.01));
            vec3 T2 = normalize(p2_u - p2);

            // tangenta verticala
            float v_prev, v_next;

            if (v >= 1.0 - 0.0001) {
                v_prev = v - eps;
                v_next = v;
            } else {
                v_prev = v;
                v_next = v + eps;
            }

            float y_prev, y_next;
            float r_prev = get_radius_and_height(v_prev, y_prev);
            float r_next_val = get_radius_and_height(v_next, y_next);

            // ajustam unghiurile (pentru baza rasucita)
            float angle1_prev = angleBase1 + ((objectType == 0) ? (twist_base * v_prev) : 0.0);
            float angle1_next = angleBase1 + ((objectType == 0) ? (twist_base * v_next) : 0.0);
            vec3 p1_prev = vec3(r_prev * cos(angle1_prev), y_prev, r_prev * sin(angle1_prev));
            vec3 p1_next = vec3(r_next_val * cos(angle1_next), y_next, r_next_val * sin(angle1_next));

            float angle2_prev = angleBase2 + ((objectType == 0) ? (twist_base * v_prev) : 0.0);
            float angle2_next = angleBase2 + ((objectType == 0) ? (twist_base * v_next) : 0.0);
            vec3 p2_prev = vec3(r_prev * cos(angle2_prev), y_prev, r_prev * sin(angle2_prev));
            vec3 p2_next = vec3(r_next_val * cos(angle2_next), y_next, r_next_val * sin(angle2_next));

            vec3 B = normalize(p1_next - p1_prev);
            n1 = normalize(cross(B, T));

            vec3 B2 = normalize(p2_next - p2_prev);
            n2 = normalize(cross(B2, T2));
        }

        // emitere varfuri
        vec4 wp1 = Model * vec4(p1, 1.0);
        frag_pos = wp1.xyz;
        frag_normal = normalize(mat3(Model) * n1);
        frag_texcoord = vec2(u1, v);
        gl_Position = Projection * View * wp1;
        EmitVertex();

        vec4 wp2 = Model * vec4(p2, 1.0);
        frag_pos = wp2.xyz;
        frag_normal = normalize(mat3(Model) * n2);
        frag_texcoord = vec2(u2, v);
        gl_Position = Projection * View * wp2;
        EmitVertex();
    }
    EndPrimitive();
}