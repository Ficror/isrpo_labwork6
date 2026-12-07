#include <fstream>
#include <algorithm>
#include <iterator>
#include <string>
#include <filesystem>

#include <gtest/gtest.h>

#include "bmp/bmp.hpp"

namespace {

    bool AreFilesEqual(const std::string& path1, const std::string& path2) {
        std::ifstream file1(path1, std::ios::binary);
        std::ifstream file2(path2, std::ios::binary);

        if (!file1.is_open() || !file2.is_open()) {
            return false;
        }

        return std::equal(
            std::istreambuf_iterator<char>(file1),
            std::istreambuf_iterator<char>(),
            std::istreambuf_iterator<char>(file2),
            std::istreambuf_iterator<char>()
        );
    }

} // namespace

TEST(LoadAndSave, LoadThenSave) {
    bmp::bmp file;
    for (std::size_t i = 1; i < 4; ++i) {
        std::ifstream in("../../tests/test_resources/test_" + std::to_string(i) + ".bmp", std::ios::in | std::ios::binary);
        std::ofstream out("../../tests/test_resources/test_" + std::to_string(i) + "_res.bmp", std::ios::out | std::ios::binary | std::ios::trunc);

        ASSERT_TRUE(in.is_open()) << "Cannot open input file";
        ASSERT_TRUE(out.is_open()) << "Cannot create output file";

        file.Load(in);
        file.Save(out);
        EXPECT_TRUE(AreFilesEqual("../../tests/test_resources/test_" + std::to_string(i) + ".bmp", "../../tests/test_resources/test_" + std::to_string(i) + "_res.bmp"));
    }
}