
#include "index/index_catalog.hpp"
#include "adapters/cli_index_adapters.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace idx;

int main() {
    std::cout << "Index Demo (stub backend). Type HELP for commands.\\n";

    IndexCatalog cat;
    // In your integration, pass the actual DBF path here.
    // We use a placeholder table path to produce a sidecar next to it.
    auto st = openIndexSet("data/students.dbf", cat);
    if (st != IdxStatus::OK) {
        std::cout << "openIndexSet failed: " << to_string(st) << "\\n";
    }

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) continue;

        if (cmd == "HELP") {
            std::cout << "Commands:\\n"
                      << "  INDEX <exprOrField> <tag> <file>\\n"
                      << "  OPENINDEX <tag>\\n"
                      << "  REINDEX [<tag>]\\n"
                      << "  ORDER <tag|0>\\n"
                      << "  SEEK <key>\\n"
                      << "  TOP | BOTTOM | SKIP <n>\\n"
                      << "  TAGS\\n"
                      << "  STATUS\\n"
                      << "  QUIT\\n";
        } else if (cmd == "INDEX") {
            std::string expr, tag, file;
            iss >> expr >> tag >> file;
            cli::cmd_INDEX_ON(cat, expr, tag, file);
        } else if (cmd == "OPENINDEX") {
            std::string tag; iss >> tag;
            cli::cmd_OPEN_INDEX(cat, tag);
        } else if (cmd == "REINDEX") {
            std::string tag; iss >> tag;
            cli::cmd_REINDEX(cat, tag);
        } else if (cmd == "ORDER") {
            std::string arg; iss >> arg;
            cli::cmd_SET_ORDER(cat, arg);
        } else if (cmd == "SEEK") {
            std::string key; iss >> key;
            cli::cmd_SEEK(cat, key);
        } else if (cmd == "TOP") {
            cli::cmd_TOP(cat);
        } else if (cmd == "BOTTOM") {
            cli::cmd_BOTTOM(cat);
        } else if (cmd == "SKIP") {
            int n=0; iss >> n;
            cli::cmd_SKIP(cat, n);
        } else if (cmd == "TAGS") {
            auto names = listTags(cat);
            std::cout << "Tags:" << (names.empty() ? " (none)" : "") << "\\n";
            for (auto& n : names) std::cout << "  " << n << "\\n";
        } else if (cmd == "STATUS") {
            std::cout << "hasIndex=" << (hasIndex(cat) ? "true" : "false")
                      << " dirtyIndex=" << (isDirty(cat) ? "true" : "false")
                      << " backendActive=" << (backendActive(cat) ? "true" : "false")
                      << " activeTag=" << (activeTag(cat) ? *activeTag(cat) : "(none)")
                      << "\\n";
        } else if (cmd == "QUIT") {
            break;
        } else {
            std::cout << "Unknown command. Type HELP.\\n";
        }
    }

    closeIndexSet(cat);
    return 0;
}
