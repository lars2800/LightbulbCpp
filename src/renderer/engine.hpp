#pragma once

#define GLFW_INCLUDE_NONE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>

#include "renderer/scene.hpp"
#include "renderer/lighting.hpp"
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
    Lights lights;

    Engine(){
        spdlog::info("Initialzing");

        // Setup OpenGl
        glClearColor(0.1,0.1,0.1,0.0);
        glEnable(GL_DEPTH_TEST);

        // Back face culling
        //glFrontFace(GL_CCW);
        //glEnable(GL_CULL_FACE);
        //glCullFace(GL_BACK);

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
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            this->scene.camera.aspect = this->window.getRatio();
            this->scene.draw();
            window.flipBuffers();

        }
    }

};
