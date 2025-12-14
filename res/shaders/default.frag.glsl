#version 330 core

struct DirectionalLight 
{
    vec3 direction;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight 
{
    vec3 position;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

in vec2 TexCoords;
in float FogFactor;
in vec3 FragPos;
in vec3 Normal;
in vec3 ViewPos;

uniform vec4 fogColor;
uniform sampler2D blocksTexture; 
uniform DirectionalLight sunLight;

out vec4 color;

vec3 CalcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir, vec3 diffuseColor)
{
    vec3 ambient = light.ambient * diffuseColor;
    
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * diffuseColor;
    
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = light.specular * spec * diffuseColor;
    
    return (ambient + diffuse + specular);
}

void main()
{
    vec4 texColor = texture(blocksTexture, TexCoords);   
    if (texColor.a < 0.1)
        discard;
    
    vec3 norm = -normalize(Normal);    
    vec3 viewDir = normalize(ViewPos - FragPos);
    vec3 lighting = CalcDirectionalLight(sunLight, norm, viewDir, texColor.rgb);
    vec3 finalRGB = mix(lighting, fogColor.rgb, FogFactor);
    
    color = vec4(finalRGB, texColor.a);
}