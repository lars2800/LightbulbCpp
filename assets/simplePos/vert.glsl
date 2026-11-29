#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec4 vertexColor;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);

    vec3 color = aPos + vec3(0.5f );
    color = vec3(mod(color.x,2.0f), mod(color.y,2.0f), mod(color.z,2.0f) );
    vertexColor = vec4(color, 1.0);
}