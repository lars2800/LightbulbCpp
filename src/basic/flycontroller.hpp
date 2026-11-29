#pragma once

#include "graphics/camera.hpp"

class FlyController{
    public:
    float speed = 1.0f;
    float sensX = 15.0f;
    float sensY = 15.0f;

    FlyController(Camera* camera, float speed): camera(camera), speed(speed){}

    void flyForward(float dt){
        glm::vec3 forward = this->camera->transform.forward();
        this->camera->transform.position += forward * dt * this->speed;
    }

    void flyBackward(float dt){
        this->flyForward(-dt);
    }

    void flyRight(float dt){
        glm::vec3 right = camera->transform.right();
        this->camera->transform.position += right * dt * this->speed;
    }

    void flyLeft(float dt){
        this->flyRight(-dt);
    }

    void flyUp(float dt){
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
        this->camera->transform.position += up * dt * this->speed;
    }

    void flyDown(float dt){
        this->flyUp(-dt);
    }

    void rotate(glm::vec2 mouseDelta, float dt){
        this->camera->transform.eulerAngles += glm::vec3(mouseDelta.y * dt * this->sensY, mouseDelta.x * dt * this->sensX, 0.0f );
    }

    private:
    Camera* camera;
};
