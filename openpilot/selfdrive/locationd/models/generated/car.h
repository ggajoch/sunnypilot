#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3758651492740632179);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4703709234513485343);
void car_H_mod_fun(double *state, double *out_8226974999541667901);
void car_f_fun(double *state, double dt, double *out_1819388275870456989);
void car_F_fun(double *state, double dt, double *out_8814330958155469954);
void car_h_25(double *state, double *unused, double *out_6941949141033415446);
void car_H_25(double *state, double *unused, double *out_305636966567808096);
void car_h_24(double *state, double *unused, double *out_804793284231902407);
void car_H_24(double *state, double *unused, double *out_3252288632234515040);
void car_h_30(double *state, double *unused, double *out_1415891704482392333);
void car_H_30(double *state, double *unused, double *out_4833333296695416294);
void car_h_26(double *state, double *unused, double *out_1861561749418745470);
void car_H_26(double *state, double *unused, double *out_4047140285441864320);
void car_h_27(double *state, double *unused, double *out_5774205339957273709);
void car_H_27(double *state, double *unused, double *out_2609739225511473077);
void car_h_29(double *state, double *unused, double *out_6517091537911617778);
void car_H_29(double *state, double *unused, double *out_4323101952381024110);
void car_h_28(double *state, double *unused, double *out_6601755172808230528);
void car_H_28(double *state, double *unused, double *out_9041243104258996932);
void car_h_31(double *state, double *unused, double *out_2864917455957594286);
void car_H_31(double *state, double *unused, double *out_4673348387675215796);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}