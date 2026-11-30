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
void car_err_fun(double *nom_x, double *delta_x, double *out_2405530066189337705);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4017261926876169036);
void car_H_mod_fun(double *state, double *out_5014949957743306691);
void car_f_fun(double *state, double dt, double *out_965007234396551962);
void car_F_fun(double *state, double dt, double *out_3530429657112269876);
void car_h_25(double *state, double *unused, double *out_6254843244066206374);
void car_H_25(double *state, double *unused, double *out_4238605890054007688);
void car_h_24(double *state, double *unused, double *out_4318731943751692242);
void car_H_24(double *state, double *unused, double *out_6464313674032876250);
void car_h_30(double *state, double *unused, double *out_5828306851341529381);
void car_H_30(double *state, double *unused, double *out_7291447842163927173);
void car_h_26(double *state, double *unused, double *out_6740151734809307147);
void car_H_26(double *state, double *unused, double *out_497102571179951464);
void car_h_27(double *state, double *unused, double *out_7793948748361716230);
void car_H_27(double *state, double *unused, double *out_8980532919745199532);
void car_h_29(double *state, double *unused, double *out_2759855830463312027);
void car_H_29(double *state, double *unused, double *out_6781216497849534989);
void car_h_28(double *state, double *unused, double *out_7616009273903502701);
void car_H_28(double *state, double *unused, double *out_6583128558790486053);
void car_h_31(double *state, double *unused, double *out_2393159767637704722);
void car_H_31(double *state, double *unused, double *out_4269251851930968116);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}