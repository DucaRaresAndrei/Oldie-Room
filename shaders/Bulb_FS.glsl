#version 330 core

uniform vec3 lightColor;
uniform float time;

layout(location = 0) out vec4 out_color;

float rand (vec2 co) {
    return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453);
}

void main()
{
    // logica de joc de lumini, expusa becului
    float flicker = 1.0;
    float totalCycle = 7.0;
    float cycleTime = mod(time, totalCycle);

    if (cycleTime < 6.0) {
        // lumina activa
        float fadeIn = smoothstep(0.0, 2.0, cycleTime); 
        float baseIntensity = 0.3 + 0.7 * fadeIn;

        float fluctuation = sin(time * 3.0) * 0.15 + sin(time * 7.0) * 0.05;
        
        float noise = rand(vec2(floor(time * 8.0), 0.0));
        float glitch = 0.0;
        if (noise > 0.85) glitch = -0.3; 

        flicker = baseIntensity + fluctuation + glitch;
    } 
    else {
        // lumina oprita
        float fadeOut = 1.0 - smoothstep(6.0, 6.1, cycleTime);
        flicker = 0.05 + 0.5 * fadeOut; 
    }
    
    flicker = clamp(flicker, 0.05, 1.5);

    // culoarea becului
    vec3 color = lightColor * flicker * 1.5; 
    
    out_color = vec4(color, 1.0);
}