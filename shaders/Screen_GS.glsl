#version 330 core

layout(lines) in;
layout(triangle_strip, max_vertices = 80) out; //era 110

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int num_instances;
uniform int num_vertical;

// dimensiuni ecran
uniform float screenHeight; 
uniform float screenWidth; 

const float PI = 3.14159265359;

in int instanceID[];

out vec3 frag_pos;
out vec3 frag_normal;
out vec2 frag_texcoord;

void main()
{
    int i = instanceID[0];
    
    // parametri derivati
    float halfW = screenWidth * 0.5;
    float rEdge = halfW * 0.8;
    float rMid = halfW;

    float u1 = float(i) / float(num_instances);
    float u2 = float(i + 1) / float(num_instances);

    // generam banda verticala
    for (int j = 0; j <= num_vertical; j++) {
        float v = float(j) / float(num_vertical);
        float y = v * screenHeight;

        float s = v;
        float r = rEdge + (rMid - rEdge) * sin(PI * s);
        // derivata razei (pentru normale)
        float rPrime = (rMid - rEdge) * PI * cos(PI * s);

        // u1
        float theta1 = (u1 - 0.5) * PI; // -90 la +90 grade
        float x1 = r * sin(theta1);
        float z1 = r * cos(theta1);
        vec3 p1 = vec3(x1, y, z1);

        // normala 1
        vec3 Su1 = vec3(r * cos(theta1) * PI, 0.0, -r * sin(theta1) * PI);
        vec3 Sv1 = vec3(rPrime * sin(theta1), screenHeight, rPrime * cos(theta1));
        vec3 n1 = normalize(cross(Su1, Sv1));

        // u2
        float theta2 = (u2 - 0.5) * PI;
        float x2 = r * sin(theta2);
        float z2 = r * cos(theta2);
        vec3 p2 = vec3(x2, y, z2);

        // normala 2
        vec3 Su2 = vec3(r * cos(theta2) * PI, 0.0, -r * sin(theta2) * PI);
        vec3 Sv2 = vec3(rPrime * sin(theta2), screenHeight, rPrime * cos(theta2));
        vec3 n2 = normalize(cross(Su2, Sv2));

        // emitere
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