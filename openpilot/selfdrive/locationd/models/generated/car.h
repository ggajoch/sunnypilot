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
void car_err_fun(double *nom_x, double *delta_x, double *out_1115423845560536483);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_406424865286818282);
void car_H_mod_fun(double *state, double *out_4921631283137848945);
void car_f_fun(double *state, double dt, double *out_913208087171974875);
void car_F_fun(double *state, double dt, double *out_8740397280938676039);
void car_h_25(double *state, double *unused, double *out_326948285717538482);
void car_H_25(double *state, double *unused, double *out_5426965725338145657);
void car_h_24(double *state, double *unused, double *out_172883506908742386);
void car_H_24(double *state, double *unused, double *out_774066954513015769);
void car_h_30(double *state, double *unused, double *out_5828498910123121647);
void car_H_30(double *state, double *unused, double *out_5297626778194905587);
void car_h_26(double *state, double *unused, double *out_1638693611302648367);
void car_H_26(double *state, double *unused, double *out_6083819789448457561);
void car_h_27(double *state, double *unused, double *out_1023305580792957560);
void car_H_27(double *state, double *unused, double *out_3122863466394480676);
void car_h_29(double *state, double *unused, double *out_6739959676027714881);
void car_H_29(double *state, double *unused, double *out_5807858122509297771);
void car_h_28(double *state, double *unused, double *out_8705601573047901730);
void car_H_28(double *state, double *unused, double *out_725459105439767197);
void car_h_31(double *state, double *unused, double *out_7880548460365368368);
void car_H_31(double *state, double *unused, double *out_5457611687215106085);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}