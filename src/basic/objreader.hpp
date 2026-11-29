
#pragma once

#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <format>
#include <unordered_map>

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

        // Vertex layout: position (xyz) + color (rgb) + normal (xyz)
        std::vector<float> positions;
        std::vector<float> normals;
        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        // Maps position/normal combinations to mesh vertex indices.
        std::unordered_map<std::string, unsigned int> vertexMap;

        while (std::getline(stream, line))
        {
            std::istringstream lineStream(line);
            std::string type;

            lineStream >> type;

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
                    throw std::runtime_error("Invalid OBJ vertex");

                // Optional vertex color
                lineStream >> r >> g >> b;

                positions.insert(positions.end(), {
                    x, y, z, r, g, b
                });
            }

            // Vertex normal
            else if (type == "vn")
            {
                float x, y, z;

                if (!(lineStream >> x >> y >> z))
                    throw std::runtime_error("Invalid OBJ normal");

                normals.insert(normals.end(), {
                    x, y, z
                });
            }

            // Face
            else if (type == "f")
            {
                std::vector<unsigned int> face;
                std::string token;

                while (lineStream >> token)
                {
                    int positionIndex = -1;
                    int normalIndex = -1;

                    // Parse v/vt/vn or v//vn or v
                    size_t firstSlash = token.find('/');
                    size_t secondSlash = token.find(
                        '/',
                        firstSlash == std::string::npos
                            ? firstSlash
                            : firstSlash + 1
                    );

                    std::string positionToken =
                        token.substr(0, firstSlash);

                    positionIndex = parseIndex(
                        positionToken,
                        positions.size() / 6
                    );

                    if (firstSlash != std::string::npos &&
                        secondSlash != std::string::npos &&
                        secondSlash + 1 < token.size())
                    {
                        normalIndex = parseIndex(
                            token.substr(secondSlash + 1),
                            normals.size() / 3
                        );
                    }

                    if (positionIndex < 0 ||
                        positionIndex >= static_cast<int>(positions.size() / 6))
                    {
                        throw std::runtime_error(
                            "OBJ vertex index out of range"
                        );
                    }

                    if (normalIndex < 0 &&
                        normalIndex != -1)
                    {
                        throw std::runtime_error(
                            "OBJ normal index out of range"
                        );
                    }

                    if (normalIndex >= static_cast<int>(normals.size() / 3))
                    {
                        throw std::runtime_error(
                            "OBJ normal index out of range"
                        );
                    }

                    // Each unique position/normal pair gets its own vertex.
                    std::string key = std::to_string(positionIndex) + "/" +
                                      std::to_string(normalIndex);

                    auto it = vertexMap.find(key);

                    if (it != vertexMap.end())
                    {
                        face.push_back(it->second);
                    }
                    else
                    {
                        unsigned int newIndex =
                            static_cast<unsigned int>(vertices.size() / 9);

                        // Position + color
                        for (int i = 0; i < 6; i++)
                            vertices.push_back(
                                positions[positionIndex * 6 + i]
                            );

                        // Normal
                        if (normalIndex >= 0)
                        {
                            for (int i = 0; i < 3; i++)
                                vertices.push_back(
                                    normals[normalIndex * 3 + i]
                                );
                        }
                        else
                        {
                            // Default normal when OBJ has no normals.
                            vertices.insert(
                                vertices.end(),
                                {0.0f, 0.0f, 0.0f}
                            );
                        }

                        vertexMap[key] = newIndex;
                        face.push_back(newIndex);
                    }
                }

                if (face.size() < 3)
                    throw std::runtime_error(
                        "OBJ face has fewer than 3 vertices"
                    );

                // Triangulate polygon using a triangle fan.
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
        size_t count
    )
    {
        int index = std::stoi(token);

        if (index > 0)
            return index - 1;

        if (index < 0)
            return static_cast<int>(count) + index;

        throw std::runtime_error(
            "OBJ index cannot be zero"
        );
    }
};
