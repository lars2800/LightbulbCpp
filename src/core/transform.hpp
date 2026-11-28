#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Transform{
    public:

    glm::vec3 eulerAngles = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);

    Transform(){}
    Transform(glm::vec3 position, glm::vec3 eulerAngles): position(position), eulerAngles(eulerAngles){}

    glm::vec3 forward(){
        // TODO: Should prob use quaterinions or smth
        float pitch = glm::radians(eulerAngles.x);
        float yaw = glm::radians(eulerAngles.y);

        glm::vec3 direction(
            cos(pitch) * sin(yaw),
            sin(pitch),
            -cos(pitch) * cos(yaw)
        );

        return glm::normalize(direction);
    }

    glm::vec3 right(){
        return glm::normalize(glm::cross(forward(), glm::vec3(0.0f, 1.0f, 0.0f)));
    }

    glm::vec3 up(){
        return glm::normalize(glm::cross(right(), forward()));
    }

    glm::mat4 toModelMatrix() {

        // Identity
        glm::mat4 model = glm::mat4(1.0f);

        // Translate
        model = glm::translate(model, position);

        // Rotate
        model = glm::rotate(model, glm::radians(eulerAngles.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(eulerAngles.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(eulerAngles.z), glm::vec3(0.0f, 0.0f, 1.0f));

        return model;
    }
        
};
