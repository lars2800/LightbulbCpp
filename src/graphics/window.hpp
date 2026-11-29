#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Window{
    public:
    Window(){
        spdlog::info("Creating GLFW window");

        this->init();
        this->createWindow();

    }

    ~Window(){
        this->terminate();
    }

    // No copy, only move
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    Window(Window&& other) noexcept:
        window(std::exchange(other.window,nullptr)),
        lastMousePosition(std::move(other.lastMousePosition))
    {}

    Window& operator=(Window&& other) noexcept
    {
        if (this != &other)
        {
            this->terminate();

            window = std::exchange(other.window,nullptr);
            lastMousePosition = std::move(other.lastMousePosition);
        }

        return *this;
    }

    void flipBuffers(){
        glfwSwapBuffers(this->window);
    }

    void pollEvents(){
        glfwPollEvents();
    }

    float getTime(){
        return (float)glfwGetTime();
    }

    bool shouldClose(){
        return glfwWindowShouldClose(this->window);
    }

    bool getKeyStateDown(int key){
        return ( glfwGetKey(this->window, key) == GLFW_PRESS );
    }

    bool getMouseDown(int key){
        return ( glfwGetMouseButton(this->window, key) == GLFW_PRESS );
    }

    float getRatio(){
        int width, height;
        glfwGetWindowSize(this->window, &width, &height);
        return (float)width/(float)height;
    }

    glm::vec2 getMouseDelta(){
        double x, y;
        glfwGetCursorPos(this->window, &x, &y);

        double deltaX = x - this->lastMousePosition.x;
        double deltaY = y - this->lastMousePosition.y;

        this->lastMousePosition.x = x;
        this->lastMousePosition.y = y;

        return glm::vec2( deltaX, deltaY );
    }

    private:
    GLFWwindow* window = nullptr;
    glm::vec2 lastMousePosition;

    void init(){

        // Set error callback
        glfwSetErrorCallback([](int error, const char* description) {
            spdlog::error("GLFW Error {}: {}", error, description);
        });

        // Init glfw
        if ( !glfwInit() ){
            spdlog::critical("GLFW initialization failed!");
            return;
        }

        // Set window hints
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
        glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);

        
    }

    void createWindow(){

        // Make window
        this->window = glfwCreateWindow(512, 512, "GLFW Window", NULL, NULL);
        if ( this->window == nullptr ){
            spdlog::critical("GLFW window creation failed!");
            return;
        }

        // Set callbacks
        glfwSetWindowSizeCallback(window, [](GLFWwindow* window, int width, int height){
            glViewport(0, 0, width, height);
        });


        // Set OpenGL context
        glfwMakeContextCurrent(this->window);

        if (!gladLoadGL(glfwGetProcAddress))
        {
            spdlog::critical("Failed to initialize GLAD!");
            return;
        }

        spdlog::info("OpenGL version: {}", (const char*)glGetString(GL_VERSION));

        // VSYNC I think?
        glfwSwapInterval(1);
    }

    void terminate(){
        if ( this->window != nullptr ){
            spdlog::info("Terminating window");
            glfwDestroyWindow(this->window);
            this->window = nullptr;
        }
    }
};