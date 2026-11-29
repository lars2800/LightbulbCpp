#pragma once

#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <vector>
#include <utility>

class Mesh{
    public:
    Mesh( const std::vector<float>& vertices, const std::vector<unsigned int>& indices ): vertices(vertices), indices(indices) {
        spdlog::info("Generating mesh buffers");
        this->genBuffers();
        this->pushVertexBuffers();
        this->pushAttributeBuffer();
    }

    ~Mesh(){
        this->terminate();
    }

    // No copy, only move
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&& other) noexcept:
        vertices(std::move(other.vertices)),
        indices(std::move(other.indices)),
        VAO(std::exchange(other.VAO, 0)),
        VBO(std::exchange(other.VBO, 0)),
        EBO(std::exchange(other.EBO, 0))
    {}

    Mesh& operator=(Mesh&& other) noexcept
    {
        if (this != &other)
        {
            terminate();

            vertices = std::move(other.vertices);
            indices = std::move(other.indices);
            VAO = std::exchange(other.VAO, 0);
            VBO = std::exchange(other.VBO, 0);
            EBO = std::exchange(other.EBO, 0);
        }

        return *this;
    }

    void draw(){
        glBindVertexArray(this->VAO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
        glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
    }

    private:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    unsigned int VBO = 0;
    unsigned int VAO = 0;
    unsigned int EBO = 0;

    void genBuffers(){
        glGenBuffers(1, &this->VBO);
        glGenBuffers(1, &this->EBO);
        glGenVertexArrays(1, &this->VAO);
    }

    void pushVertexBuffers(){ // Also pushes EBO
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), this->vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), this->indices.data(), GL_STATIC_DRAW);

        glBindVertexArray(0);
    }

    void pushAttributeBuffer(){
        glBindVertexArray(this->VAO);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(0 * sizeof(float)) ); // location, size, type, normalazation, stride, offset
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3 * sizeof(float)) );
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(6 * sizeof(float)) );
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
    }

    void terminate(){
        if ( this->VBO != 0 || this->EBO != 0 || this->VAO != 0 ){ spdlog::info("Removing mesh buffers"); }
        if ( this->VBO != 0 ){ glDeleteBuffers( 1, &this->VBO ); this->VBO = 0; }
        if ( this->EBO != 0 ){ glDeleteBuffers( 1, &this->EBO ); this->EBO = 0; }
        if ( this->VAO != 0 ){ glDeleteVertexArrays( 1, &this->VAO ); this->VAO = 0; }
    }

};
