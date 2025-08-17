
# MERGE_GUIDE

This guide shows how to integrate the indexing stub into your DotTalk++ main repo
without heavy refactors.

## 1. Add include/lib
- Copy `include/index/` into your repo's include path.
- Build/link `index_stub` (or copy `src/index` into your tree).

## 2. Table open/close wiring
In your table open/close functions (e.g., `DbArea::open/close`):
- Call `idx::openIndexSet(tablePath, area.indexCatalog);`
- Call `idx::closeIndexSet(area.indexCatalog);`

## 3. CLI verbs
Wire your parser to call the adapters:
- `INDEX ON <expr> TAG <tag> TO <file>` → `idx::cli::cmd_INDEX_ON(...)`
- `OPEN INDEX <tag>` → `idx::cli::cmd_OPEN_INDEX(...)`
- `REINDEX [<tag>]` → `idx::cli::cmd_REINDEX(...)`
- `SET ORDER TO <tag|0>` → `idx::cli::cmd_SET_ORDER(...)`
- `SEEK <key>` → `idx::cli::cmd_SEEK(...)`
- `TOP|BOTTOM|SKIP` → corresponding adapters

## 4. Mutation hooks
From your existing data operations:
- `APPEND` → `idx::hooks::on_append(cat, recno);`
- `REPLACE` → `idx::hooks::on_replace(cat, recno, changedFields);`
- `DELETE` → `idx::hooks::on_delete(cat, recno);`
- `RECALL` → `idx::hooks::on_recall(cat, recno);`
- `PACK` → `idx::hooks::on_pack(cat);`
- `ZAP`  → `idx::hooks::on_zap(cat);`

## 5. Feature flag (optional)
To disable the stub at runtime:
- Guard calls behind your own config flag, or
- Provide a compile definition `-DINDEX_STUB_DISABLED` and wrap the adapters.

## 6. Next steps
- Replace the stub with a real backend under the same API.
- Add key expression evaluation shared with your predicate engine.
- Implement ordered iteration in `top/bottom/skip` when index is active.
