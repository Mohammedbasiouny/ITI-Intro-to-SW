# Testing Strategy

## Current State
- **Automated tests:** Not yet implemented. `make test` currently prints a notice and exits without running automated assertions.
- **Manual tests:** Test plans and test cases are tracked in `docs/testing/test-plan.md`, `docs/testing/test-cases.md`, and `tests/test-cases.md`.

## Expectations for Contributors
1. Every PR must compile cleanly with `make` (C++14, `-Wall -Wextra -Wpedantic`) once source files are populated.
2. Document how you tested your changes in the Pull Request template.
3. When automated unit tests are added, wire them into `make test` so GitHub Actions CI runs them automatically.
