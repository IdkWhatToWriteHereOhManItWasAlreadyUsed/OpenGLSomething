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
    FragPos = vec3(model * vec4(position, 1.0f));
    TexCoords = texCoord;
    
    float distance = length(FragPos - cameraPos);
    
    float fogFactor = 1.0 - exp(-pow(fogDensity * distance, 2.0));
    fogFactor = (distance - fogStart) / (fogEnd - fogStart);
    FogFactor = clamp(fogFactor, 0.0, 1.0);

    float offset = sin(time * windSpeed + position.y + sin(3 * position.x + 20 * position.z) * 3.1415926535 / 2) * 0.03f;
    
    gl_Position = projection * view * model * vec4(position, 1.0f);
    gl_Position.x += offset;
    gl_Position.y -= offset;
}