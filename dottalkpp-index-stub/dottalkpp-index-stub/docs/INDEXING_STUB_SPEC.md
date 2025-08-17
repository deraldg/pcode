
# INDEXING_STUB_SPEC

## API Surface
- Catalog lifecycle: `openIndexSet`, `closeIndexSet`
- Tag ops: `buildTag`, `openTag`, `closeTag`, `dropTag`, `reindex`
- Navigation: `seek`, `top`, `bottom`, `skip`
- Mutation hooks: `onAppend`, `onReplace`, `onDelete`, `onPack`, `onZap`
- Catalog state: `listTags`, `setActiveTag`, `activeTag`, `hasIndex`, `isDirty`

## Persistence
Sidecar JSON (e.g., `students.dti.json`):
```json
{
  "activeTag": "LASTNAME",
  "dirtyIndex": true,
  "backendActive": false,
  "tags": [
    {"tagName":"LASTNAME", "exprOrField":"UPPER(LAST)", "filePath":"students.cdx", "ascending":true, "unique":false}
  ]
}
```

## Behavior
- All commands succeed with helpful messages.
- `SEEK` falls back to sequential with a one-line notice.
- Hooks only set `dirtyIndex` and log in stub mode.
