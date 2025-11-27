#version 330 core
layout (location = 0) in vec3 position;
layout (location = 2) in vec3 normal;
layout (location = 1) in vec2 texCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 cameraPos;
uniform float fogDensity;
uniform float fogStart;
uniform float fogEnd;
uniform float time;
uniform float windSpeed;

out vec3 FragPos;  
out vec3 Normal;
out vec2 TexCoords;
out float FogFactor;

void main()
{
    float baseFrequency = 2.0;
    float baseAmplitude = 0.03;
    
    float waveX = sin(time * windSpeed + position.z * baseFrequency) * baseAmplitude;
    float waveZ = sin(time * windSpeed + position.x * baseFrequency) * baseAmplitude;
    
    vec3 animatedPos = position;
    animatedPos.x += waveX;
    animatedPos.z += waveZ;
    
    FragPos = vec3(model * vec4(animatedPos, 1.0f));
    
    Normal = mat3(transpose(inverse(model))) * normal;
    TexCoords = texCoord;
    
    float distance = length(FragPos - cameraPos);

    float fogFactor = (distance - fogStart) / (fogEnd - fogStart);
    FogFactor = clamp(fogFactor, 0.0, 1.0);
    
    gl_Position = projection * view * model * vec4(animatedPos, 1.0f);
}