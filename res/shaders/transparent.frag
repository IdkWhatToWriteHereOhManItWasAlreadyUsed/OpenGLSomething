#version 330 core

in vec3 FragPos;
in vec2 TexCoords;
in float FogFactor;
in vec3 Normal

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec4 fogColor;

uniform sampler2D blocksTexture; 
uniform vec3 objectColor;

out vec4 color;

void main()
{
    vec4 texColor = texture(blocksTexture, TexCoords);
    
    if (texColor.a < 0.1)
        discard;
    
    vec4 finalColor = texColor;

    finalColor.rgb = mix(texColor.rgb, objectColor, 0.3);

    finalColor = mix(finalColor, fogColor, FogFactor);
    color = finalColor;
}