#include "application/data_loader.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <string>
#include <string_view>
#include <vector>

using namespace tst::application;

class data_loader_test : public ::testing::Test {
protected:
    std::filesystem::path m_temp_dir;

    void SetUp() override {
        const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();

        m_temp_dir = std::filesystem::temp_directory_path() / ("data_loader_test_" + std::to_string(timestamp));

        std::error_code ec;
        std::filesystem::create_directories(m_temp_dir, ec);

        ASSERT_FALSE(ec);
    }

    void TearDown() override {
        std::error_code ec;
        std::filesystem::remove_all(m_temp_dir, ec);
    }

    void write_text_file(const std::filesystem::path& path, const std::string& contents) {
        std::error_code ec;

        std::filesystem::create_directories(path.parent_path(), ec);

        ASSERT_FALSE(ec);

        std::ofstream output(path, std::ios::binary);

        ASSERT_TRUE(output.is_open());

        output.write(contents.data(), static_cast<std::streamsize>(contents.size()));

        ASSERT_TRUE(output.good());
    }

    void write_binary_file(const std::filesystem::path& path, const std::vector<char>& contents) {
        std::error_code ec;

        std::filesystem::create_directories(path.parent_path(), ec);

        ASSERT_FALSE(ec);

        std::ofstream output(path, std::ios::binary);

        ASSERT_TRUE(output.is_open());

        if (!contents.empty()) {
            output.write(contents.data(), static_cast<std::streamsize>(contents.size()));
        }

        ASSERT_TRUE(output.good());
    }
};

// ------------------------------------------------------------
// Construction
// ------------------------------------------------------------

TEST_F(data_loader_test, default_construction) {
    data_loader loader;

    // The default constructor adds the current directory.
    const auto file = std::filesystem::current_path() / "data_loader_test_default.txt";

    write_text_file(file, "test");

    const auto result = loader.find_file(std::string_view{"data_loader_test_default.txt"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, std::filesystem::path("./") / "data_loader_test_default.txt");

    std::error_code ec;
    std::filesystem::remove(file, ec);
}

TEST_F(data_loader_test, construction_with_search_paths) {
    const auto file = m_temp_dir / "asset.txt";

    write_text_file(file, "test");

    data_loader loader({m_temp_dir});

    const auto result = loader.find_file(std::string_view{"asset.txt"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, construction_with_empty_search_paths) {
    data_loader loader({});

    EXPECT_FALSE(loader.find_file(std::string_view{"asset.txt"}).has_value());
}

// ------------------------------------------------------------
// Text loading
// ------------------------------------------------------------

TEST_F(data_loader_test, load_text_file_existing_file) {
    const auto file = m_temp_dir / "test.txt";

    write_text_file(file, "Hello, World!");

    data_loader loader;

    const auto result = loader.load_text_file(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, "Hello, World!");
}

TEST_F(data_loader_test, load_text_file_multiline_content) {
    const auto file = m_temp_dir / "multiline.txt";

    const std::string expected = "First line\n"
                                 "Second line\n"
                                 "Third line\n";

    write_text_file(file, expected);

    data_loader loader;

    const auto result = loader.load_text_file(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, expected);
}

TEST_F(data_loader_test, load_text_file_empty_file) {
    const auto file = m_temp_dir / "empty.txt";

    write_text_file(file, "");

    data_loader loader;

    const auto result = loader.load_text_file(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(result->empty());
}

TEST_F(data_loader_test, load_text_file_non_existing_file) {
    data_loader loader;

    const auto result = loader.load_text_file(m_temp_dir / "missing.txt");

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(result.error(), data_loader_error::file_open_failed);
}

// ------------------------------------------------------------
// Binary loading
// ------------------------------------------------------------

TEST_F(data_loader_test, load_shader_bytecode_existing_file) {
    const auto file = m_temp_dir / "shader.spv";

    const std::vector<char> expected = {'\x03', '\x02', '\x23', '\x07', '\x00', '\xFF', '\x80', '\x01'};

    write_binary_file(file, expected);

    data_loader loader;

    const auto result = loader.load_shader_bytecode(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, expected);
}

TEST_F(data_loader_test, load_shader_bytecode_empty_file) {
    const auto file = m_temp_dir / "empty.spv";

    write_binary_file(file, {});

    data_loader loader;

    const auto result = loader.load_shader_bytecode(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(result->empty());
}

TEST_F(data_loader_test, load_shader_bytecode_non_existing_file) {
    data_loader loader;

    const auto result = loader.load_shader_bytecode(m_temp_dir / "missing.spv");

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(result.error(), data_loader_error::file_open_failed);
}

// ------------------------------------------------------------
// File searching
// ------------------------------------------------------------

TEST_F(data_loader_test, find_file_existing_file) {
    const auto file = m_temp_dir / "texture.png";

    write_binary_file(file, {'\x01', '\x02'});

    data_loader loader({m_temp_dir});

    const auto result = loader.find_file(std::string_view{"texture.png"});  

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, find_file_non_existing_file) {
    data_loader loader({m_temp_dir});

    const auto result = loader.find_file(std::string_view{"missing.png"});  

    EXPECT_FALSE(result.has_value());
}

TEST_F(data_loader_test, find_file_searches_multiple_paths) {
    const auto first_dir = m_temp_dir / "first";
    const auto second_dir = m_temp_dir / "second";

    const auto file = second_dir / "shader.spv";

    write_binary_file(file, {'\x01'});

    data_loader loader({first_dir, second_dir});

    const auto result = loader.find_file(std::string_view{"shader.spv"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, find_file_first_search_path_wins) {
    const auto first_dir = m_temp_dir / "first";
    const auto second_dir = m_temp_dir / "second";

    const auto first_file = first_dir / "config.json";
    const auto second_file = second_dir / "config.json";

    write_text_file(first_file, "first");
    write_text_file(second_file, "second");

    data_loader loader({first_dir, second_dir});

    const auto result = loader.find_file(std::string_view{"config.json"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, first_file);
}

TEST_F(data_loader_test, find_file_accepts_absolute_path) {
    const auto file = m_temp_dir / "absolute.txt";

    write_text_file(file, "content");

    data_loader loader({m_temp_dir / "other"});

    const auto result = loader.find_file(file);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, find_file_directory_is_not_a_file) {
    const auto directory = m_temp_dir / "assets";

    std::error_code ec;
    std::filesystem::create_directories(directory, ec);

    ASSERT_FALSE(ec);

    data_loader loader({m_temp_dir});

    EXPECT_FALSE(loader.find_file(std::string_view{"assets"}).has_value());
}

TEST_F(data_loader_test, find_file_supports_nested_relative_paths) {
    const auto file = m_temp_dir / "shaders" / "vulkan" / "vertex.spv";

    write_binary_file(file, {'\x01', '\x02'});

    data_loader loader({m_temp_dir});

    const auto result = loader.find_file(std::string_view{"shaders/vulkan/vertex.spv"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

// ------------------------------------------------------------
// Search path management
// ------------------------------------------------------------

TEST_F(data_loader_test, add_search_path_finds_file_in_added_directory) {
    const auto search_dir = m_temp_dir / "added";
    const auto file = search_dir / "asset.dat";

    write_binary_file(file, {'\x10', '\x20'});

    data_loader loader;

    loader.add_search_path(search_dir);

    const auto result = loader.find_file(std::string_view{"asset.dat"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, add_search_path_preserves_search_order) {
    const auto first_dir = m_temp_dir / "first";
    const auto second_dir = m_temp_dir / "second";

    const auto first_file = first_dir / "asset.dat";
    const auto second_file = second_dir / "asset.dat";

    write_text_file(first_file, "first");
    write_text_file(second_file, "second");

    data_loader loader({first_dir});

    loader.add_search_path(second_dir);

    const auto result = loader.find_file(std::string_view{"asset.dat"});

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, first_file);
}

// ------------------------------------------------------------
// find_file overloads
// ------------------------------------------------------------

TEST_F(data_loader_test, find_file_string_view_overload) {
    const auto file = m_temp_dir / "asset.txt";

    write_text_file(file, "content");

    data_loader loader({m_temp_dir});

    const std::string_view filename = "asset.txt";

    const auto result = loader.find_file(filename);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}

TEST_F(data_loader_test, find_file_filesystem_path_overload) {
    const auto file = m_temp_dir / "asset.txt";

    write_text_file(file, "content");

    data_loader loader({m_temp_dir});

    const std::filesystem::path filename = "asset.txt";

    const auto result = loader.find_file(filename);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, file);
}
