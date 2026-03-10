#include "Analyzer.hpp"
#include <fstream>
#include <vector>
#include <unordered_map>
#include <iostream>

// 辅助函数：读取 uint16
bool ReadUint16(std::ifstream& in, uint16_t& value) {
    in.read(reinterpret_cast<char*>(&value), 2);
    return in.good();
}

// 辅助函数：读取 uint32
bool ReadUint32(std::ifstream& in, uint32_t& value) {
    in.read(reinterpret_cast<char*>(&value), 4);
    return in.good();
}

// 加载并解析 DAT 文件
bool LoadDatFile(const std::string& filename, std::vector<std::pair<std::string, std::vector<uint8_t>>>& outImages) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return false;

    // 验证文件头 "GAMEFILE"
    const char MAGIC_HEADER[] = "GAMEFILE";
    char buffer[8];
    in.read(buffer, 8);
    if (!in.good() || std::string(buffer, 8) != std::string(MAGIC_HEADER, 8)) {
        in.close();
        return false;
    }

    // 读取图片数量
    uint32_t count;
    if (!ReadUint32(in, count)) { in.close(); return false; }
    if (count > 100000) { in.close(); return false; }

    // 逐个读取图片
    for (uint32_t i = 0; i < count; ++i) {
        uint16_t nameLen;
        if (!ReadUint16(in, nameLen)) break;
        if (nameLen == 0 || nameLen > 255) break;

        std::string name(nameLen, '\0');
        in.read(&name[0], nameLen);
        if (!in.good()) break;

        uint32_t dataLen;
        if (!ReadUint32(in, dataLen)) break;
        if (dataLen > 100 * 1024 * 1024) break; // 100MB 限制

        std::vector<uint8_t> data(dataLen);
        in.read(reinterpret_cast<char*>(data.data()), dataLen);
        if (!in.good()) break;

        outImages.emplace_back(name, std::move(data));
    }
    in.close();

    return !outImages.empty();
}

// 缓存管理
static std::unordered_map<std::string, std::vector<std::pair<std::string, std::vector<uint8_t>>>> g_LoadedFiles;

bool getImage(const std::string& datFilename, const std::string& imageName, sf::Texture& outTexture) {
    // 确保文件已加载
    if (g_LoadedFiles.find(datFilename) == g_LoadedFiles.end()) {
        if (!LoadDatFile(datFilename, g_LoadedFiles[datFilename])) {
            return false;
        }
    }

    const auto& images = g_LoadedFiles[datFilename];
    for (const auto& [name, data] : images) {
        if (name == imageName) {
            sf::Image image;
            if (image.loadFromMemory(data.data(), data.size())) {
                outTexture.loadFromImage(image);
                return true;
            }
        }
    }
    return false;
}

bool getImage(const std::string& datFilename, int index, sf::Texture& outTexture) {
    if (index < 0) return false;

    // 确保文件已加载
    if (g_LoadedFiles.find(datFilename) == g_LoadedFiles.end()) {
        if (!LoadDatFile(datFilename, g_LoadedFiles[datFilename])) {
            return false;
        }
    }

    const auto& images = g_LoadedFiles[datFilename];
    if (index < static_cast<int>(images.size())) {
        const auto& [name, data] = images[index];
        sf::Image image;
        if (image.loadFromMemory(data.data(), data.size())) {
            outTexture.loadFromImage(image);
            return true;
        }
    }
    return false;
}

sf::Texture getImage(const std::string& datFilename, const std::string& imageName) {
    sf::Texture texture;
    getImage(datFilename, imageName, texture);
    return texture;
}

sf::Texture getImage(const std::string& datFilename, int index) {
    sf::Texture texture;
    getImage(datFilename, index, texture);
    return texture;
}