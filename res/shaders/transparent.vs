#version 330 core
layout (location = 0) in vec3 position;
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
out vec2 TexCoords;
out float FogFactor;

void main()
{
    vec3 worldPos = vec3(model * vec4(position, 1.0f));
    FragPos = worldPos;
    TexCoords = texCoord;
    
    float distance = length(FragPos - cameraPos);
    
    float fogFactor = 1.0 - exp(-pow(fogDensity * distance, 2.0));
    fogFactor = (distance - fogStart) / (fogEnd - fogStart);
    FogFactor = clamp(fogFactor, 0.0, 1.0);

    float baseFrequency = 2.0;
    float baseAmplitude = 0.03;
    
    float waveX = sin(time * windSpeed + worldPos.z * baseFrequency) * baseAmplitude;
    float waveZ = sin(time * windSpeed + worldPos.x * baseFrequency) * baseAmplitude;
    
    vec3 animatedPos = position;
    animatedPos.x += waveX;
    animatedPos.z += waveZ;
    
    gl_Position = projection * view * model * vec4(animatedPos, 1.0f);
}