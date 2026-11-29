#pragma once

#include <vector>

#include "graphics/camera.hpp"
#include "object.hpp"

class Scene{ // Defines the scne for the graphics parts (meshes, shaders, lights... ), not other stuff and should be treatted as such
    public:
    Camera camera;
    std::vector<Object> objects;

    ~Scene(){
        this->objects.clear();
    }

    void draw(){
        for ( int i = 0; i < this->objects.size(); i++ ){
            objects[i].use();
            objects[i].shader->setMat4("view",camera.getViewMatrix());
            objects[i].shader->setMat4("projection",camera.getPerspectiveMatrix());
            objects[i].draw();
        }
    }
};
