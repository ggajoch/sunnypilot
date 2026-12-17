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
void car_err_fun(double *nom_x, double *delta_x, double *out_1251410145807878782);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5121776439600095943);
void car_H_mod_fun(double *state, double *out_570451429638274826);
void car_f_fun(double *state, double dt, double *out_8016826278824348795);
void car_F_fun(double *state, double dt, double *out_6495081718461688813);
void car_h_25(double *state, double *unused, double *out_8359343557696808684);
void car_H_25(double *state, double *unused, double *out_5474143254822939666);
void car_h_24(double *state, double *unused, double *out_5985948431975382266);
void car_H_24(double *state, double *unused, double *out_6397029012295093849);
void car_h_30(double *state, double *unused, double *out_2626841751763854607);
void car_H_30(double *state, double *unused, double *out_7992476213330188293);
void car_h_26(double *state, double *unused, double *out_5231247072572552258);
void car_H_26(double *state, double *unused, double *out_8778669224583740267);
void car_h_27(double *state, double *unused, double *out_9143890663111080497);
void car_H_27(double *state, double *unused, double *out_8230673789195420106);
void car_h_29(double *state, double *unused, double *out_1250951168226557138);
void car_H_29(double *state, double *unused, double *out_8502707557644580477);
void car_h_28(double *state, double *unused, double *out_4301180142937625474);
void car_H_28(double *state, double *unused, double *out_3420308540575049903);
void car_h_31(double *state, double *unused, double *out_6541261421438644323);
void car_H_31(double *state, double *unused, double *out_5895925568374794697);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}