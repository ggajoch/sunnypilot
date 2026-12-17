#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7592824953809777490);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_456517535878658965);
void pose_H_mod_fun(double *state, double *out_2068862402385641051);
void pose_f_fun(double *state, double dt, double *out_1152643037574636004);
void pose_F_fun(double *state, double dt, double *out_2871506608417981660);
void pose_h_4(double *state, double *unused, double *out_4111507183774269852);
void pose_H_4(double *state, double *unused, double *out_6669333829697348087);
void pose_h_10(double *state, double *unused, double *out_4450495605277066081);
void pose_H_10(double *state, double *unused, double *out_4073570283606264245);
void pose_h_13(double *state, double *unused, double *out_793893654735412725);
void pose_H_13(double *state, double *unused, double *out_4166779035695502600);
void pose_h_14(double *state, double *unused, double *out_7083587447686540129);
void pose_H_14(double *state, double *unused, double *out_3586545397401975791);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}