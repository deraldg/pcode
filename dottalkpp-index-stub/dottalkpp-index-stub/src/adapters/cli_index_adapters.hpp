
#pragma once
#include "index_types.hpp"
#include "index_catalog.hpp"
#include "index_api.hpp"
#include <string>

namespace idx::cli {

// Thin helpers a CLI can call. They print minimal messages and
// delegate to the index API. In your main app, wire your parser to these.
void cmd_INDEX_ON(IndexCatalog& cat, const std::string& exprOrField, const std::string& tagName, const std::string& filePath);
void cmd_OPEN_INDEX(IndexCatalog& cat, const std::string& tagName);
void cmd_REINDEX(IndexCatalog& cat, const std::string& tagName);
void cmd_SET_ORDER(IndexCatalog& cat, const std::string& tagNameOrZero);
void cmd_SEEK(IndexCatalog& cat, const std::string& key);
void cmd_TOP(IndexCatalog& cat);
void cmd_BOTTOM(IndexCatalog& cat);
void cmd_SKIP(IndexCatalog& cat, int delta);

} // namespace idx::cli
