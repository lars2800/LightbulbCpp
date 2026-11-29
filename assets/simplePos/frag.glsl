#version 430 core

out vec4 FragColor;
  
in vec4 vertexColor;
in vec3 fragPosition;
in vec3 normal;

struct Light {
    vec4 position;
    vec4 color;
    float intensity;
};

layout(std430, binding = 0) buffer LightBuffer {
    Light lights[];
};

void main()
{
    vec3 lighting = vec3(0.0);

    for (int i = 0; i < lights.length(); i++)
    {
        Light light = lights[i];

        vec3 lightDirection = normalize(light.position.xyz - fragPosition);
        float diffuse = max(dot(normalize(normal), lightDirection), 0.0);

        lighting += light.color.rgb * light.intensity * diffuse;
    }

    FragColor = vertexColor * vec4(lighting, 1.0);
}