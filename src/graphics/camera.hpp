#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "core/transform.hpp"

class Camera{
    public:

    Transform transform = Transform( glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f) );
    float fovy = glm::radians(90.0f);
    float aspect = ( 1.0f / 1.0f );
    float near = 0.01f;
    float far = 100.0f;
    glm::vec3 up = glm::vec3( 0.0f, 1.0f, 0.0f );

    Camera(){

    }

    glm::mat4 getPerspectiveMatrix(){
        return glm::perspective(this->fovy,this->aspect,this->near,this->far);
    }

    glm::mat4 getViewMatrix(){
        return glm::lookAt( this->transform.position, this->transform.position + this->transform.forward(), this->up );
    }
};
