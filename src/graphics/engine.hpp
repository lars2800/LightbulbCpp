#pragma once

#define GLFW_INCLUDE_NONE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>

#include "graphics/scene.hpp"
#include "graphics/window.hpp"
#include "core/event.hpp"

class Engine{
    public:
    Event<Engine&> initE;
    Event<Engine&,float> inputE;
    Event<Engine&,float> updateE;
    Event<Engine&> terminateE;

    Window window;
    Scene scene;

    Engine(){
        spdlog::info("Initialzing");

        // Setup OpenGl
        glClearColor(0.1,0.1,0.1,0.0);

        /*
        // Setup a default shader
        Shader defaultShader(std::string("../../assets/vert.glsl"), std::string("../../assets/frag.glsl"));
        this->shaders.push_back(std::move(defaultShader));
        */

    }
    ~Engine(){
        spdlog::info("Temrinating");
        this->terminateE.trigger(*this);

        this->scene.~Scene();
        this->window.~Window(); // MUST BE LAST FOR OPENGL CONTEXT!!!

        glfwTerminate();
    }

    void run(){
        spdlog::info("running");

        // Initialze outside
        this->initE.trigger(*this);

        // Setup timings
        float lastRecordedTime = this->window.getTime();
        float currentTime = lastRecordedTime;
        float dt = 0.0f;

        // Mainloop
        while (!this->window.shouldClose()){

            // Calculate dt ( s )
            currentTime = this->window.getTime();
            dt = currentTime - lastRecordedTime;
            lastRecordedTime = currentTime;

            // Update window events and iputs
            this->window.pollEvents();
            this->inputE.trigger(*this,dt);

            // Render
            glClear(GL_COLOR_BUFFER_BIT);
            this->scene.draw();
            window.flipBuffers();

        }
    }

};
