
# DotTalk++ Indexing Stub (Parallel Repo)

This repo provides a *parallel* indexing layer for DotTalk++ that preserves
legacy semantics (CLI verbs, mutation hooks) while using a **stub backend**.
You can merge it into your main repo later without losing any functionality.

## What it does now
- Accepts all indexing commands: `INDEX`, `OPENINDEX`, `REINDEX`, `ORDER`,
  `SEEK`, `TOP`, `BOTTOM`, `SKIP` (aliases `NIDX`/`PIDX` in mainline).
- Persists tag metadata in a JSON sidecar: `<table>.dti.json`.
- Logs what **would** happen on `APPEND/REPLACE/DELETE/RECALL/PACK/ZAP`.
- Falls back to sequential search for `SEEK`.
- Ships as a static library `index_stub` and a demo CLI `index_demo`.

## What it does *not* do yet
- No B-tree or CDX/NTX backend.
- No collation rules, range scans, or true ordered iteration.

## Build (Windows / MSVC)
```powershell
mkdir build; cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
.\Release\index_demo.exe
```

Inside the demo:
```
> INDEX UPPER(LAST) LASTNAME students.cdx
> ORDER LASTNAME
> SEEK SMITH
> TAGS
> STATUS
> QUIT
```

## Merge later
See `docs/MERGE_GUIDE.md` for step-by-step integration into your main repo.
