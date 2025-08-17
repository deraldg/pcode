
#include "index_catalog.hpp"
#include "sidecar_storage.hpp"
#include <filesystem>

namespace fs = std::filesystem;

namespace idx {

static std::string replace_extension(const std::string& path, const std::string& newExt) {
    fs::path p(path);
    p.replace_extension(newExt);
    return p.string();
}

std::string inferSidecarPathFromTable(const std::string& tablePath) {
    // If table is /path/table.dbf -> sidecar is /path/table.dti.json
    return replace_extension(tablePath, ".dti.json");
}

IdxStatus openIndexSet(const std::string& tablePath, IndexCatalog& out) {
    out = IndexCatalog{}; // reset
    out.sidecarPath = inferSidecarPathFromTable(tablePath);
    // Attempt to load sidecar; if missing, that's OK.
    auto st = sidecar::load(out.sidecarPath, out);
    if (st == IdxStatus::OK || st == IdxStatus::NotFound) {
        return IdxStatus::OK;
    }
    return st;
}

IdxStatus closeIndexSet(IndexCatalog& cat) {
    // Always attempt to save; save decides if needed.
    return sidecar::save(cat.sidecarPath, cat);
}

std::vector<std::string> listTags(const IndexCatalog& cat) {
    std::vector<std::string> names;
    names.reserve(cat.tags.size());
    for (auto& kv : cat.tags) names.push_back(kv.first);
    return names;
}

bool hasIndex(const IndexCatalog& cat) { return cat.hasIndex && !cat.tags.empty(); }
bool isDirty(const IndexCatalog& cat) { return cat.dirtyIndex; }
bool backendActive(const IndexCatalog& cat) { return cat.backendActive; }

std::optional<std::string> activeTag(const IndexCatalog& cat) { return cat.activeTag; }

IdxStatus setActiveTag(IndexCatalog& cat, const std::string& tagName) {
    if (cat.tags.find(tagName) == cat.tags.end()) return IdxStatus::NotFound;
    cat.activeTag = tagName;
    return IdxStatus::OK;
}

void clearActiveTag(IndexCatalog& cat) { cat.activeTag.reset(); }

void markDirty(IndexCatalog& cat, bool dirty) { cat.dirtyIndex = dirty; }

void setBackendActive(IndexCatalog& cat, bool active) { cat.backendActive = active; }

} // namespace idx
