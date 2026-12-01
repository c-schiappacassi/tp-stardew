#include "chat_prompt.h"

#include <algorithm>

namespace {
    constexpr std::size_t MAX_LENGTH = 100;
    constexpr std::size_t MAX_HISTORY = 20;
    constexpr char FIRST_PRINTABLE = 32;
    constexpr char LAST_PRINTABLE = 126;

    bool is_line_break(char c) { return c == '\n' || c == '\r' || c == '\t'; }

    bool is_printable(char c) { return c >= FIRST_PRINTABLE && c <= LAST_PRINTABLE; }

    std::string trim(const std::string& s) {
        const auto first = s.find_first_not_of(' ');
        if (first == std::string::npos) {
            return {};
        }
        const auto last = s.find_last_not_of(' ');
        return s.substr(first, last - first + 1);
    }
}

void ChatPrompt::reset() {
    current.clear();
    draft.clear();
    history_pos = history.size();
}

void ChatPrompt::clear() { current.clear(); }

void ChatPrompt::type(const std::string& typed) {
    for (const char c: typed) {
        if (current.size() >= MAX_LENGTH) {
            break;
        }
        if (is_printable(c)) {
            current.push_back(c);
        }
    }
}

void ChatPrompt::paste(const std::string& pasted) {
    std::string flat = pasted;
    std::replace_if(flat.begin(), flat.end(), is_line_break, ' ');
    type(flat);
}

void ChatPrompt::erase() {
    if (!current.empty()) {
        current.pop_back();
    }
}

void ChatPrompt::previous() {
    if (history.empty() || history_pos == 0) {
        return;
    }
    if (history_pos == history.size()) {
        draft = current;
    }
    --history_pos;
    current = history[history_pos];
}

void ChatPrompt::next() {
    if (history_pos >= history.size()) {
        return;
    }
    ++history_pos;
    current = (history_pos == history.size()) ? draft : history[history_pos];
}

std::optional<std::string> ChatPrompt::submit() {
    std::string text = trim(current);
    if (text.empty()) {
        return std::nullopt;
    }
    remember(text);
    return text;
}

const std::string& ChatPrompt::text() const { return current; }

void ChatPrompt::remember(const std::string& text) {
    if (!history.empty() && history.back() == text) {
        return;
    }
    history.push_back(text);
    if (history.size() > MAX_HISTORY) {
        history.erase(history.begin());
    }
}
