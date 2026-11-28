#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

#include <spdlog/spdlog.h>

class FileHandler{
    public:
    static std::string readFile(const std::filesystem::path& path)
    {
        spdlog::debug("Reading file: {}", path.string());

        // Check whether file exists
        if (!std::filesystem::exists(path)){
            spdlog::error( "File not found: '{}'", path.string() );
            throw std::runtime_error( "File not found: " + path.string() );
        }

        // Check whether it is actually a file
        if (!std::filesystem::is_regular_file(path)){
            spdlog::error("Path is not a regular file: '{}'", path.string() );
            throw std::runtime_error("Invalid file path: " + path.string() );
        }

        // Open file
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open()){
            spdlog::error("Failed to open file: '{}'", path.string());
            throw std::runtime_error("Failed to open file: " + path.string());
        }

        // Read file
        std::stringstream buffer;
        buffer << file.rdbuf();

        if (file.bad())
        {
            spdlog::error("Error while reading file: '{}'", path.string() );
            throw std::runtime_error("Failed while reading file: " + path.string());
        }

        spdlog::debug("Successfully read file: '{}' ({} bytes)", path.string(), buffer.str().size() );

        return buffer.str();
    }
};
