#pragma once

#include "core/transform.hpp"
#include "graphics/shader.hpp"
#include "graphics/mesh.hpp"

class Object{
    public:
    Transform transform;
    Shader shader;
    Mesh mesh;

    Object(Transform transform, Shader& shader, Mesh& mesh):
        transform(transform),
        shader(std::move(shader)),
        mesh(std::move(mesh))
    {}

    void use(){
        this->shader.use();
        this->shader.setMat4("model",this->transform.toModelMatrix());
    }

    void draw(){
        this->mesh.draw();
    }
};
