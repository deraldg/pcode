
#pragma once
#include "index_types.hpp"
#include <string>
#include <vector>

namespace idx {

// Initialize/load a catalog for a given DBF table.
// 'tablePath' is the absolute or logical path to the DBF; the sidecar
// path will be inferred by replacing extension with .dti.json
IdxStatus openIndexSet(const std::string& tablePath, IndexCatalog& out);

// Persist catalog (if changed) and release resources.
IdxStatus closeIndexSet(IndexCatalog& cat);

// Query
std::vector<std::string> listTags(const IndexCatalog& cat);
bool hasIndex(const IndexCatalog& cat);
bool isDirty(const IndexCatalog& cat);
bool backendActive(const IndexCatalog& cat);
std::optional<std::string> activeTag(const IndexCatalog& cat);

// Mutate catalog state
IdxStatus setActiveTag(IndexCatalog& cat, const std::string& tagName);
void clearActiveTag(IndexCatalog& cat);
void markDirty(IndexCatalog& cat, bool dirty);
void setBackendActive(IndexCatalog& cat, bool active);

// Internal helpers (used by API)
std::string inferSidecarPathFromTable(const std::string& tablePath);

} // namespace idx
