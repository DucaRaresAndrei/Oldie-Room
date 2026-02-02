#version 430

in vec2 texCoord;
in vec3 geom_color;

layout(location = 0) out vec4 out_color;

void main()
{
    float d = distance(texCoord, vec2(0.5));
    if(d > 0.5)
        discard;

    float alpha = 1.0 - smoothstep(0.1, 0.5, d);
    out_color = vec4(geom_color, alpha);
}