#pragma once

#include <expected>
#include <filesystem>
#include <string_view>
#include <vector>

namespace tst::application {

enum class data_loader_error {
    file_not_found,
    file_open_failed,
    file_read_failed,
    invalid_file
};

class data_loader {
public:
    data_loader() noexcept;
    data_loader(std::initializer_list<std::filesystem::path> path_list) noexcept;

    virtual ~data_loader() = default;

public:
    virtual std::expected<std::string, data_loader_error> load_text_file(const std::filesystem::path& path) const;
    virtual std::expected<std::vector<char>, data_loader_error> load_shader_bytecode(const std::filesystem::path& path) const;
    virtual std::optional<std::filesystem::path> find_file(const std::string_view name) const;
    virtual std::optional<std::filesystem::path> find_file(const std::filesystem::path& name) const;

public:
    void add_search_path(const std::filesystem::path path);

private:
    std::vector<std::filesystem::path> m_search_paths;
};

} // namespace tst::application