/* First ATSW kernel slice: exact finite discrete action sums. */
#include <stdint.h>
#include <stdio.h>

#include "c17_check.h"
#include "cos_atsw.h"

static CosRat R(int64_t n, int64_t d) {
  CosRat r = {0, 1};
  (void)cos_rat_make(n, d, &r);
  return r;
}

static int eq(CosRat a, int64_t n, int64_t d) {
  return a.num == n && a.den == d;
}

int main(void) {
  CosSuite s = {"cos_atsw", 0, 0};
  CosAtswPoint points[COS_ATSW_MAX_POINTS];
  CosRat out;
  const CosRat sentinel = {123456789, 987654321};

  points[0].mass = R(2, 1);
  points[0].velocity = R(3, 1);
  points[0].ds = R(1, 2);
  points[1].mass = R(1, 1);
  points[1].velocity = R(4, 1);
  points[1].ds = R(1, 1);
  CK(&s, cos_atsw_action_eval(points, 2, &out) == COS_OK);
  CK(&s, eq(out, 7, 1));

  for (size_t i = 0; i < COS_ATSW_MAX_POINTS; ++i) {
    points[i].mass = R(1, 1);
    points[i].velocity = R(1, 1);
    points[i].ds = R(1, 1);
  }
  CK(&s, cos_atsw_action_eval(points, COS_ATSW_MAX_POINTS, &out) == COS_OK);
  CK(&s, eq(out, 32, 1));

  out = sentinel;
  CK(&s, cos_atsw_action_eval(NULL, 1, &out) == COS_E_INVALID);
  CK(&s, eq(out, 123456789, 987654321));
  CK(&s, cos_atsw_action_eval(points, 0, &out) == COS_E_INVALID);
  CK(&s, cos_atsw_action_eval(points, COS_ATSW_MAX_POINTS + 1u, &out) == COS_E_INVALID);
  CK(&s, eq(out, 123456789, 987654321));

  points[0].mass = (CosRat){1, 0};
  out = sentinel;
  CK(&s, cos_atsw_action_eval(points, 1, &out) == COS_E_INVALID);
  CK(&s, eq(out, 123456789, 987654321));

  points[0].mass = R(INT64_MAX, 1);
  points[0].velocity = R(2, 1);
  points[0].ds = R(1, 1);
  out = sentinel;
  CK(&s, cos_atsw_action_eval(points, 1, &out) == COS_E_RANGE);
  CK(&s, eq(out, 123456789, 987654321));

  return suite_done(&s);
}
