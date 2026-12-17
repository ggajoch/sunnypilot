#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8308966010703051341);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5641183388314182854);
void pose_H_mod_fun(double *state, double *out_5450245624713800926);
void pose_f_fun(double *state, double dt, double *out_3086197872035989095);
void pose_F_fun(double *state, double dt, double *out_2781433355646740761);
void pose_h_4(double *state, double *unused, double *out_8921797872428280738);
void pose_H_4(double *state, double *unused, double *out_7843980063956669955);
void pose_h_10(double *state, double *unused, double *out_3305251723608119534);
void pose_H_10(double *state, double *unused, double *out_6998609095998593428);
void pose_h_13(double *state, double *unused, double *out_1651224933631715290);
void pose_H_13(double *state, double *unused, double *out_6769008546450357637);
void pose_h_14(double *state, double *unused, double *out_3907015574426392504);
void pose_H_14(double *state, double *unused, double *out_7519975577457509365);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}