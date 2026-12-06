#include <stddef.h>

#include "cos_atsw.h"
#include "cos_rat.h"
#include "cos_status.h"

CosStatus cos_atsw_action_eval(const CosAtswPoint *points, size_t count, CosRat *out) {
  CosRat total = {0, 1};

  if (points == NULL || out == NULL || count == 0u ||
      count > COS_ATSW_MAX_POINTS) {
    return COS_E_INVALID;
  }

  for (size_t i = 0; i < count; ++i) {
    CosRat product;
    CosRat segment;
    CosStatus status;

    if (!cos_rat_valid(points[i].mass) ||
        !cos_rat_valid(points[i].velocity) ||
        !cos_rat_valid(points[i].ds)) {
      return COS_E_INVALID;
    }

    status = cos_rat_mul(points[i].mass, points[i].velocity, &product);
    if (status != COS_OK) return status;
    status = cos_rat_mul(product, points[i].ds, &segment);
    if (status != COS_OK) return status;
    status = cos_rat_add(total, segment, &total);
    if (status != COS_OK) return status;
  }

  *out = total;
  return COS_OK;
}
