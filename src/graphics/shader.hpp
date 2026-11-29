#pragma once

#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <format>
#include <string>

#include "core/file.hpp"

class Shader{
    public:
    Shader(std::string vertShaderPath, std::string fragShaderPath){
        this->compileShader(vertShaderPath,fragShaderPath);
    }

    Shader(std::string folderName)
        : Shader(
            std::format("./assets/{}/vert.glsl", folderName),
            std::format("./assets/{}/frag.glsl", folderName)
        )
    {}

    ~Shader(){
        this->terminate();
    }

    // NO COPY! This class owns external resources and should NEVER be copied, allow moving
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept:
        shaderProgram(std::exchange(other.shaderProgram,0))
    {}

    Shader& operator=(Shader&& other) noexcept
    {
        if (this != &other)
        {
            this->terminate();
            this->shaderProgram = std::exchange(other.shaderProgram,0);
        }

        return *this;
    }

    // Main code
    void use(){
        glUseProgram(this->shaderProgram);
    }

    void setBool(const std::string &name, bool value)
    {         
        glUniform1i(glGetUniformLocation(this->shaderProgram, name.c_str()), (int)value); 
    }
    void setInt(const std::string &name, int value)
    { 
        glUniform1i(glGetUniformLocation(this->shaderProgram, name.c_str()), value); 
    }
    void setFloat(const std::string &name, float value)
    { 
        glUniform1f(glGetUniformLocation(this->shaderProgram, name.c_str()), value); 
    }
    void setMat4(const std::string &name, const glm::mat4 &matrix)
    {
        glUniformMatrix4fv( glGetUniformLocation(this->shaderProgram, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix) );
    }

    private:
    unsigned int shaderProgram = 0;

    void compileShader(std::string vertShaderPath,std::string fragShaderPath){

        spdlog::info("Compiling shader program");

        // Compile shaders
        unsigned int vertShader, fragShader;
        int success;
        char infoLog[4096];

        // Compile vert
        spdlog::info("Compiling vertex shader");

        std::string vertShaderCode = FileHandler::readFile(vertShaderPath);
        const char* vertShaderSource = vertShaderCode.c_str();

        vertShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertShader, 1, &vertShaderSource, NULL );
        glCompileShader(vertShader);
        glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(vertShader, 4096, NULL, infoLog);
            spdlog::error("Vertex shader failed to compile:\n{}", infoLog);
        };
        
        // Compile frag
        spdlog::info("Compiling fragment shader");

        std::string fragShaderCode = FileHandler::readFile(fragShaderPath);
        const char* fragShaderSource = fragShaderCode.c_str();

        fragShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragShader, 1, &fragShaderSource, NULL );
        glCompileShader(fragShader);
        glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(fragShader, 4096, NULL, infoLog);
            spdlog::error("Fragment shader failed to compile:\n{}", infoLog);
        };

        // Compile as program
        spdlog::info("Compiling shader program");

        this->shaderProgram = glCreateProgram();
        glAttachShader(this->shaderProgram, vertShader);
        glAttachShader(this->shaderProgram, fragShader);
        glLinkProgram(this->shaderProgram);
        glGetProgramiv(this->shaderProgram, GL_LINK_STATUS, &success);
        if(!success)
        {
            glGetProgramInfoLog(this->shaderProgram, 4096, NULL, infoLog);
            spdlog::error("Shaderprogram failed to compile:\n{}", infoLog);
        }

        // Cleanup
        glDeleteShader(vertShader);
        glDeleteShader(fragShader);

    }

    void terminate(){
        
        if (this->shaderProgram != 0){
            spdlog::info("Deleting shader program");
            glDeleteProgram(this->shaderProgram);
            this->shaderProgram = 0;
        }
    }
};
