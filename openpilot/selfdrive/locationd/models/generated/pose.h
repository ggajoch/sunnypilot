#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3294933529312026479);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3531720301186452409);
void pose_H_mod_fun(double *state, double *out_4923233643560399897);
void pose_f_fun(double *state, double dt, double *out_3588493089974500185);
void pose_F_fun(double *state, double dt, double *out_677208966931675913);
void pose_h_4(double *state, double *unused, double *out_1246041245108343566);
void pose_H_4(double *state, double *unused, double *out_3325564600784543459);
void pose_h_10(double *state, double *unused, double *out_4731754967662417907);
void pose_H_10(double *state, double *unused, double *out_8368964190364220638);
void pose_h_13(double *state, double *unused, double *out_2287400446978281320);
void pose_H_13(double *state, double *unused, double *out_6537838426116876260);
void pose_h_14(double *state, double *unused, double *out_1609613484464194540);
void pose_H_14(double *state, double *unused, double *out_7288805457124027988);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}