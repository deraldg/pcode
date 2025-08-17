
#include "index_api.hpp"
#include "index_catalog.hpp"
#include <iostream>

namespace idx {

static void log(const std::string& s) {
    std::cout << s << std::endl;
}

IdxStatus buildTag(IndexCatalog& cat, const IdxTagMeta& meta) {
    if (cat.tags.find(meta.tagName) != cat.tags.end()) {
        // overwrite allowed; could also return AlreadyExists
        log("[index] tag '" + meta.tagName + "' recorded (backend stub). Rebuild needed.");
    } else {
        log("[index] tag '" + meta.tagName + "' created (backend stub). Rebuild needed.");
    }
    cat.tags[meta.tagName] = meta;
    cat.hasIndex = true;
    cat.dirtyIndex = true;
    return IdxStatus::OK;
}

IdxStatus openTag(IndexCatalog& cat, const std::string& tagName) {
    if (cat.tags.find(tagName) == cat.tags.end()) return IdxStatus::NotFound;
    log("[index] tag '" + tagName + "' opened (backend stub).");
    return IdxStatus::OK;
}

IdxStatus closeTag(IndexCatalog& cat, const std::string& tagName) {
    if (cat.tags.find(tagName) == cat.tags.end()) return IdxStatus::NotFound;
    log("[index] tag '" + tagName + "' closed (backend stub).");
    return IdxStatus::OK;
}

IdxStatus dropTag(IndexCatalog& cat, const std::string& tagName) {
    if (cat.tags.erase(tagName) == 0) return IdxStatus::NotFound;
    log("[index] tag '" + tagName + "' dropped from catalog (backend stub).");
    if (cat.activeTag && *cat.activeTag == tagName) cat.activeTag.reset();
    if (cat.tags.empty()) cat.hasIndex = false;
    cat.dirtyIndex = true;
    return IdxStatus::OK;
}

IdxStatus reindex(IndexCatalog& cat, const std::string& tagName) {
    (void)tagName;
    log("[index] reindex requested but backend is stub; marked dirty.");
    cat.dirtyIndex = true;
    return IdxStatus::BackendMissing;
}

IdxStatus seek(IndexCatalog& cat, const std::string& key, recno_t& outRecno) {
    (void)key;
    // Sequential fallback demo: pretend we found record #1 if any records exist;
    // In real integration, you'd call into the table scan here.
    log("[index] seek via sequential fallback (backend stub).");
    outRecno = 1;
    return IdxStatus::OK;
}

IdxStatus top(IndexCatalog& cat) {
    (void)cat;
    log("[index] TOP (natural order; backend stub).");
    return IdxStatus::OK;
}

IdxStatus bottom(IndexCatalog& cat) {
    (void)cat;
    log("[index] BOTTOM (natural order; backend stub).");
    return IdxStatus::OK;
}

IdxStatus skip(IndexCatalog& cat, int delta) {
    (void)cat; (void)delta;
    log("[index] SKIP " + std::to_string(delta) + " (natural order; backend stub).");
    return IdxStatus::OK;
}

void onAppend(IndexCatalog& cat, recno_t recno) {
    log("[index] would add key(s) for recno " + std::to_string(recno) + " (append).");
    cat.dirtyIndex = true;
}

void onReplace(IndexCatalog& cat, recno_t recno, const std::set<std::string>& changedFields) {
    std::string f;
    bool first = true;
    for (auto& s : changedFields) {
        if (!first) f += ",";
        f += s;
        first = false;
    }
    log("[index] would update key(s) for recno " + std::to_string(recno) + " (fields: " + f + ").");
    cat.dirtyIndex = true;
}

void onDelete(IndexCatalog& cat, recno_t recno, bool deleted) {
    log(std::string("[index] would mark key for recno ") + std::to_string(recno) + " as deleted=" + (deleted ? "true" : "false") + ".");
    cat.dirtyIndex = true;
}

void onPack(IndexCatalog& cat) {
    log("[index] would rebuild all tags after PACK (backend stub).");
    cat.dirtyIndex = true;
}

void onZap(IndexCatalog& cat) {
    log("[index] would clear all keys after ZAP (backend stub).");
    cat.dirtyIndex = true;
}

} // namespace idx
