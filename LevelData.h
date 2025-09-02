#pragma once
#include <string>
#include <vector>
#include <cstdint>

// Represents an object placed in the level by a designer
// Represents an object placed in the level by a designer
struct GameObject {
    std::string name;
    std::string meshId;
    float position[3];
    float rotation[3];
    float scale[3];

    // Default constructor required for std::vector::resize()
    GameObject() : name(""), meshId(""), position{ 0.0f, 0.0f, 0.0f },
        rotation{ 0.0f, 0.0f, 0.0f }, scale{ 1.0f, 1.0f, 1.0f } {
    }

    // Constructor for easy initialization
    GameObject(const std::string& n, const std::string& mesh,
        float px, float py, float pz,
        float rx, float ry, float rz,
        float sx, float sy, float sz)
        : name(n), meshId(mesh) {
        position[0] = px; position[1] = py; position[2] = pz;
        rotation[0] = rx; rotation[1] = ry; rotation[2] = rz;
        scale[0] = sx; scale[1] = sy; scale[2] = sz;
    }
};

// The main container for all level data
struct Level {
    std::string levelName;
    std::string author;
    uint32_t version;
    std::vector<GameObject> gameObjects;
};
