#include <iostream>
#include <chrono>
#include "LevelData.h"
#include "TextSerializer.h"
#include "BinarySerializer.h"

int main() {
    std::cout << "--- Custom Binary Serialization Demo ---\n";
    std::cout << "This demo showcases the performance benefits of a custom binary format\n";
    std::cout << "over a text-based format for engine data files.\n\n";

    // Create a sample level with data a designer might create
    Level designTimeLevel;
    designTimeLevel.levelName = "Ancient_Ruins";
    designTimeLevel.author = "LevelDesignerJane";
    designTimeLevel.version = 1;

    // Populate with many objects to make the performance difference noticeable
    const int NUM_OBJECTS = 5000;
    std::cout << "Generating level with " << NUM_OBJECTS << " objects...\n";
    for (int i = 0; i < NUM_OBJECTS; ++i) {
        designTimeLevel.gameObjects.emplace_back(
            "Prop_" + std::to_string(i),        // name
            "rock_mesh",                        // meshId
            static_cast<float>(i), 0.0f, 0.0f,  // position
            0.0f, 0.0f, 0.0f,                  // rotation
            1.0f, 1.0f, 1.0f                   // scale
        );
    }

    // 1. Benchmark Text Serialization
    std::cout << "\n1. Text Serialization (JSON-like format)\n";
    auto startTextSave = std::chrono::high_resolution_clock::now();
    TextSerializer::SaveToText(designTimeLevel, "level_data.txt");
    auto endTextSave = std::chrono::high_resolution_clock::now();
    auto textSaveTime = std::chrono::duration_cast<std::chrono::microseconds>(endTextSave - startTextSave).count();
    std::cout << "   Save Time: " << textSaveTime << " microseconds\n";

    auto startTextLoad = std::chrono::high_resolution_clock::now();
    Level textLevel;
    bool loadSuccess = TextSerializer::LoadFromText(textLevel, "level_data.txt");
    auto endTextLoad = std::chrono::high_resolution_clock::now();
    auto textLoadTime = std::chrono::duration_cast<std::chrono::microseconds>(endTextLoad - startTextLoad).count();

    if (!loadSuccess) {
        std::cerr << "   Load Failed!\n";
    }
    else {
        std::cout << "   Load Time: " << textLoadTime << " microseconds\n";
        std::cout << "   Loaded Objects: " << textLevel.gameObjects.size() << "\n";
    }

    // 2. Benchmark Binary Serialization
    std::cout << "\n2. Binary Serialization (Custom LVL1 format)\n";
    auto startBinarySave = std::chrono::high_resolution_clock::now();
    BinarySerializer::SaveToBinary(designTimeLevel, "level_data.bin");
    auto endBinarySave = std::chrono::high_resolution_clock::now();
    auto binarySaveTime = std::chrono::duration_cast<std::chrono::microseconds>(endBinarySave - startBinarySave).count();
    std::cout << "   Save Time: " << binarySaveTime << " microseconds\n";

    auto startBinaryLoad = std::chrono::high_resolution_clock::now();
    Level binaryLevel;
    BinarySerializer::LoadFromBinary(binaryLevel, "level_data.bin");
    auto endBinaryLoad = std::chrono::high_resolution_clock::now();
    auto binaryLoadTime = std::chrono::duration_cast<std::chrono::microseconds>(endBinaryLoad - startBinaryLoad).count();
    std::cout << "   Load Time: " << binaryLoadTime << " microseconds\n";

    // 3. Calculate and display performance gains
    std::cout << "\n3. Performance Summary\n";
    std::cout << "   File Sizes:\n";
    std::cout << "   - Text file (.txt): ~" << 500 * NUM_OBJECTS << " bytes (est.)\n"; // Rough estimate
    std::cout << "   - Binary file (.bin): ~" << 100 * NUM_OBJECTS << " bytes (est.)\n"; // Rough estimate

    std::cout << "   Speed Improvement:\n";
    double saveRatio = static_cast<double>(textSaveTime) / binarySaveTime;
    double loadRatio = static_cast<double>(textLoadTime) / binaryLoadTime;
    std::cout << "   - Saving is " << saveRatio << "x faster with binary format.\n";
    std::cout << "   - Loading is " << loadRatio << "x faster with binary format.\n";

    std::cout << "\n--- Demo Complete ---\n";
    std::cout << "Binary serialization provides smaller file sizes and significantly faster\n";
    std::cout << "load times, which directly improves iteration times for designers and artists.\n";

    return 0;
}