#version 330 core

in vec3 FragPos;
in vec2 TexCoords;
in float FogFactor;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec4 fogColor;
uniform sampler2D blocksTexture; 

out vec4 color;

void main()
{
    vec4 texColor = texture(blocksTexture, TexCoords);
    
    if (texColor.a < 0.5)
        discard;

    vec3 lightColor = vec3(1.0f, 1.0f, 1.0f);

    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 normal = vec3(0.0, 1.0, 0.0);
    
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Увеличиваем контраст между светом и тенью
    float lightFactor = 0.2 + 0.8 * diff; // 20% ambient + 80% diffuse
    
    // Или еще больше контраст:
    // float lightFactor = 0.1 + 0.9 * diff; // 10% ambient + 90% diffuse
    
    // Можно добавить gamma коррекцию для большего контраста
    // lightFactor = pow(lightFactor, 0.7);
    
    vec3 litRGB = texColor.rgb * lightFactor * lightColor;
    vec3 finalRGB = mix(litRGB, fogColor.rgb, FogFactor);
    
    color = vec4(finalRGB, texColor.a);
}