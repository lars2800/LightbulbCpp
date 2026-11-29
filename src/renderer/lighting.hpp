#pragma once

#include <vector>

#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <glm/glm.hpp>

struct alignas(16) Light {
    glm::vec4 position;
    glm::vec4 color;
    float intensity;
};

class Lights{
    public:
    std::vector<Light> lights;

    Lights(){
        this->createBuffer();
    }
    ~Lights(){
        this->terminate();
    }

    Lights(const Lights&) = delete;
    Lights& operator=(const Lights&) = delete;

    Lights(Lights&& other) noexcept:
        lightSSBO(std::exchange(other.lightSSBO,0)),
        lights(std::move(other.lights))
    {}

    Lights& operator=(Lights&& other) noexcept
    {
        if (this != &other)
        {
            this->terminate();
            this->lightSSBO = std::exchange(other.lightSSBO,0);
            this->lights = std::move(other.lights);
        }

        return *this;
    }

    void uploadBuffer(){
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, lightSSBO);

        glBufferData(
            GL_SHADER_STORAGE_BUFFER,
            sizeof(Light) * lights.size(),
            lights.data(),
            GL_DYNAMIC_DRAW
        );

        glBindBufferBase(
            GL_SHADER_STORAGE_BUFFER,
            0,
            lightSSBO
        );
    }

    void updateBuffer(){
        // Update data ( no new size )
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, lightSSBO);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(Light) * lights.size(), lights.data());
    }

    private:
    GLuint lightSSBO = 0;

    private:

    void createBuffer(){
        glGenBuffers(1, &lightSSBO);
    }

    void terminate(){
        this->lights.clear();
        if ( lightSSBO != 0 ){ glDeleteBuffers(1, &this->lightSSBO); this->lightSSBO = 0; }
    }

};
