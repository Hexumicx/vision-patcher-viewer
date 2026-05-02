#pragma once
#include <algorithm>
#include <cctype>
#include <string>

enum class ImageFormat { PNG, JPEG, BMP, UNKNOWN };

inline ImageFormat get_image_format(const std::string& filename) {
    auto pos = filename.find_last_of('.');
    if (pos == std::string::npos) return ImageFormat::UNKNOWN;
    std::string extension = filename.substr(pos + 1);
    std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (extension == "png") {
        return ImageFormat::PNG;
    } else if (extension == "jpg" || extension == "jpeg") {
        return ImageFormat::JPEG;
    } else if (extension == "bmp") {
        return ImageFormat::BMP;
    } else {
        return ImageFormat::UNKNOWN;
    }
}