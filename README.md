# Image Patcher

A C++ utility to visualize Vision Transformer (ViT) patch divisions in images.

## Features

- Load images in RGBA format using `stb_image`
- Divide images into non-overlapping patches and compute the average color per patch
- Output patch visualization in PNG, JPEG, or BMP format (auto-detected by file extension)
- Configurable patch dimensions with sensible defaults

## Quick Start

### Build

Configure (one-time):

```powershell
cmake -S . -B build
```

Build Release (optimized, recommended):

```powershell
cmake --build build --config Release
```

Or build Debug (with debug symbols):

```powershell
cmake --build build --config Debug
```

Both configurations coexist in the `build/` folder.

### Run

**Release version** (faster, smaller):

```powershell
build\Release\visualiser.exe input.jpg output.png
```

**Debug version** (with debug symbols):

```powershell
build\Debug\visualiser.exe input.jpg output.png
```

## Understanding the Output

The visualizer divides your image into patches (default 28×28) and computes the **average color** in each patch. This represents what a Vision Transformer (ViT) model "sees" at the patch level.

- **Good for:** Understanding spatial structure, object boundaries, color regions, general layout
- **Not good for:** Fine details, text, small patterns (these are lost in averaging)

## Example Use Cases

- Visualize ViT input for a 224×224 image with 14×14 patches:
  ```powershell
  build\Debug\visualiser.exe photo.jpg patches_14.png 14
  ```

- Create a coarser overview with 28×28 patches:
  ```powershell
  build\Debug\visualiser.exe photo.jpg patches_28.png 28
  ```

## Notes

- Edge patches are automatically handled (partial patches on boundaries use correct pixel counts)
- Output dimensions are `(imageWidth / patchSize) × (imageHeight / patchSize)` rounded up
- All images are loaded as RGBA internally; output reflects this color format
