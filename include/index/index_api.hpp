
#pragma once
#include "index_types.hpp"
#include <string>
#include <set>

namespace idx {

// Build/register a tag; in stub mode we only persist metadata and mark dirty.
IdxStatus buildTag(IndexCatalog& cat, const IdxTagMeta& meta);

// Open/close an existing tag (mainly a no-op in stub, but validates presence)
IdxStatus openTag(IndexCatalog& cat, const std::string& tagName);
IdxStatus closeTag(IndexCatalog& cat, const std::string& tagName);
IdxStatus dropTag(IndexCatalog& cat, const std::string& tagName);

// Reindex tags (stub will mark dirty and report BackendMissing)
IdxStatus reindex(IndexCatalog& cat, const std::string& tagName /* empty for all */);

// Navigation — in stub we do sequential fallback; we only return status.
// outRecno is set when OK.
IdxStatus seek(IndexCatalog& cat, const std::string& key, recno_t& outRecno);
IdxStatus top(IndexCatalog& cat);
IdxStatus bottom(IndexCatalog& cat);
IdxStatus skip(IndexCatalog& cat, int delta);

// Mutation hooks — call these from data operations
void onAppend(IndexCatalog& cat, recno_t recno);
void onReplace(IndexCatalog& cat, recno_t recno, const std::set<std::string>& changedFields);
void onDelete(IndexCatalog& cat, recno_t recno, bool deleted);
void onPack(IndexCatalog& cat);
void onZap(IndexCatalog& cat);

} // namespace idx
