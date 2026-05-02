# Usage Examples

Build first (from project root):

```powershell
cmake -S . -B build
cmake --build build --config Release
```

(Use `--config Debug` if you prefer debug symbols and slower execution.)

## Basic Patch Visualization

Visualize an image with default 28×28 patches (Release):

```powershell
build\Release\visualiser.exe examples/photo.jpg examples/patches_output.png
```

Or use Debug:

```powershell
build\Debug\visualiser.exe examples/photo.jpg examples/patches_output.png
```

## Custom Patch Sizes

Finer detail with 14×14 patches (what a ViT may use for 224×224 input):

```powershell
build\Release\visualiser.exe examples/photo.jpg examples/patches_14x14.png 14
```

Coarser overview with 56×56 patches:

```powershell
build\Release\visualiser.exe examples/photo.jpg examples/patches_56x56.png 56
```

Set width and height independently:

```powershell
build\Release\visualiser.exe examples/photo.jpg examples/patches_custom.png --width 32 --height 16
```

## Output Formats

Output format is auto-detected from file extension:

```powershell
# PNG (lossless)
build\Release\visualiser.exe photo.jpg output.png

# JPEG (lossy, quality 90)
build\Release\visualiser.exe photo.jpg output.jpg

# BMP (uncompressed)
build\Release\visualiser.exe photo.jpg output.bmp
```

## Tips

- Upscale the output with nearest-neighbor for better visibility (preserves patch boundaries)
- Use small patch sizes (14–28) to match typical Vision Transformer models
- Remember: the visualization shows **average color per patch**, not fine details

