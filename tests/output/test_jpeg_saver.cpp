#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <stdexcept>
#include <string>

#include "colour/colour.h"
#include "image/image.h"
#include "output/jpeg_saver.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// JPEG loses detail to save space, so colours come back close, not exact.
static const int jpegTolerance = 8;

struct Rgb {
    int r;
    int g;
    int b;
};

static Rgb pixelAt(const unsigned char* bytes, int width, int column, int row) {
    int index = (row * width + column) * 3;
    return Rgb{bytes[index], bytes[index + 1], bytes[index + 2]};
}

static void requireNear(const Rgb& actual, int r, int g, int b) {
    REQUIRE(std::abs(actual.r - r) <= jpegTolerance);
    REQUIRE(std::abs(actual.g - g) <= jpegTolerance);
    REQUIRE(std::abs(actual.b - b) <= jpegTolerance);
}

TEST_CASE("a JPEG file can be read back, with its size and colour", "[jpeg]") {
    Image image(8, 8);
    for (int row = 0; row < 8; row++) {
        for (int column = 0; column < 8; column++) {
            image.setPixel(column, row, Colour(1, 0.5, 0));
        }
    }

    JpegSaver saver;
    saver.save(image, "test_jpeg_saver.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* bytes = stbi_load("test_jpeg_saver.jpg", &width, &height, &channels, 3);
    REQUIRE(bytes != nullptr);
    REQUIRE(width == 8);
    REQUIRE(height == 8);
    requireNear(pixelAt(bytes, width, 0, 0), 255, 128, 0);
    requireNear(pixelAt(bytes, width, 7, 7), 255, 128, 0);
    stbi_image_free(bytes);
}

// The top half red and the bottom half blue, 8 rows each: one JPEG block per colour.
TEST_CASE("a JPEG file holds the rows from the top", "[jpeg]") {
    Image image(16, 16);
    for (int row = 0; row < 16; row++) {
        for (int column = 0; column < 16; column++) {
            image.setPixel(column, row, row < 8 ? Colour(1, 0, 0) : Colour(0, 0, 1));
        }
    }

    JpegSaver saver;
    saver.save(image, "test_jpeg_rows.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* bytes = stbi_load("test_jpeg_rows.jpg", &width, &height, &channels, 3);
    REQUIRE(bytes != nullptr);
    requireNear(pixelAt(bytes, width, 0, 0), 255, 0, 0);
    requireNear(pixelAt(bytes, width, 0, 15), 0, 0, 255);
    stbi_image_free(bytes);
}

TEST_CASE("saving a JPEG where it can't be written throws", "[jpeg]") {
    JpegSaver saver;

    REQUIRE_THROWS_AS(saver.save(Image(2, 2), "no/such/folder/image.jpg"), std::runtime_error);
}
