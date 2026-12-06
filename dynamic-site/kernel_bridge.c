#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "cos_alg.h"
#include "cos_atsw.h"
#include "cos_rat.h"
#include "cos_status.h"

int saem_kernel_rational(const char *operation, const char *left_text,
                         const char *right_text, char *out, size_t out_capacity) {
  CosRat left;
  CosRat right;
  CosRat result;
  CosStatus status;
  char formatted[64];

  if (operation == NULL || left_text == NULL || right_text == NULL ||
      out == NULL || out_capacity == 0U) {
    return COS_E_INVALID;
  }

  status = cos_rat_parse((const uint8_t *)left_text, strlen(left_text), &left);
  if (status != COS_OK) return status;
  status = cos_rat_parse((const uint8_t *)right_text, strlen(right_text), &right);
  if (status != COS_OK) return status;

  if (strcmp(operation, "add") == 0) {
    status = cos_rat_add(left, right, &result);
  } else if (strcmp(operation, "subtract") == 0) {
    status = cos_rat_sub(left, right, &result);
  } else if (strcmp(operation, "multiply") == 0) {
    status = cos_rat_mul(left, right, &result);
  } else if (strcmp(operation, "divide") == 0) {
    status = cos_rat_div(left, right, &result);
  } else {
    return COS_E_UNKNOWN;
  }
  if (status != COS_OK) return status;

  const size_t length = cos_rat_format(result, formatted, sizeof formatted);
  if (length == 0U || length >= out_capacity) return COS_E_RANGE;
  memcpy(out, formatted, length + 1U);
  return COS_OK;
}

int saem_kernel_algebra_norm(uint32_t level, const char *const *component_text,
                             size_t count, char *out, size_t out_capacity) {
  const uint32_t dimension = cos_alg_dim(level);
  CosAlg value;
  CosRat norm;
  CosStatus status;
  char formatted[64];

  if (dimension == 0U || component_text == NULL || count == 0U ||
      count > dimension || out == NULL || out_capacity == 0U) {
    return COS_E_INVALID;
  }

  cos_alg_zero(&value);
  for (size_t i = 0; i < count; ++i) {
    if (component_text[i] == NULL) return COS_E_INVALID;
    status = cos_rat_parse((const uint8_t *)component_text[i],
                           strlen(component_text[i]), &value.c[i]);
    if (status != COS_OK) return status;
  }

  status = cos_alg_norm2(level, &value, &norm);
  if (status != COS_OK) return status;

  const size_t length = cos_rat_format(norm, formatted, sizeof formatted);
  if (length == 0U || length >= out_capacity) return COS_E_RANGE;
  memcpy(out, formatted, length + 1U);
  return COS_OK;
}

int saem_kernel_atsw_action(const char *const *mass_text,
                            const char *const *velocity_text,
                            const char *const *ds_text,
                            size_t count, char *out, size_t out_capacity) {
  CosAtswPoint points[COS_ATSW_MAX_POINTS];
  CosRat action;
  CosStatus status;
  char formatted[64];

  if (mass_text == NULL || velocity_text == NULL || ds_text == NULL ||
      count == 0U || count > COS_ATSW_MAX_POINTS ||
      out == NULL || out_capacity == 0U) {
    return COS_E_INVALID;
  }

  for (size_t i = 0; i < count; ++i) {
    if (mass_text[i] == NULL || velocity_text[i] == NULL ||
        ds_text[i] == NULL) {
      return COS_E_INVALID;
    }
    status = cos_rat_parse((const uint8_t *)mass_text[i],
                           strlen(mass_text[i]), &points[i].mass);
    if (status != COS_OK) return status;
    status = cos_rat_parse((const uint8_t *)velocity_text[i],
                           strlen(velocity_text[i]), &points[i].velocity);
    if (status != COS_OK) return status;
    status = cos_rat_parse((const uint8_t *)ds_text[i],
                           strlen(ds_text[i]), &points[i].ds);
    if (status != COS_OK) return status;
  }

  status = cos_atsw_action_eval(points, count, &action);
  if (status != COS_OK) return status;

  const size_t length = cos_rat_format(action, formatted, sizeof formatted);
  if (length == 0U || length >= out_capacity) return COS_E_RANGE;
  memcpy(out, formatted, length + 1U);
  return COS_OK;
}
