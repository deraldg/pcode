
#include "sidecar_storage.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

namespace idx::sidecar {

// A tiny, schema-specific JSON reader/writer to avoid external deps.
// The schema is:
// {
//   "activeTag": "TAGNAME" | null,
//   "dirtyIndex": true|false,
//   "backendActive": false,
//   "tags": [
//      {"tagName":"LAST","exprOrField":"UPPER(LAST)","filePath":"students.cdx","ascending":true,"unique":false}
//   ]
// }

static std::string escape(const std::string& s) {
    std::string out;
    out.reserve(s.size()+4);
    for (char c : s) {
        switch (c) {
            case '\\\\': out += "\\\\\\\\"; break;
            case '\"': out += "\\\\\""; break;
            case '\\n': out += "\\\\n"; break;
            case '\\r': out += "\\\\r"; break;
            case '\\t': out += "\\\\t"; break;
            default: out += c; break;
        }
    }
    return out;
}

static void write_json(const std::string& path, const idx::IndexCatalog& cat) {
    std::ofstream f(path, std::ios::binary);
    f << "{\\n";
    f << "  \\\"activeTag\\\": ";
    if (cat.activeTag) f << "\\\"" << escape(*cat.activeTag) << "\\\"";
    else f << "null";
    f << ",\\n";
    f << "  \\\"dirtyIndex\\\": " << (cat.dirtyIndex ? "true" : "false") << ",\\n";
    f << "  \\\"backendActive\\\": " << (cat.backendActive ? "true" : "false") << ",\\n";
    f << "  \\\"tags\\\": [\\n";
    bool first = true;
    for (auto& kv : cat.tags) {
        auto& t = kv.second;
        if (!first) f << ",\\n";
        f << "    {\\\"tagName\\\":\\\"" << escape(t.tagName) << "\\\","
          << " \\\"exprOrField\\\":\\\"" << escape(t.exprOrField) << "\\\","
          << " \\\"filePath\\\":\\\"" << escape(t.filePath) << "\\\","
          << " \\\"ascending\\\":" << (t.ascending ? "true" : "false") << ","
          << " \\\"unique\\\":" << (t.unique ? "true" : "false") << "}";
        first = false;
    }
    f << "\\n  ]\\n";
    f << "}\\n";
}

static std::string slurp(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// Extremely naive "parser" that looks for keys by name.
// Sufficient for our controlled writer; not a general JSON parser.
static bool parse_bool(const std::string& s, const std::string& key, bool& out) {
    auto k = "\\\"" + key + "\\\"";
    auto pos = s.find(k);
    if (pos == std::string::npos) return false;
    pos = s.find(':', pos);
    if (pos == std::string::npos) return false;
    auto after = s.substr(pos+1);
    if (after.find("true") != std::string::npos) { out = true; return true; }
    if (after.find("false") != std::string::npos) { out = false; return true; }
    return false;
}

static bool parse_string_opt(const std::string& s, const std::string& key, std::optional<std::string>& out) {
    auto k = "\\\"" + key + "\\\"";
    auto pos = s.find(k);
    if (pos == std::string::npos) return false;
    pos = s.find(':', pos);
    if (pos == std::string::npos) return false;
    auto start = s.find('\"', pos+1);
    if (start == std::string::npos) { out.reset(); return true; }
    auto end = s.find('\"', start+1);
    if (end == std::string::npos) return false;
    out = s.substr(start+1, end-start-1);
    return true;
}

static bool parse_tags(const std::string& s, std::map<std::string, idx::IdxTagMeta>& tags) {
    tags.clear();
    // crude loop: find occurrences of {"tagName":"..."
    std::string needle = "\\\"tagName\\\":\\\"";
    size_t pos = 0;
    while (true) {
        auto p = s.find(needle, pos);
        if (p == std::string::npos) break;
        auto start = p + needle.size();
        auto end = s.find('\\\"', start);
        if (end == std::string::npos) break;
        std::string tagName = s.substr(start, end-start);

        idx::IdxTagMeta meta;
        meta.tagName = tagName;

        // exprOrField
        auto p2 = s.find("\\\"exprOrField\\\":\\\"", end);
        if (p2 != std::string::npos) {
            auto s2 = p2 + std::string("\\\"exprOrField\\\":\\\"").size();
            auto e2 = s.find('\\\"', s2);
            if (e2 != std::string::npos) meta.exprOrField = s.substr(s2, e2-s2);
        }
        // filePath
        auto p3 = s.find("\\\"filePath\\\":\\\"", end);
        if (p3 != std::string::npos) {
            auto s3 = p3 + std::string("\\\"filePath\\\":\\\"").size();
            auto e3 = s.find('\\\"', s3);
            if (e3 != std::string::npos) meta.filePath = s.substr(s3, e3-s3);
        }
        // ascending
        auto p4 = s.find("\\\"ascending\\\":", end);
        if (p4 != std::string::npos) {
            auto s4 = p4 + std::string("\\\"ascending\\\":").size();
            if (s.find("true", s4) < s.find(",", s4)) meta.ascending = true; else meta.ascending = false;
        }
        // unique
        auto p5 = s.find("\\\"unique\\\":", end);
        if (p5 != std::string::npos) {
            auto s5 = p5 + std::string("\\\"unique\\\":").size();
            if (s.find("true", s5) < s.find("}", s5)) meta.unique = true; else meta.unique = false;
        }

        tags[tagName] = meta;
        pos = end + 1;
    }
    return true;
}

IdxStatus load(const std::string& sidecarPath, IndexCatalog& cat) {
    if (!fs::exists(sidecarPath)) return IdxStatus::NotFound;
    try {
        auto j = slurp(sidecarPath);
        parse_string_opt(j, "activeTag", cat.activeTag);
        bool dirty=false, backend=false;
        parse_bool(j, "dirtyIndex", dirty);
        parse_bool(j, "backendActive", backend);
        cat.dirtyIndex = dirty;
        cat.backendActive = backend;
        parse_tags(j, cat.tags);
        cat.hasIndex = !cat.tags.empty();
        return IdxStatus::OK;
    } catch (...) {
        return IdxStatus::Invalid;
    }
}

IdxStatus save(const std::string& sidecarPath, const IndexCatalog& cat) {
    try {
        // ensure directory exists
        fs::path p(sidecarPath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
        write_json(sidecarPath, cat);
        return IdxStatus::OK;
    } catch (...) {
        return IdxStatus::IoError;
    }
}

} // namespace idx::sidecar
