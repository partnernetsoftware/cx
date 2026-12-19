# Bootstrap Pin Evaluation (v0.5.139)

## Current State

- Pinned bootstrap (`build/bootstrap-pin.tsv`): `v0.5.137` (`cx.com` SHA-256 `2b79482024d9056fd0baa1e4f175942a393e4044be4aec4018768d9587ab0eda`)
- Gate policy (`tools/check-bootstrap-pin.cx`): `max_behind=2`
- Published candidate: `v0.5.138` (`cx.com` SHA-256 `5a3579ac8f516fb7542fbecab16e2de3639fb9712ab91eb441dcf2b281c67438`)

## Evaluation

- `v0.5.139` with `v0.5.137` has `behind = 2 <= max_behind (2)` and passes `check-bootstrap-pin` without modifying `build/bootstrap-pin.tsv` or relaxing `max_behind`.
- Keeping `v0.5.137` in `v0.5.139` avoids churn during the `v0.5.139` freeze window and retains the verified two-stage compatibility path for `__cxrt_*` / `__cxstd_*` runtime helpers.
- `v0.5.140` will hit `behind = 3 > max_behind (2)` if `v0.5.137` remains pinned; therefore `v0.5.140` must advance `build/bootstrap-pin.tsv` to `v0.5.138` (`5a3579ac8f516fb7542fbecab16e2de3639fb9712ab91eb441dcf2b281c67438`) or `v0.5.139` after `v0.5.139` is published.

## Decision

- Do not modify `build/bootstrap-pin.tsv` in `v0.5.139`.
- Do not relax `max_behind=2` in `tools/check-bootstrap-pin.cx`.
