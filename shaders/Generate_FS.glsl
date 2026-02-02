#version 330 core

in vec3 frag_pos;
in vec3 frag_normal;
in vec2 frag_texcoord;

uniform vec3 lightPos;      
uniform vec3 lightDir;      
uniform vec3 lightColor;
uniform vec3 ambientColor;
uniform vec3 objectColor;

uniform sampler2D uTexture;
uniform int hasTexture;

uniform sampler2D shadowMap;
uniform mat4 lightSpaceMatrix; 
uniform float time;       
uniform int isShadowPass; 

layout(location = 0) out vec4 out_color;

float ShadowCalculation (vec4 fragPosLightSpace, vec3 normal, vec3 lightDir) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    if (projCoords.z > 1.0)
        return 0.0;
    
    float currentDepth = projCoords.z;
    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.005);
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r; 
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
        }    
    }

    return shadow / 9.0;
}

float rand (vec2 co) {
    return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453);
}

void main()
{
    if (isShadowPass == 1) {
        if (hasTexture == 1 && texture(uTexture, frag_texcoord).a < 0.1)
            discard;
        return; 
    }

    vec3 baseColor = (hasTexture == 1) ? texture(uTexture, frag_texcoord).rgb : objectColor;
    if (hasTexture == 1 && texture(uTexture, frag_texcoord).a < 0.1)
        discard;

    vec3 N = normalize(frag_normal);
    vec3 L = normalize(lightPos - frag_pos); 
    
    // ambientul scenei
    vec3 ambient = (ambientColor * 0.4) * baseColor;

    float diff = max(dot(N, L), 0.0);
    
    float theta = dot(L, normalize(-lightDir)); 
    float cutOff = cos(radians(25.0));      
    float outerCutOff = cos(radians(35.0)); 
    float intensity = clamp((theta - outerCutOff) / (cutOff - outerCutOff), 0.0, 1.0);

    float distance = length(lightPos - frag_pos);
    float attenuation = 1.0 / (1.0 + 0.1 * distance + 0.01 * distance * distance);    

    // logica jocului luminii
    float flicker = 1.0;
    float totalCycle = 7.0; // Durata totala
    float cycleTime = mod(time, totalCycle);

    if (cycleTime < 6.0) {
        // faza activa
        // initial porneste de la 0 pana la o intensitate normala
        float fadeIn = smoothstep(0.0, 2.0, cycleTime);

        // baza intensitatii
        float baseIntensity = 0.3 + 0.7 * fadeIn;

        // fluctuatia intensitatii
        float fluctuation = sin(time * 3.0) * 0.15 + sin(time * 7.0) * 0.05;
        
        float noise = rand(vec2(floor(time * 8.0), 0.0));
        float glitch = 0.0;
        if (noise > 0.85)
            glitch = -0.3; // scaderi ocazionale scurte

        flicker = baseIntensity + fluctuation + glitch;
    } 
    else {
        // faza de stingere a luminii
        float fadeOut = 1.0 - smoothstep(6.0, 6.1, cycleTime);
        flicker = 0.05 + 0.5 * fadeOut;
    }

    // pentru siguranta
    flicker = clamp(flicker, 0.05, 1.5);

    vec3 diffuse = lightColor * diff * baseColor * intensity * attenuation * flicker;

    // umbra
    float shadow = ShadowCalculation(lightSpaceMatrix * vec4(frag_pos, 1.0), N, L);
    
    // iluminare finala
    out_color = vec4(ambient + (1.0 - shadow) * diffuse, 1.0);
}