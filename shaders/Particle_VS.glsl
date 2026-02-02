#version 430

layout(location = 0) in vec3 a_pos;

struct Particle {
    vec4 position;
    vec4 velocity; // directia exploziei
    vec4 color;
    float lifetime;
    float type;
    float padding[2];
};

layout(std430, binding = 0) buffer particleBuffer {
    Particle particles[];
};

uniform float time;

out vec3 v_color;

float rand (vec2 co) {
    return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453);
}

// genereaza o directie aleatoare pe sfera
vec3 randomDir(float seed) {
    float u = rand(vec2(seed, 1.0));
    float v = rand(vec2(seed, 2.0));
    float theta = 2.0 * 3.14159 * u;
    float phi = acos(2.0 * v - 1.0);

    return vec3(sin(phi) * cos(theta), sin(phi) * sin(theta), cos(phi));
}

void main() {
    int id = gl_VertexID;
    
    // parametrii ciclului
    float cycleDuration = 4.0;
    float pauseDuration = 0.5; // mica pauza intre ele
    float totalCycle = cycleDuration + pauseDuration;

    float t = mod(time, totalCycle); // timpul in ciclul curent 
    float cycleIndex = floor(time / totalCycle);

    // daca suntem intre ele, ascundem tot
    if (t > cycleDuration) {
        gl_Position = vec4(-10.0, -10.0, 0.0, 1.0);

        return;
    }

    // culoarea
    vec3 cycleColor = vec3(
        rand(vec2(cycleIndex, 0.0)),
        rand(vec2(cycleIndex, 1.0)),
        rand(vec2(cycleIndex, 2.0))
    );

    // vibranta
    cycleColor = normalize(cycleColor + vec3(0.2));
    v_color = cycleColor;

    // logica de miscare
    vec3 finalPos;
    
    // configurare
    float launchHeight = 0.4;
    float startY = -0.9;
    float launchTime = 1.5;

    if (t < launchTime) {
        // lansare
        float progress = t / launchTime;
        float y = startY + (launchHeight - startY) * (1.0 - pow(1.0 - progress, 2.0));
        
        finalPos = vec3(0.0, y, 0.0);
    } 
    else {
        // explozie
        float explosionTime = t - launchTime;
        
        // pozitia de start a exploziei
        vec3 center = vec3(0.0, launchHeight, 0.0);
        
        // directia particulei
        vec3 dir = randomDir(float(id));
        // viteza random
        float speed = 0.3 + rand(vec2(id, 0)) * 0.8; 
        
        vec3 velocity = dir * speed;
        
        vec3 gravity = vec3(0.0, -0.8, 0.0);
        
        finalPos = center + velocity * explosionTime + 0.5 * gravity * explosionTime * explosionTime;
        
        float alpha = 1.0 - smoothstep(cycleDuration - 1.0, cycleDuration, t);
        v_color *= alpha;
    }

    // pozitia finala
    gl_Position = vec4(finalPos.x, finalPos.y, 0.0, 1.0);
}
