
#pragma once

#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <format>

#include "core/file.hpp"
#include "graphics/mesh.hpp"

#include <spdlog/spdlog.h>

class ObjReader {
public:
    static Mesh readObj(std::string model)
    {
        spdlog::info(std::format("reading: ./assets/{}.obj", model));
        std::string raw = FileHandler::readFile(
            std::format("./assets/{}.obj", model)
        );

        std::istringstream stream(raw);
        std::string line;

        // Vertex layout: position (xyz) + color (rgb)
        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        while (std::getline(stream, line))
        {
            std::istringstream lineStream(line);
            std::string type;

            lineStream >> type;

            // Ignore empty lines and comments
            if (type.empty() || type[0] == '#')
                continue;

            // Vertex position + optional color
            if (type == "v")
            {
                float x, y, z;
                float r = 1.0f;
                float g = 1.0f;
                float b = 1.0f;

                if (!(lineStream >> x >> y >> z))
                {
                    spdlog::error("Error whilst reading OBJ!");
                    throw std::runtime_error("Invalid OBJ vertex");
                }

                // Optional vertex color
                lineStream >> r >> g >> b;

                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);

                vertices.push_back(r);
                vertices.push_back(g);
                vertices.push_back(b);
            }

            // Face
            else if (type == "f")
            {
                std::vector<unsigned int> face;
                std::string token;

                while (lineStream >> token)
                {
                    // Extract vertex index (ignore vt/vn)
                    size_t slash = token.find('/');
                    std::string vertexIndex = token.substr(0, slash);

                    int index = parseIndex(
                        vertexIndex,
                        vertices.size() / 6
                    );

                    if (index < 0 ||
                        index >= static_cast<int>(vertices.size() / 6))
                    {
                        throw std::runtime_error(
                            "OBJ vertex index out of range"
                        );
                    }

                    face.push_back(static_cast<unsigned int>(index));
                }

                if (face.size() < 3)
                    throw std::runtime_error(
                        "OBJ face has fewer than 3 vertices"
                    );

                // Triangulate polygon using a triangle fan
                for (size_t i = 1; i + 1 < face.size(); i++)
                {
                    indices.push_back(face[0]);
                    indices.push_back(face[i]);
                    indices.push_back(face[i + 1]);
                }
            }
        }

        return Mesh(vertices, indices);
    }

private:
    static int parseIndex(
        const std::string& token,
        size_t vertexCount
    )
    {
        // OBJ indices start at 1.
        // Negative indices are relative to the end.
        int index = std::stoi(token);

        if (index > 0)
            return index - 1;

        if (index < 0)
            return static_cast<int>(vertexCount) + index;

        throw std::runtime_error(
            "OBJ vertex index cannot be zero"
        );
    }
};
