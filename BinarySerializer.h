#pragma once
#include "LevelData.h"
#include <fstream>
#include <iostream>

namespace BinarySerializer {

    // Saves the level data to a compact binary format
    bool SaveToBinary(const Level& level, const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
            return false;
        }

        // Write header: 4-byte magic number "LVL1" to identify the file format
        const char magic[4] = { 'L', 'V', 'L', '1' };
        file.write(magic, sizeof(magic));

        // Write level metadata
        uint32_t nameLength = static_cast<uint32_t>(level.levelName.length());
        file.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
        file.write(level.levelName.c_str(), nameLength);

        uint32_t authorLength = static_cast<uint32_t>(level.author.length());
        file.write(reinterpret_cast<const char*>(&authorLength), sizeof(authorLength));
        file.write(level.author.c_str(), authorLength);

        file.write(reinterpret_cast<const char*>(&level.version), sizeof(level.version));

        // Write game objects
        uint32_t numObjects = static_cast<uint32_t>(level.gameObjects.size());
        file.write(reinterpret_cast<const char*>(&numObjects), sizeof(numObjects));

        for (const auto& obj : level.gameObjects) {
            // Write string lengths and data
            uint32_t nameLen = static_cast<uint32_t>(obj.name.length());
            file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
            file.write(obj.name.c_str(), nameLen);

            uint32_t meshLen = static_cast<uint32_t>(obj.meshId.length());
            file.write(reinterpret_cast<const char*>(&meshLen), sizeof(meshLen));
            file.write(obj.meshId.c_str(), meshLen);

            // Write raw float arrays (very efficient)
            file.write(reinterpret_cast<const char*>(obj.position), sizeof(obj.position));
            file.write(reinterpret_cast<const char*>(obj.rotation), sizeof(obj.rotation));
            file.write(reinterpret_cast<const char*>(obj.scale), sizeof(obj.scale));
        }

        file.close();
        return true;
    }

    // Loads the level data from the custom binary format
    bool LoadFromBinary(Level& level, const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file for reading: " << filename << std::endl;
            return false;
        }

        // Read and verify magic number
        char magic[4];
        file.read(magic, sizeof(magic));
        if (magic[0] != 'L' || magic[1] != 'V' || magic[2] != 'L' || magic[3] != '1') {
            std::cerr << "Error: Invalid file format or corrupted file." << std::endl;
            return false;
        }

        // Read level metadata
        uint32_t nameLength;
        file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
        level.levelName.resize(nameLength);
        file.read(&level.levelName[0], nameLength);

        uint32_t authorLength;
        file.read(reinterpret_cast<char*>(&authorLength), sizeof(authorLength));
        level.author.resize(authorLength);
        file.read(&level.author[0], authorLength);

        file.read(reinterpret_cast<char*>(&level.version), sizeof(level.version));

        // Read game objects
        uint32_t numObjects;
        file.read(reinterpret_cast<char*>(&numObjects), sizeof(numObjects));
        level.gameObjects.resize(numObjects);

        for (auto& obj : level.gameObjects) {
            // Read strings
            uint32_t nameLen;
            file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
            obj.name.resize(nameLen);
            file.read(&obj.name[0], nameLen);

            uint32_t meshLen;
            file.read(reinterpret_cast<char*>(&meshLen), sizeof(meshLen));
            obj.meshId.resize(meshLen);
            file.read(&obj.meshId[0], meshLen);

            // Read raw float arrays directly into struct members (very fast)
            file.read(reinterpret_cast<char*>(obj.position), sizeof(obj.position));
            file.read(reinterpret_cast<char*>(obj.rotation), sizeof(obj.rotation));
            file.read(reinterpret_cast<char*>(obj.scale), sizeof(obj.scale));
        }

        file.close();
        return true;
    }
}
