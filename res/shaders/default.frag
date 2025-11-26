#version 330 core

in vec3 FragPos;
in vec2 TexCoords;
in float FogFactor;

uniform vec3 lightPos;
uniform vec4 fogColor;
uniform sampler2D blocksTexture; 

out vec4 color;

void main()
{
    vec4 texColor = texture(blocksTexture, TexCoords);
    
    if (texColor.a < 0.1)
        discard;
    
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 normal;
    
    vec3 absLightDir = abs(lightDir);
    if (absLightDir.x > absLightDir.y && absLightDir.x > absLightDir.z) 
    {
        normal = vec3(sign(lightDir.x), 0.0, 0.0);
    } else if (absLightDir.y > absLightDir.z) {
        normal = vec3(0.0, sign(lightDir.y), 0.0);
    } else {
        normal = vec3(0.0, 0.0, sign(lightDir.z));
    }
    
    float diff = max(dot(normal, lightDir), 0.0);
    float lightFactor = 0.3 + 0.7 * diff;
    
    vec3 litRGB = texColor.rgb * lightFactor;
    vec3 finalRGB = mix(litRGB, fogColor.rgb, FogFactor);
    
    color = vec4(finalRGB, texColor.a);
}