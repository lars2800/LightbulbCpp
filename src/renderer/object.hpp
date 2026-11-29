#pragma once

#include <memory>

#include "core/transform.hpp"
#include "graphics/shader.hpp"
#include "graphics/mesh.hpp"

class Object{
    public:
    Transform transform;
    std::shared_ptr<Shader> shader;
    std::shared_ptr<Mesh> mesh;

    Object(Transform transform, std::shared_ptr<Shader> shader, std::shared_ptr<Mesh> mesh):
        transform(transform),
        shader(shader),
        mesh(mesh)
    {}

    void use(){
        this->shader->use();
        this->shader->setMat4("model",this->transform.toModelMatrix());
    }

    void draw(){
        this->mesh->draw();
    }
};
