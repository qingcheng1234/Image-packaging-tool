#ifndef ANALYZE_HPP
#define ANALYZE_HPP

#include <string>
#include <SFML/Graphics.hpp>

// 加载指定 DAT 文件中的图片到 Texture
bool getImage(const std::string& datFilename, const std::string& imageName, sf::Texture& outTexture);

// 按索引加载 DAT 文件中的图片到 Texture
bool getImage(const std::string& datFilename, int index, sf::Texture& outTexture);

// 直接获取 Texture（按名称）
sf::Texture getImage(const std::string& datFilename, const std::string& imageName);

// 直接获取 Texture（按索引）
sf::Texture getImage(const std::string& datFilename, int index);

#endif // ANALYZE_HPP