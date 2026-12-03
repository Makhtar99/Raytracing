# 11. Save images as JPEG with stb_image_write

## Context

The screening room's preview tool only opens JPEG files, so `make run` must write a JPEG. Like PNG, JPEG is compressed, so we use a library rather than write the encoder ourselves.

LodePNG (ADR 8) only writes PNG. We compared:

- **libjpeg-turbo.** The reference library, and the fastest. Its API is in C and takes many calls to save one image, and it is not in our dev container.
- **stb_image_write.** One header, from the same repository as `stb_image`, which can read JPEG back. Public domain or MIT. Its API is in C, with a raw pointer to the bytes, and one call: `stbi_write_jpg(path, width, height, 3, bytes, quality)`.
- **TooJpeg.** One `.cpp` and one `.h` in C++, under the zlib licence. It writes JPEG only, so tests would need another library to read the file back.
- **Converting our PNG files with a tool.** No new code, but one more step and one more program to install for every user.

## Decision

We will save JPEG files with `stb_image_write`, from https://github.com/nothings/stb. CMake downloads it with `FetchContent`, like LodePNG, pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`, because stb has no releases. The tests read the files back with `stb_image`, from the same download.

Only `src/output/jpeg_saver.cpp` uses it, behind our interface `ImageSaver`, next to `PngSaver`. Its raw pointer stays inside that file. Quality is 95.

## Status

Accepted

## Consequences

- `make run` writes a JPEG the preview tool can open. PNG stays available through `PngSaver`.
- Adding the format took one new class: no existing saver or caller of `ImageSaver` changed. ADR 8's interface held.
- JPEG loses detail to save space, so a test can only check colours within a tolerance, not byte by byte as for PNG.
- The first configure downloads the stb repository, in the dev container and in CI. It is larger than the two headers we use.
- stb's headers trigger warnings with our flags, so CMake marks them as system headers: our warnings still apply to our own code.
- `PngSaver` and `JpegSaver` each turn an `Image` into bytes from 0 to 255. We accept this small duplication rather than change `PngSaver`, which works and is tested. A third format would be the time to share it.
