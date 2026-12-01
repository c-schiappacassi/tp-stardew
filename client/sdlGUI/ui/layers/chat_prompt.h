#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

class ChatPrompt {
private:
    std::string current;
    std::vector<std::string> history;
    std::size_t history_pos = 0;
    std::string draft;

    void remember(const std::string& text);

public:
    void reset();
    void clear();

    void type(const std::string& typed);
    void paste(const std::string& pasted);
    void erase();

    void previous();
    void next();

    std::optional<std::string> submit();

    const std::string& text() const;
};
