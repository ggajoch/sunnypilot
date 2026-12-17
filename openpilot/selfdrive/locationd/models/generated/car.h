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
void car_err_fun(double *nom_x, double *delta_x, double *out_2017922899018833702);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4479422011334054212);
void car_H_mod_fun(double *state, double *out_3798294288037541349);
void car_f_fun(double *state, double dt, double *out_7120675045612586321);
void car_F_fun(double *state, double dt, double *out_4821722635929928275);
void car_h_25(double *state, double *unused, double *out_4869901500362851289);
void car_H_25(double *state, double *unused, double *out_7264935112152041362);
void car_h_24(double *state, double *unused, double *out_1198216568549527561);
void car_H_24(double *state, double *unused, double *out_7180096882927001621);
void car_h_30(double *state, double *unused, double *out_4594707438078345400);
void car_H_30(double *state, double *unused, double *out_4265118620065893499);
void car_h_26(double *state, double *unused, double *out_3651197585176682965);
void car_H_26(double *state, double *unused, double *out_3523431793277985138);
void car_h_27(double *state, double *unused, double *out_131771767297994356);
void car_H_27(double *state, double *unused, double *out_6439881931866318410);
void car_h_29(double *state, double *unused, double *out_7631493489522678085);
void car_H_29(double *state, double *unused, double *out_3754887275751501315);
void car_h_28(double *state, double *unused, double *out_6267269750115854790);
void car_H_28(double *state, double *unused, double *out_8837286292821031889);
void car_h_31(double *state, double *unused, double *out_3626759180900888703);
void car_H_31(double *state, double *unused, double *out_7295581074029001790);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}