
#pragma once
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <cstdint>

namespace idx {

using recno_t = std::uint32_t;

enum class IdxStatus {
    OK,
    NotFound,
    BackendMissing,
    AlreadyExists,
    Invalid,
    IoError
};

struct IdxTagMeta {
    std::string tagName;
    std::string exprOrField;     // key expression or field name
    std::string filePath;        // e.g. students.cdx (placeholder)
    bool ascending{true};
    bool unique{false};
};

struct IndexCatalog {
    bool hasIndex{false};
    bool dirtyIndex{false};
    bool backendActive{false};               // false for stub
    std::optional<std::string> activeTag;    // name of active tag
    std::map<std::string, IdxTagMeta> tags;  // tagName -> meta
    std::string sidecarPath;                 // e.g. data/students.dti.json
};

// light utility
inline const char* to_string(IdxStatus s) {
    switch (s) {
        case IdxStatus::OK: return "OK";
        case IdxStatus::NotFound: return "NotFound";
        case IdxStatus::BackendMissing: return "BackendMissing";
        case IdxStatus::AlreadyExists: return "AlreadyExists";
        case IdxStatus::Invalid: return "Invalid";
        case IdxStatus::IoError: return "IoError";
        default: return "Invalid";
    }
}

} // namespace idx
