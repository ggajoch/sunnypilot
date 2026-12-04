#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6751738105388663101);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1387395741313330950);
void pose_H_mod_fun(double *state, double *out_1102113424080247275);
void pose_f_fun(double *state, double dt, double *out_9095500303112350637);
void pose_F_fun(double *state, double dt, double *out_7258872404196239380);
void pose_h_4(double *state, double *unused, double *out_5030416025014026213);
void pose_H_4(double *state, double *unused, double *out_1856274426134959882);
void pose_h_10(double *state, double *unused, double *out_768070111558259754);
void pose_H_10(double *state, double *unused, double *out_995504346869590219);
void pose_h_13(double *state, double *unused, double *out_1382076946436869049);
void pose_H_13(double *state, double *unused, double *out_8979838439257890805);
void pose_h_14(double *state, double *unused, double *out_9183257819797651244);
void pose_H_14(double *state, double *unused, double *out_5819515282474444411);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}