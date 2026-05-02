#include "patcher.hpp"

#include <memory>

namespace Patcher {
std::unique_ptr<unsigned char[]> apply_patch(unsigned char* data, int imageWidth, int imageHeight, int patchWidth, int patchHeight) {
    int no_of_patches_x = (imageWidth + patchWidth - 1) / patchWidth;
    int no_of_patches_y = (imageHeight + patchHeight - 1) / patchHeight;
    int patchdims = no_of_patches_x * no_of_patches_y;

    auto patchData_accum = std::make_unique<uint32_t[]>(patchdims * 4);
    std::fill(patchData_accum.get(), patchData_accum.get() + patchdims * 4, 0);

    for (int y = 0; y < imageHeight; y++) {
        for (int x = 0; x < imageWidth; x++) {
            int patchX = x / patchWidth;
            int patchY = y / patchHeight;
            int patchIndex = (patchY * no_of_patches_x + patchX) * 4;

            int pixelIndex = (y * imageWidth + x) * 4;
            unsigned char r = data[pixelIndex];
            unsigned char g = data[pixelIndex + 1];
            unsigned char b = data[pixelIndex + 2];
            unsigned char a = data[pixelIndex + 3];

            // Simple averaging for the patch color
            patchData_accum[patchIndex] += r;
            patchData_accum[patchIndex + 1] += g;
            patchData_accum[patchIndex + 2] += b;
            patchData_accum[patchIndex + 3] += a;
        }
    }

    auto patchData = std::make_unique<unsigned char[]>(patchdims * 4);
    std::fill(patchData.get(), patchData.get() + patchdims * 4, 0);

    for (int py = 0; py < no_of_patches_y; py++) {
        for (int px = 0; px < no_of_patches_x; px++) {
            int patchIndex = (py * no_of_patches_x + px) * 4;

            int actual_patch_w = (px + 1) * patchWidth > imageWidth ? imageWidth - px * patchWidth : patchWidth;
            int actual_patch_h = (py + 1) * patchHeight > imageHeight ? imageHeight - py * patchHeight : patchHeight;
            int actual_pixels_in_patch = actual_patch_w * actual_patch_h;

            patchData[patchIndex] = static_cast<unsigned char>(patchData_accum[patchIndex] / actual_pixels_in_patch);
            patchData[patchIndex + 1] = static_cast<unsigned char>(patchData_accum[patchIndex + 1] / actual_pixels_in_patch);
            patchData[patchIndex + 2] = static_cast<unsigned char>(patchData_accum[patchIndex + 2] / actual_pixels_in_patch);
            patchData[patchIndex + 3] = static_cast<unsigned char>(patchData_accum[patchIndex + 3] / actual_pixels_in_patch);
        }
    }

    return patchData;
}
}  // namespace Patcher
