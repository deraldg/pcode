
#include "adapters/cli_index_adapters.hpp"
#include <iostream>

namespace idx::cli {

static void say(const std::string& s) { std::cout << s << std::endl; }

void cmd_INDEX_ON(IndexCatalog& cat, const std::string& exprOrField, const std::string& tagName, const std::string& filePath) {
    IdxTagMeta meta{tagName, exprOrField, filePath, true, false};
    auto st = buildTag(cat, meta);
    say(std::string("INDEX: ") + to_string(st));
}

void cmd_OPEN_INDEX(IndexCatalog& cat, const std::string& tagName) {
    auto st = openTag(cat, tagName);
    say(std::string("OPEN INDEX: ") + to_string(st));
}

void cmd_REINDEX(IndexCatalog& cat, const std::string& tagName) {
    auto st = reindex(cat, tagName);
    say(std::string("REINDEX: ") + to_string(st));
}

void cmd_SET_ORDER(IndexCatalog& cat, const std::string& tagNameOrZero) {
    if (tagNameOrZero == "0") {
        clearActiveTag(cat);
        say("SET ORDER TO 0 (cleared).");
        return;
    }
    auto st = setActiveTag(cat, tagNameOrZero);
    say(std::string("SET ORDER: ") + to_string(st));
}

void cmd_SEEK(IndexCatalog& cat, const std::string& key) {
    idx::recno_t rec = 0;
    auto st = seek(cat, key, rec);
    if (st == IdxStatus::OK) {
        say("SEEK OK: RECNO=" + std::to_string(rec));
    } else {
        say(std::string("SEEK: ") + to_string(st));
    }
}

void cmd_TOP(IndexCatalog& cat) {
    auto st = top(cat);
    say(std::string("TOP: ") + to_string(st));
}

void cmd_BOTTOM(IndexCatalog& cat) {
    auto st = bottom(cat);
    say(std::string("BOTTOM: ") + to_string(st));
}

void cmd_SKIP(IndexCatalog& cat, int delta) {
    auto st = skip(cat, delta);
    say(std::string("SKIP: ") + to_string(st));
}

} // namespace idx::cli
