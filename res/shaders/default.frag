#version 330 core
in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;
in vec3 Tangent;
in vec3 Bitangent;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform sampler2D blocksTexture; 

uniform vec3 objectColor;

out vec4 color;

void main()
{
    // пока что без света, он будет потом

    /*
        vec4 texColor = texture(blocksTexture, TexCoords);
        //vec3 texColor = objectColor;
    
        float ambientStrength = 0.1f;
        vec3 ambient = ambientStrength * lightColor;

        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;
    
        color = vec4((ambient + diffuse), 1.0f) * texColor;
    */

    color = texture(blocksTexture, TexCoords);
}