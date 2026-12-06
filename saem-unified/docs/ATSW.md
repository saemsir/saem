# ATSW implementation status

## Verified first slice

The discrete-action slice is implemented in `core/c17/cos_atsw.h/.c`.

- API: `cos_atsw_action_eval()`
- Invariant: `A = sum(mass * velocity * ds)`
- Bounds: 1-32 points
- Arithmetic: exact `CosRat` operations
- Failure: invalid input or out-of-range arithmetic leaves `*out` unchanged
- Coverage: fixed boundary and overflow tests in `core/tests/c17_atsw_test.c`
- API bridge: `POST /api/v1/atsw/action`

This slice is a finite sum. It is not stationary-path search and does not claim
the full ATSW engine.

## Next slices

The later implementation stages remain separate and unimplemented:

1. exact null-vector interval and superposition;
2. observer-frame and worldline transforms;
3. WTM, RTM, STM, LTM, and TLM synchronization;
4. gate and journal integration;
5. independent oracle, mutation, and adversarial boundary tests for each stage.
