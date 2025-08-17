
#pragma once
#include "index_types.hpp"
#include "index_catalog.hpp"
#include "index_api.hpp"
#include <set>
#include <string>

namespace idx::hooks {

inline void on_append(IndexCatalog& cat, recno_t recno) { onAppend(cat, recno); }
inline void on_replace(IndexCatalog& cat, recno_t recno, const std::set<std::string>& changedFields) { onReplace(cat, recno, changedFields); }
inline void on_delete(IndexCatalog& cat, recno_t recno) { onDelete(cat, recno, true); }
inline void on_recall(IndexCatalog& cat, recno_t recno) { onDelete(cat, recno, false); }
inline void on_pack(IndexCatalog& cat) { onPack(cat); }
inline void on_zap(IndexCatalog& cat) { onZap(cat); }

} // namespace idx::hooks
