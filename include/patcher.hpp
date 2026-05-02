#pragma once

#include <memory>

namespace Patcher {
std::unique_ptr<unsigned char[]> apply_patch(unsigned char* data, int imageWidth, int imageHeight, int patchWidth, int patchHeight);
}