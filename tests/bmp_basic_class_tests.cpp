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

        std::size_t pos = 0;
        char c1, c2;

        while (file1.get(c1) && file2.get(c2)) {
            if (c1 != c2) {
                std::cout << "Mismatch at byte " << pos
                        << ": "
                        << static_cast<int>(static_cast<unsigned char>(c1))
                        << " != "
                        << static_cast<int>(static_cast<unsigned char>(c2))
                        << '\n';
                return false;
            }
            ++pos;
        }

        return true;
    }

} // namespace

TEST(LoadAndSave, LoadThenSave) {
    bmp::bmp file;
    std::ifstream in("../../tests/test_resources/test_1.bmp", std::ios::in | std::ios::binary);
    std::ofstream out("../../tests/test_resources/test_1_res.bmp", std::ios::out | std::ios::binary | std::ios::trunc);

    ASSERT_TRUE(in.is_open()) << "Cannot open input file";
    ASSERT_TRUE(out.is_open()) << "Cannot create output file";

    file.Load(in);
    file.Save(out);
    out.close();
    out.clear();
    in.close();
    EXPECT_TRUE(AreFilesEqual("../../tests/test_resources/test_1.bmp", "../../tests/test_resources/test_1_res.bmp"));
}