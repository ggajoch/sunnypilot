#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5306988874939545175);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_518578008553507047);
void pose_H_mod_fun(double *state, double *out_3953119788749238013);
void pose_f_fun(double *state, double dt, double *out_6639223825556930224);
void pose_F_fun(double *state, double dt, double *out_3550833905068371451);
void pose_h_4(double *state, double *unused, double *out_5118073776947995209);
void pose_H_4(double *state, double *unused, double *out_1422954492042885335);
void pose_h_10(double *state, double *unused, double *out_1599682732228613144);
void pose_H_10(double *state, double *unused, double *out_7908618971980184741);
void pose_h_13(double *state, double *unused, double *out_6569570425351447870);
void pose_H_13(double *state, double *unused, double *out_6187676716273815594);
void pose_h_14(double *state, double *unused, double *out_4549836210867354340);
void pose_H_14(double *state, double *unused, double *out_2540286364296599194);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}