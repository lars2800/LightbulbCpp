#version 430 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aCol;
layout (location = 2) in vec3 aNorm;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec4 vertexColor;
out vec3 fragPosition;
out vec3 normal;

void main()
{
    vec4 worldPosition = model * vec4(aPos, 1.0);

    fragPosition = worldPosition.xyz;
    normal = mat3(transpose(inverse(model))) * aNorm;

    gl_Position = projection * view * worldPosition;

    vertexColor = vec4(aCol, 1.0);
}