/* Bounded exact-rational ATSW action evaluation.
 *
 * This is the first ATSW kernel slice: a finite discrete action sum
 * A = sum(mass * velocity * ds), not a stationary-path or observer engine.
 * Counts outside 1..32, invalid rational operands, and arithmetic overflow
 * are refused.  On every error *out is left unchanged.
 */
#ifndef COS_ATSW_H
#define COS_ATSW_H
#include <stddef.h>

#include "cos_rat.h"
#include "cos_status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COS_ATSW_MAX_POINTS 32u

typedef struct CosAtswPoint {
  CosRat mass;
  CosRat velocity;
  CosRat ds;
} CosAtswPoint;

CosStatus cos_atsw_action_eval(const CosAtswPoint *points, size_t count, CosRat *out);

#ifdef __cplusplus
}
#endif
#endif
