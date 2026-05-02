#include <CLI/CLI.hpp>
#include <iostream>

#include "imageformat.hpp"
#include "patcher.hpp"
#include "stb_image.h"
#include "stb_image_write.h"

int main(int argc, char** argv) {
    CLI::App app("Image Patcher");
    std::string baseFile, outFile;
    app.add_option("base", baseFile, "Base image file")->required();
    app.add_option("output", outFile, "Output file")->required();

    int dims = 28;
    int height = 0;
    int width = 0;
    app.add_option("--dims", dims, "Patch dimensions (width height)");
    app.add_option("--height", height, "Patch height");
    app.add_option("--width", width, "Patch width");

    try {
        app.parse(argc, argv);

        if (height == 0) height = dims;
        if (width == 0) width = dims;

        int imageWidth = 0;
        int imageHeight = 0;
        int imageChannels = 0;

        unsigned char* pixels = stbi_load(baseFile.c_str(), &imageWidth, &imageHeight, &imageChannels, 4);
        if (!pixels) {
            std::cerr << "Failed to load image: " << stbi_failure_reason() << '\n';
            return 1;
        }

        std::cout << "Loaded image: " << imageWidth << " x " << imageHeight << ", channels: " << imageChannels << '\n';

        auto patchData = Patcher::apply_patch(pixels, imageWidth, imageHeight, width, height);

        int no_of_patches_x = (imageWidth + width - 1) / width;
        int no_of_patches_y = (imageHeight + height - 1) / height;
        int stride = no_of_patches_x * 4;

        ImageFormat format = get_image_format(outFile);
        int write_result = 0;
        switch (format) {
            case ImageFormat::PNG:
                write_result = stbi_write_png(outFile.c_str(), no_of_patches_x, no_of_patches_y, 4, patchData.get(), stride);
                break;
            case ImageFormat::JPEG:
                write_result = stbi_write_jpg(outFile.c_str(), no_of_patches_x, no_of_patches_y, 4, patchData.get(), 90);
                break;
            case ImageFormat::BMP:
                write_result = stbi_write_bmp(outFile.c_str(), no_of_patches_x, no_of_patches_y, 4, patchData.get());
                break;
            default:
                std::cerr << "Unsupported output format: " << outFile << '\n';
                stbi_image_free(pixels);
                return 1;
        }

        if (!write_result) {
            std::cerr << "Failed to write output image: " << outFile << '\n';
            stbi_image_free(pixels);
            return 1;
        }

        std::cout << "Wrote patch visualization: " << outFile << " (" << no_of_patches_x << " x " << no_of_patches_y << ")\n";

        stbi_image_free(pixels);

    } catch (const CLI::ParseError& e) {
        return app.exit(e);
    }

    return 0;
}
