#version 330 core
in vec3 color;
out vec4 FragColor;

uniform vec3 u_color = vec3(-1.0); // -1 означает использовать vertex color

void main()
{
    if (u_color.x < 0.0) {
        FragColor = vec4(color, 1.0);
    } else {
        FragColor = vec4(u_color, 1.0);
    }
}