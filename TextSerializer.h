#pragma once
#include "LevelData.h"
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>

namespace TextSerializer {
    // Saves the level data to a human-readable JSON-like text format
    bool SaveToText(const Level& level, const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
            return false;
        }

        file << "{\n";
        file << "  \"levelName\": \"" << level.levelName << "\",\n";
        file << "  \"author\": \"" << level.author << "\",\n";
        file << "  \"version\": " << level.version << ",\n";
        file << "  \"gameObjects\": [\n";

        for (size_t i = 0; i < level.gameObjects.size(); ++i) {
            const auto& obj = level.gameObjects[i];
            file << "    {\n";
            file << "      \"name\": \"" << obj.name << "\",\n";
            file << "      \"meshId\": \"" << obj.meshId << "\",\n";
            file << "      \"position\": [" << obj.position[0] << ", " << obj.position[1] << ", " << obj.position[2] << "],\n";
            file << "      \"rotation\": [" << obj.rotation[0] << ", " << obj.rotation[1] << ", " << obj.rotation[2] << "],\n";
            file << "      \"scale\": [" << obj.scale[0] << ", " << obj.scale[1] << ", " << obj.scale[2] << "]\n";
            file << "    }";
            if (i < level.gameObjects.size() - 1) file << ",";
            file << "\n";
        }

        file << "  ]\n";
        file << "}";

        file.close();
        return true;
    }

    // A simple, non-robust loader for demonstration. In a real engine, you'd use a proper JSON parser.
    bool LoadFromText(Level& level, const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file for reading: " << filename << std::endl;
            return false;
        }

        level.gameObjects.clear(); // Clear any existing data
        std::string line;
        GameObject currentObject;
        bool inGameObjectsArray = false;
        bool readingObject = false;

        while (std::getline(file, line)) {
            // Trim leading/trailing whitespace from the line
            auto trim = [](std::string& s) {
                s.erase(0, s.find_first_not_of(" \t\r\n"));
                s.erase(s.find_last_not_of(" \t\r\n") + 1);
                };
            trim(line);

            if (line.find("\"gameObjects\": [") != std::string::npos) {
                inGameObjectsArray = true;
                continue;
            }

            if (!inGameObjectsArray) continue;

            if (line == "{") {
                readingObject = true;
                currentObject = GameObject(); // Reset to a default object
                continue;
            }
            else if (line == "}," || line == "}") {
                readingObject = false;
                level.gameObjects.push_back(currentObject);
                continue;
            }

            if (readingObject) {
                // Parse simple key-value pairs (this is a naive approach)
                if (line.find("\"name\"") != std::string::npos) {
                    size_t start = line.find(':', 0) + 1;
                    size_t quote1 = line.find('"', start);
                    size_t quote2 = line.find('"', quote1 + 1);
                    if (quote1 != std::string::npos && quote2 != std::string::npos) {
                        currentObject.name = line.substr(quote1 + 1, quote2 - quote1 - 1);
                    }
                }
                else if (line.find("\"meshId\"") != std::string::npos) {
                    size_t start = line.find(':', 0) + 1;
                    size_t quote1 = line.find('"', start);
                    size_t quote2 = line.find('"', quote1 + 1);
                    if (quote1 != std::string::npos && quote2 != std::string::npos) {
                        currentObject.meshId = line.substr(quote1 + 1, quote2 - quote1 - 1);
                    }
                }
                else if (line.find("\"position\"") != std::string::npos) {
                    size_t start = line.find('[', 0) + 1;
                    size_t end = line.find(']', start);
                    std::string arrayStr = line.substr(start, end - start);
                    sscanf_s(arrayStr.c_str(), "%f, %f, %f",
                        &currentObject.position[0],
                        &currentObject.position[1],
                        &currentObject.position[2]);
                }
                else if (line.find("\"rotation\"") != std::string::npos) {
                    size_t start = line.find('[', 0) + 1;
                    size_t end = line.find(']', start);
                    std::string arrayStr = line.substr(start, end - start);
                    sscanf_s(arrayStr.c_str(), "%f, %f, %f",
                        &currentObject.rotation[0],
                        &currentObject.rotation[1],
                        &currentObject.rotation[2]);
                }
                else if (line.find("\"scale\"") != std::string::npos) {
                    size_t start = line.find('[', 0) + 1;
                    size_t end = line.find(']', start);
                    std::string arrayStr = line.substr(start, end - start);
                    sscanf_s(arrayStr.c_str(), "%f, %f, %f",
                        &currentObject.scale[0],
                        &currentObject.scale[1],
                        &currentObject.scale[2]);
                }
            }
        }

        file.close();
        return true;
    }
}
