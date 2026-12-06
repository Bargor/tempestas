#include "data_loader.h"

#include <fmt/format.h>
#include <fmt/printf.h>
#include <fstream>

namespace tst::application {

data_loader::data_loader() noexcept {
    m_search_paths.emplace_back("./");
}

data_loader::data_loader(std::initializer_list<std::filesystem::path> path_list) noexcept : m_search_paths(path_list) {
    m_search_paths.emplace_back("./");
}

std::expected<std::string, data_loader_error> data_loader::load_text_file(const std::filesystem::path& path) const {
    std::ifstream input(path, std::ios::in);

    if (!input) {
        return std::unexpected(data_loader_error::file_open_failed);
    }

    std::string contents{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};

    if (input.bad()) {
        return std::unexpected(data_loader_error::file_read_failed);
    }

    return contents;
}

std::expected<std::vector<char>, data_loader_error>
data_loader::load_shader_bytecode(const std::filesystem::path& path) const {
    std::ifstream input(path, std::ios::binary);

    if (!input.is_open()) {
        return std::unexpected(data_loader_error::file_open_failed);
    }

    std::vector<char> contents{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};

    if (input.bad()) {
        return std::unexpected(data_loader_error::file_read_failed);
    }

    return contents;
}

std::optional<std::filesystem::path> data_loader::find_file(const std::string_view name) const {
    return find_file(std::filesystem::path(name));
}

std::optional<std::filesystem::path> data_loader::find_file(const std::filesystem::path& name) const {
    for (const auto& path : m_search_paths) {
        const auto filename = path / name;
        std::error_code ec;

        if (std::filesystem::is_regular_file(filename, ec) && !ec) {
            return filename;
        }
    }
    return std::nullopt;
}

void data_loader::add_search_path(const std::filesystem::path path) {
    m_search_paths.emplace_back(std::move(path));
}

} // namespace tst::application