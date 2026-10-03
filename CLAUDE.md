# CLAUDE.md

## AI Working Rules

- Read this file before making changes.
- Prefer modifying existing code over introducing new abstractions.
- Keep patches as small as possible.
- Preserve existing architecture and naming conventions.
- Do not rewrite unrelated code.
- Do not introduce new dependencies unless explicitly requested.
- Ask before making architectural changes.
- Search for existing implementations before creating new classes or helper functions.
- Do not reformat unrelated code.

## Coding Conventions
- Prefer RAII.
- Avoid raw new/delete.
- Prefer std::filesystem where Qt APIs are not required.
- Prefer const correctness.
- Prefer early returns.
- Follow the surrounding coding style.
- Keep functions focused.
- Avoid unnecessary virtual interfaces.
- Sort with simplest function possible. If necessary, sort with C++20 ranges using: `std::ranges::sort(range, comparator, projection)`, e.g. `std::ranges::sort(points, {}, &Point::x)`.
- to minimize ABI issues, interfaces should use Qt classes only eg. QString, QVector.

## Directories
- `plugin/<name>` - Source code for each plugin. Must be standalone from other plugins.