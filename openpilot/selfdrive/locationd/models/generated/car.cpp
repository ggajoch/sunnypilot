#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1251410145807878782) {
   out_1251410145807878782[0] = delta_x[0] + nom_x[0];
   out_1251410145807878782[1] = delta_x[1] + nom_x[1];
   out_1251410145807878782[2] = delta_x[2] + nom_x[2];
   out_1251410145807878782[3] = delta_x[3] + nom_x[3];
   out_1251410145807878782[4] = delta_x[4] + nom_x[4];
   out_1251410145807878782[5] = delta_x[5] + nom_x[5];
   out_1251410145807878782[6] = delta_x[6] + nom_x[6];
   out_1251410145807878782[7] = delta_x[7] + nom_x[7];
   out_1251410145807878782[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5121776439600095943) {
   out_5121776439600095943[0] = -nom_x[0] + true_x[0];
   out_5121776439600095943[1] = -nom_x[1] + true_x[1];
   out_5121776439600095943[2] = -nom_x[2] + true_x[2];
   out_5121776439600095943[3] = -nom_x[3] + true_x[3];
   out_5121776439600095943[4] = -nom_x[4] + true_x[4];
   out_5121776439600095943[5] = -nom_x[5] + true_x[5];
   out_5121776439600095943[6] = -nom_x[6] + true_x[6];
   out_5121776439600095943[7] = -nom_x[7] + true_x[7];
   out_5121776439600095943[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_570451429638274826) {
   out_570451429638274826[0] = 1.0;
   out_570451429638274826[1] = 0.0;
   out_570451429638274826[2] = 0.0;
   out_570451429638274826[3] = 0.0;
   out_570451429638274826[4] = 0.0;
   out_570451429638274826[5] = 0.0;
   out_570451429638274826[6] = 0.0;
   out_570451429638274826[7] = 0.0;
   out_570451429638274826[8] = 0.0;
   out_570451429638274826[9] = 0.0;
   out_570451429638274826[10] = 1.0;
   out_570451429638274826[11] = 0.0;
   out_570451429638274826[12] = 0.0;
   out_570451429638274826[13] = 0.0;
   out_570451429638274826[14] = 0.0;
   out_570451429638274826[15] = 0.0;
   out_570451429638274826[16] = 0.0;
   out_570451429638274826[17] = 0.0;
   out_570451429638274826[18] = 0.0;
   out_570451429638274826[19] = 0.0;
   out_570451429638274826[20] = 1.0;
   out_570451429638274826[21] = 0.0;
   out_570451429638274826[22] = 0.0;
   out_570451429638274826[23] = 0.0;
   out_570451429638274826[24] = 0.0;
   out_570451429638274826[25] = 0.0;
   out_570451429638274826[26] = 0.0;
   out_570451429638274826[27] = 0.0;
   out_570451429638274826[28] = 0.0;
   out_570451429638274826[29] = 0.0;
   out_570451429638274826[30] = 1.0;
   out_570451429638274826[31] = 0.0;
   out_570451429638274826[32] = 0.0;
   out_570451429638274826[33] = 0.0;
   out_570451429638274826[34] = 0.0;
   out_570451429638274826[35] = 0.0;
   out_570451429638274826[36] = 0.0;
   out_570451429638274826[37] = 0.0;
   out_570451429638274826[38] = 0.0;
   out_570451429638274826[39] = 0.0;
   out_570451429638274826[40] = 1.0;
   out_570451429638274826[41] = 0.0;
   out_570451429638274826[42] = 0.0;
   out_570451429638274826[43] = 0.0;
   out_570451429638274826[44] = 0.0;
   out_570451429638274826[45] = 0.0;
   out_570451429638274826[46] = 0.0;
   out_570451429638274826[47] = 0.0;
   out_570451429638274826[48] = 0.0;
   out_570451429638274826[49] = 0.0;
   out_570451429638274826[50] = 1.0;
   out_570451429638274826[51] = 0.0;
   out_570451429638274826[52] = 0.0;
   out_570451429638274826[53] = 0.0;
   out_570451429638274826[54] = 0.0;
   out_570451429638274826[55] = 0.0;
   out_570451429638274826[56] = 0.0;
   out_570451429638274826[57] = 0.0;
   out_570451429638274826[58] = 0.0;
   out_570451429638274826[59] = 0.0;
   out_570451429638274826[60] = 1.0;
   out_570451429638274826[61] = 0.0;
   out_570451429638274826[62] = 0.0;
   out_570451429638274826[63] = 0.0;
   out_570451429638274826[64] = 0.0;
   out_570451429638274826[65] = 0.0;
   out_570451429638274826[66] = 0.0;
   out_570451429638274826[67] = 0.0;
   out_570451429638274826[68] = 0.0;
   out_570451429638274826[69] = 0.0;
   out_570451429638274826[70] = 1.0;
   out_570451429638274826[71] = 0.0;
   out_570451429638274826[72] = 0.0;
   out_570451429638274826[73] = 0.0;
   out_570451429638274826[74] = 0.0;
   out_570451429638274826[75] = 0.0;
   out_570451429638274826[76] = 0.0;
   out_570451429638274826[77] = 0.0;
   out_570451429638274826[78] = 0.0;
   out_570451429638274826[79] = 0.0;
   out_570451429638274826[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8016826278824348795) {
   out_8016826278824348795[0] = state[0];
   out_8016826278824348795[1] = state[1];
   out_8016826278824348795[2] = state[2];
   out_8016826278824348795[3] = state[3];
   out_8016826278824348795[4] = state[4];
   out_8016826278824348795[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8016826278824348795[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8016826278824348795[7] = state[7];
   out_8016826278824348795[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6495081718461688813) {
   out_6495081718461688813[0] = 1;
   out_6495081718461688813[1] = 0;
   out_6495081718461688813[2] = 0;
   out_6495081718461688813[3] = 0;
   out_6495081718461688813[4] = 0;
   out_6495081718461688813[5] = 0;
   out_6495081718461688813[6] = 0;
   out_6495081718461688813[7] = 0;
   out_6495081718461688813[8] = 0;
   out_6495081718461688813[9] = 0;
   out_6495081718461688813[10] = 1;
   out_6495081718461688813[11] = 0;
   out_6495081718461688813[12] = 0;
   out_6495081718461688813[13] = 0;
   out_6495081718461688813[14] = 0;
   out_6495081718461688813[15] = 0;
   out_6495081718461688813[16] = 0;
   out_6495081718461688813[17] = 0;
   out_6495081718461688813[18] = 0;
   out_6495081718461688813[19] = 0;
   out_6495081718461688813[20] = 1;
   out_6495081718461688813[21] = 0;
   out_6495081718461688813[22] = 0;
   out_6495081718461688813[23] = 0;
   out_6495081718461688813[24] = 0;
   out_6495081718461688813[25] = 0;
   out_6495081718461688813[26] = 0;
   out_6495081718461688813[27] = 0;
   out_6495081718461688813[28] = 0;
   out_6495081718461688813[29] = 0;
   out_6495081718461688813[30] = 1;
   out_6495081718461688813[31] = 0;
   out_6495081718461688813[32] = 0;
   out_6495081718461688813[33] = 0;
   out_6495081718461688813[34] = 0;
   out_6495081718461688813[35] = 0;
   out_6495081718461688813[36] = 0;
   out_6495081718461688813[37] = 0;
   out_6495081718461688813[38] = 0;
   out_6495081718461688813[39] = 0;
   out_6495081718461688813[40] = 1;
   out_6495081718461688813[41] = 0;
   out_6495081718461688813[42] = 0;
   out_6495081718461688813[43] = 0;
   out_6495081718461688813[44] = 0;
   out_6495081718461688813[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6495081718461688813[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6495081718461688813[47] = -dt*stiffness_front*state[0]/state[1];
   out_6495081718461688813[48] = -dt*stiffness_front*state[0]/state[1];
   out_6495081718461688813[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6495081718461688813[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6495081718461688813[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6495081718461688813[52] = dt*stiffness_front*state[0]/state[1];
   out_6495081718461688813[53] = -9.8100000000000005*dt;
   out_6495081718461688813[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6495081718461688813[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6495081718461688813[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6495081718461688813[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6495081718461688813[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6495081718461688813[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6495081718461688813[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6495081718461688813[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6495081718461688813[62] = 0;
   out_6495081718461688813[63] = 0;
   out_6495081718461688813[64] = 0;
   out_6495081718461688813[65] = 0;
   out_6495081718461688813[66] = 0;
   out_6495081718461688813[67] = 0;
   out_6495081718461688813[68] = 0;
   out_6495081718461688813[69] = 0;
   out_6495081718461688813[70] = 1;
   out_6495081718461688813[71] = 0;
   out_6495081718461688813[72] = 0;
   out_6495081718461688813[73] = 0;
   out_6495081718461688813[74] = 0;
   out_6495081718461688813[75] = 0;
   out_6495081718461688813[76] = 0;
   out_6495081718461688813[77] = 0;
   out_6495081718461688813[78] = 0;
   out_6495081718461688813[79] = 0;
   out_6495081718461688813[80] = 1;
}
void h_25(double *state, double *unused, double *out_8359343557696808684) {
   out_8359343557696808684[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5474143254822939666) {
   out_5474143254822939666[0] = 0;
   out_5474143254822939666[1] = 0;
   out_5474143254822939666[2] = 0;
   out_5474143254822939666[3] = 0;
   out_5474143254822939666[4] = 0;
   out_5474143254822939666[5] = 0;
   out_5474143254822939666[6] = 1;
   out_5474143254822939666[7] = 0;
   out_5474143254822939666[8] = 0;
}
void h_24(double *state, double *unused, double *out_5985948431975382266) {
   out_5985948431975382266[0] = state[4];
   out_5985948431975382266[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6397029012295093849) {
   out_6397029012295093849[0] = 0;
   out_6397029012295093849[1] = 0;
   out_6397029012295093849[2] = 0;
   out_6397029012295093849[3] = 0;
   out_6397029012295093849[4] = 1;
   out_6397029012295093849[5] = 0;
   out_6397029012295093849[6] = 0;
   out_6397029012295093849[7] = 0;
   out_6397029012295093849[8] = 0;
   out_6397029012295093849[9] = 0;
   out_6397029012295093849[10] = 0;
   out_6397029012295093849[11] = 0;
   out_6397029012295093849[12] = 0;
   out_6397029012295093849[13] = 0;
   out_6397029012295093849[14] = 1;
   out_6397029012295093849[15] = 0;
   out_6397029012295093849[16] = 0;
   out_6397029012295093849[17] = 0;
}
void h_30(double *state, double *unused, double *out_2626841751763854607) {
   out_2626841751763854607[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7992476213330188293) {
   out_7992476213330188293[0] = 0;
   out_7992476213330188293[1] = 0;
   out_7992476213330188293[2] = 0;
   out_7992476213330188293[3] = 0;
   out_7992476213330188293[4] = 1;
   out_7992476213330188293[5] = 0;
   out_7992476213330188293[6] = 0;
   out_7992476213330188293[7] = 0;
   out_7992476213330188293[8] = 0;
}
void h_26(double *state, double *unused, double *out_5231247072572552258) {
   out_5231247072572552258[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8778669224583740267) {
   out_8778669224583740267[0] = 0;
   out_8778669224583740267[1] = 0;
   out_8778669224583740267[2] = 0;
   out_8778669224583740267[3] = 0;
   out_8778669224583740267[4] = 0;
   out_8778669224583740267[5] = 0;
   out_8778669224583740267[6] = 0;
   out_8778669224583740267[7] = 1;
   out_8778669224583740267[8] = 0;
}
void h_27(double *state, double *unused, double *out_9143890663111080497) {
   out_9143890663111080497[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8230673789195420106) {
   out_8230673789195420106[0] = 0;
   out_8230673789195420106[1] = 0;
   out_8230673789195420106[2] = 0;
   out_8230673789195420106[3] = 1;
   out_8230673789195420106[4] = 0;
   out_8230673789195420106[5] = 0;
   out_8230673789195420106[6] = 0;
   out_8230673789195420106[7] = 0;
   out_8230673789195420106[8] = 0;
}
void h_29(double *state, double *unused, double *out_1250951168226557138) {
   out_1250951168226557138[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8502707557644580477) {
   out_8502707557644580477[0] = 0;
   out_8502707557644580477[1] = 1;
   out_8502707557644580477[2] = 0;
   out_8502707557644580477[3] = 0;
   out_8502707557644580477[4] = 0;
   out_8502707557644580477[5] = 0;
   out_8502707557644580477[6] = 0;
   out_8502707557644580477[7] = 0;
   out_8502707557644580477[8] = 0;
}
void h_28(double *state, double *unused, double *out_4301180142937625474) {
   out_4301180142937625474[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3420308540575049903) {
   out_3420308540575049903[0] = 1;
   out_3420308540575049903[1] = 0;
   out_3420308540575049903[2] = 0;
   out_3420308540575049903[3] = 0;
   out_3420308540575049903[4] = 0;
   out_3420308540575049903[5] = 0;
   out_3420308540575049903[6] = 0;
   out_3420308540575049903[7] = 0;
   out_3420308540575049903[8] = 0;
}
void h_31(double *state, double *unused, double *out_6541261421438644323) {
   out_6541261421438644323[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5895925568374794697) {
   out_5895925568374794697[0] = 0;
   out_5895925568374794697[1] = 0;
   out_5895925568374794697[2] = 0;
   out_5895925568374794697[3] = 0;
   out_5895925568374794697[4] = 0;
   out_5895925568374794697[5] = 0;
   out_5895925568374794697[6] = 0;
   out_5895925568374794697[7] = 0;
   out_5895925568374794697[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_1251410145807878782) {
  err_fun(nom_x, delta_x, out_1251410145807878782);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5121776439600095943) {
  inv_err_fun(nom_x, true_x, out_5121776439600095943);
}
void car_H_mod_fun(double *state, double *out_570451429638274826) {
  H_mod_fun(state, out_570451429638274826);
}
void car_f_fun(double *state, double dt, double *out_8016826278824348795) {
  f_fun(state,  dt, out_8016826278824348795);
}
void car_F_fun(double *state, double dt, double *out_6495081718461688813) {
  F_fun(state,  dt, out_6495081718461688813);
}
void car_h_25(double *state, double *unused, double *out_8359343557696808684) {
  h_25(state, unused, out_8359343557696808684);
}
void car_H_25(double *state, double *unused, double *out_5474143254822939666) {
  H_25(state, unused, out_5474143254822939666);
}
void car_h_24(double *state, double *unused, double *out_5985948431975382266) {
  h_24(state, unused, out_5985948431975382266);
}
void car_H_24(double *state, double *unused, double *out_6397029012295093849) {
  H_24(state, unused, out_6397029012295093849);
}
void car_h_30(double *state, double *unused, double *out_2626841751763854607) {
  h_30(state, unused, out_2626841751763854607);
}
void car_H_30(double *state, double *unused, double *out_7992476213330188293) {
  H_30(state, unused, out_7992476213330188293);
}
void car_h_26(double *state, double *unused, double *out_5231247072572552258) {
  h_26(state, unused, out_5231247072572552258);
}
void car_H_26(double *state, double *unused, double *out_8778669224583740267) {
  H_26(state, unused, out_8778669224583740267);
}
void car_h_27(double *state, double *unused, double *out_9143890663111080497) {
  h_27(state, unused, out_9143890663111080497);
}
void car_H_27(double *state, double *unused, double *out_8230673789195420106) {
  H_27(state, unused, out_8230673789195420106);
}
void car_h_29(double *state, double *unused, double *out_1250951168226557138) {
  h_29(state, unused, out_1250951168226557138);
}
void car_H_29(double *state, double *unused, double *out_8502707557644580477) {
  H_29(state, unused, out_8502707557644580477);
}
void car_h_28(double *state, double *unused, double *out_4301180142937625474) {
  h_28(state, unused, out_4301180142937625474);
}
void car_H_28(double *state, double *unused, double *out_3420308540575049903) {
  H_28(state, unused, out_3420308540575049903);
}
void car_h_31(double *state, double *unused, double *out_6541261421438644323) {
  h_31(state, unused, out_6541261421438644323);
}
void car_H_31(double *state, double *unused, double *out_5895925568374794697) {
  H_31(state, unused, out_5895925568374794697);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
