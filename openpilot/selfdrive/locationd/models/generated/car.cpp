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
void err_fun(double *nom_x, double *delta_x, double *out_3758651492740632179) {
   out_3758651492740632179[0] = delta_x[0] + nom_x[0];
   out_3758651492740632179[1] = delta_x[1] + nom_x[1];
   out_3758651492740632179[2] = delta_x[2] + nom_x[2];
   out_3758651492740632179[3] = delta_x[3] + nom_x[3];
   out_3758651492740632179[4] = delta_x[4] + nom_x[4];
   out_3758651492740632179[5] = delta_x[5] + nom_x[5];
   out_3758651492740632179[6] = delta_x[6] + nom_x[6];
   out_3758651492740632179[7] = delta_x[7] + nom_x[7];
   out_3758651492740632179[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4703709234513485343) {
   out_4703709234513485343[0] = -nom_x[0] + true_x[0];
   out_4703709234513485343[1] = -nom_x[1] + true_x[1];
   out_4703709234513485343[2] = -nom_x[2] + true_x[2];
   out_4703709234513485343[3] = -nom_x[3] + true_x[3];
   out_4703709234513485343[4] = -nom_x[4] + true_x[4];
   out_4703709234513485343[5] = -nom_x[5] + true_x[5];
   out_4703709234513485343[6] = -nom_x[6] + true_x[6];
   out_4703709234513485343[7] = -nom_x[7] + true_x[7];
   out_4703709234513485343[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8226974999541667901) {
   out_8226974999541667901[0] = 1.0;
   out_8226974999541667901[1] = 0.0;
   out_8226974999541667901[2] = 0.0;
   out_8226974999541667901[3] = 0.0;
   out_8226974999541667901[4] = 0.0;
   out_8226974999541667901[5] = 0.0;
   out_8226974999541667901[6] = 0.0;
   out_8226974999541667901[7] = 0.0;
   out_8226974999541667901[8] = 0.0;
   out_8226974999541667901[9] = 0.0;
   out_8226974999541667901[10] = 1.0;
   out_8226974999541667901[11] = 0.0;
   out_8226974999541667901[12] = 0.0;
   out_8226974999541667901[13] = 0.0;
   out_8226974999541667901[14] = 0.0;
   out_8226974999541667901[15] = 0.0;
   out_8226974999541667901[16] = 0.0;
   out_8226974999541667901[17] = 0.0;
   out_8226974999541667901[18] = 0.0;
   out_8226974999541667901[19] = 0.0;
   out_8226974999541667901[20] = 1.0;
   out_8226974999541667901[21] = 0.0;
   out_8226974999541667901[22] = 0.0;
   out_8226974999541667901[23] = 0.0;
   out_8226974999541667901[24] = 0.0;
   out_8226974999541667901[25] = 0.0;
   out_8226974999541667901[26] = 0.0;
   out_8226974999541667901[27] = 0.0;
   out_8226974999541667901[28] = 0.0;
   out_8226974999541667901[29] = 0.0;
   out_8226974999541667901[30] = 1.0;
   out_8226974999541667901[31] = 0.0;
   out_8226974999541667901[32] = 0.0;
   out_8226974999541667901[33] = 0.0;
   out_8226974999541667901[34] = 0.0;
   out_8226974999541667901[35] = 0.0;
   out_8226974999541667901[36] = 0.0;
   out_8226974999541667901[37] = 0.0;
   out_8226974999541667901[38] = 0.0;
   out_8226974999541667901[39] = 0.0;
   out_8226974999541667901[40] = 1.0;
   out_8226974999541667901[41] = 0.0;
   out_8226974999541667901[42] = 0.0;
   out_8226974999541667901[43] = 0.0;
   out_8226974999541667901[44] = 0.0;
   out_8226974999541667901[45] = 0.0;
   out_8226974999541667901[46] = 0.0;
   out_8226974999541667901[47] = 0.0;
   out_8226974999541667901[48] = 0.0;
   out_8226974999541667901[49] = 0.0;
   out_8226974999541667901[50] = 1.0;
   out_8226974999541667901[51] = 0.0;
   out_8226974999541667901[52] = 0.0;
   out_8226974999541667901[53] = 0.0;
   out_8226974999541667901[54] = 0.0;
   out_8226974999541667901[55] = 0.0;
   out_8226974999541667901[56] = 0.0;
   out_8226974999541667901[57] = 0.0;
   out_8226974999541667901[58] = 0.0;
   out_8226974999541667901[59] = 0.0;
   out_8226974999541667901[60] = 1.0;
   out_8226974999541667901[61] = 0.0;
   out_8226974999541667901[62] = 0.0;
   out_8226974999541667901[63] = 0.0;
   out_8226974999541667901[64] = 0.0;
   out_8226974999541667901[65] = 0.0;
   out_8226974999541667901[66] = 0.0;
   out_8226974999541667901[67] = 0.0;
   out_8226974999541667901[68] = 0.0;
   out_8226974999541667901[69] = 0.0;
   out_8226974999541667901[70] = 1.0;
   out_8226974999541667901[71] = 0.0;
   out_8226974999541667901[72] = 0.0;
   out_8226974999541667901[73] = 0.0;
   out_8226974999541667901[74] = 0.0;
   out_8226974999541667901[75] = 0.0;
   out_8226974999541667901[76] = 0.0;
   out_8226974999541667901[77] = 0.0;
   out_8226974999541667901[78] = 0.0;
   out_8226974999541667901[79] = 0.0;
   out_8226974999541667901[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1819388275870456989) {
   out_1819388275870456989[0] = state[0];
   out_1819388275870456989[1] = state[1];
   out_1819388275870456989[2] = state[2];
   out_1819388275870456989[3] = state[3];
   out_1819388275870456989[4] = state[4];
   out_1819388275870456989[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1819388275870456989[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1819388275870456989[7] = state[7];
   out_1819388275870456989[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8814330958155469954) {
   out_8814330958155469954[0] = 1;
   out_8814330958155469954[1] = 0;
   out_8814330958155469954[2] = 0;
   out_8814330958155469954[3] = 0;
   out_8814330958155469954[4] = 0;
   out_8814330958155469954[5] = 0;
   out_8814330958155469954[6] = 0;
   out_8814330958155469954[7] = 0;
   out_8814330958155469954[8] = 0;
   out_8814330958155469954[9] = 0;
   out_8814330958155469954[10] = 1;
   out_8814330958155469954[11] = 0;
   out_8814330958155469954[12] = 0;
   out_8814330958155469954[13] = 0;
   out_8814330958155469954[14] = 0;
   out_8814330958155469954[15] = 0;
   out_8814330958155469954[16] = 0;
   out_8814330958155469954[17] = 0;
   out_8814330958155469954[18] = 0;
   out_8814330958155469954[19] = 0;
   out_8814330958155469954[20] = 1;
   out_8814330958155469954[21] = 0;
   out_8814330958155469954[22] = 0;
   out_8814330958155469954[23] = 0;
   out_8814330958155469954[24] = 0;
   out_8814330958155469954[25] = 0;
   out_8814330958155469954[26] = 0;
   out_8814330958155469954[27] = 0;
   out_8814330958155469954[28] = 0;
   out_8814330958155469954[29] = 0;
   out_8814330958155469954[30] = 1;
   out_8814330958155469954[31] = 0;
   out_8814330958155469954[32] = 0;
   out_8814330958155469954[33] = 0;
   out_8814330958155469954[34] = 0;
   out_8814330958155469954[35] = 0;
   out_8814330958155469954[36] = 0;
   out_8814330958155469954[37] = 0;
   out_8814330958155469954[38] = 0;
   out_8814330958155469954[39] = 0;
   out_8814330958155469954[40] = 1;
   out_8814330958155469954[41] = 0;
   out_8814330958155469954[42] = 0;
   out_8814330958155469954[43] = 0;
   out_8814330958155469954[44] = 0;
   out_8814330958155469954[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8814330958155469954[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8814330958155469954[47] = -dt*stiffness_front*state[0]/state[1];
   out_8814330958155469954[48] = -dt*stiffness_front*state[0]/state[1];
   out_8814330958155469954[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8814330958155469954[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8814330958155469954[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8814330958155469954[52] = dt*stiffness_front*state[0]/state[1];
   out_8814330958155469954[53] = -9.8100000000000005*dt;
   out_8814330958155469954[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8814330958155469954[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8814330958155469954[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8814330958155469954[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8814330958155469954[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8814330958155469954[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8814330958155469954[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8814330958155469954[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8814330958155469954[62] = 0;
   out_8814330958155469954[63] = 0;
   out_8814330958155469954[64] = 0;
   out_8814330958155469954[65] = 0;
   out_8814330958155469954[66] = 0;
   out_8814330958155469954[67] = 0;
   out_8814330958155469954[68] = 0;
   out_8814330958155469954[69] = 0;
   out_8814330958155469954[70] = 1;
   out_8814330958155469954[71] = 0;
   out_8814330958155469954[72] = 0;
   out_8814330958155469954[73] = 0;
   out_8814330958155469954[74] = 0;
   out_8814330958155469954[75] = 0;
   out_8814330958155469954[76] = 0;
   out_8814330958155469954[77] = 0;
   out_8814330958155469954[78] = 0;
   out_8814330958155469954[79] = 0;
   out_8814330958155469954[80] = 1;
}
void h_25(double *state, double *unused, double *out_6941949141033415446) {
   out_6941949141033415446[0] = state[6];
}
void H_25(double *state, double *unused, double *out_305636966567808096) {
   out_305636966567808096[0] = 0;
   out_305636966567808096[1] = 0;
   out_305636966567808096[2] = 0;
   out_305636966567808096[3] = 0;
   out_305636966567808096[4] = 0;
   out_305636966567808096[5] = 0;
   out_305636966567808096[6] = 1;
   out_305636966567808096[7] = 0;
   out_305636966567808096[8] = 0;
}
void h_24(double *state, double *unused, double *out_804793284231902407) {
   out_804793284231902407[0] = state[4];
   out_804793284231902407[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3252288632234515040) {
   out_3252288632234515040[0] = 0;
   out_3252288632234515040[1] = 0;
   out_3252288632234515040[2] = 0;
   out_3252288632234515040[3] = 0;
   out_3252288632234515040[4] = 1;
   out_3252288632234515040[5] = 0;
   out_3252288632234515040[6] = 0;
   out_3252288632234515040[7] = 0;
   out_3252288632234515040[8] = 0;
   out_3252288632234515040[9] = 0;
   out_3252288632234515040[10] = 0;
   out_3252288632234515040[11] = 0;
   out_3252288632234515040[12] = 0;
   out_3252288632234515040[13] = 0;
   out_3252288632234515040[14] = 1;
   out_3252288632234515040[15] = 0;
   out_3252288632234515040[16] = 0;
   out_3252288632234515040[17] = 0;
}
void h_30(double *state, double *unused, double *out_1415891704482392333) {
   out_1415891704482392333[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4833333296695416294) {
   out_4833333296695416294[0] = 0;
   out_4833333296695416294[1] = 0;
   out_4833333296695416294[2] = 0;
   out_4833333296695416294[3] = 0;
   out_4833333296695416294[4] = 1;
   out_4833333296695416294[5] = 0;
   out_4833333296695416294[6] = 0;
   out_4833333296695416294[7] = 0;
   out_4833333296695416294[8] = 0;
}
void h_26(double *state, double *unused, double *out_1861561749418745470) {
   out_1861561749418745470[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4047140285441864320) {
   out_4047140285441864320[0] = 0;
   out_4047140285441864320[1] = 0;
   out_4047140285441864320[2] = 0;
   out_4047140285441864320[3] = 0;
   out_4047140285441864320[4] = 0;
   out_4047140285441864320[5] = 0;
   out_4047140285441864320[6] = 0;
   out_4047140285441864320[7] = 1;
   out_4047140285441864320[8] = 0;
}
void h_27(double *state, double *unused, double *out_5774205339957273709) {
   out_5774205339957273709[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2609739225511473077) {
   out_2609739225511473077[0] = 0;
   out_2609739225511473077[1] = 0;
   out_2609739225511473077[2] = 0;
   out_2609739225511473077[3] = 1;
   out_2609739225511473077[4] = 0;
   out_2609739225511473077[5] = 0;
   out_2609739225511473077[6] = 0;
   out_2609739225511473077[7] = 0;
   out_2609739225511473077[8] = 0;
}
void h_29(double *state, double *unused, double *out_6517091537911617778) {
   out_6517091537911617778[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4323101952381024110) {
   out_4323101952381024110[0] = 0;
   out_4323101952381024110[1] = 1;
   out_4323101952381024110[2] = 0;
   out_4323101952381024110[3] = 0;
   out_4323101952381024110[4] = 0;
   out_4323101952381024110[5] = 0;
   out_4323101952381024110[6] = 0;
   out_4323101952381024110[7] = 0;
   out_4323101952381024110[8] = 0;
}
void h_28(double *state, double *unused, double *out_6601755172808230528) {
   out_6601755172808230528[0] = state[0];
}
void H_28(double *state, double *unused, double *out_9041243104258996932) {
   out_9041243104258996932[0] = 1;
   out_9041243104258996932[1] = 0;
   out_9041243104258996932[2] = 0;
   out_9041243104258996932[3] = 0;
   out_9041243104258996932[4] = 0;
   out_9041243104258996932[5] = 0;
   out_9041243104258996932[6] = 0;
   out_9041243104258996932[7] = 0;
   out_9041243104258996932[8] = 0;
}
void h_31(double *state, double *unused, double *out_2864917455957594286) {
   out_2864917455957594286[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4673348387675215796) {
   out_4673348387675215796[0] = 0;
   out_4673348387675215796[1] = 0;
   out_4673348387675215796[2] = 0;
   out_4673348387675215796[3] = 0;
   out_4673348387675215796[4] = 0;
   out_4673348387675215796[5] = 0;
   out_4673348387675215796[6] = 0;
   out_4673348387675215796[7] = 0;
   out_4673348387675215796[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3758651492740632179) {
  err_fun(nom_x, delta_x, out_3758651492740632179);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4703709234513485343) {
  inv_err_fun(nom_x, true_x, out_4703709234513485343);
}
void car_H_mod_fun(double *state, double *out_8226974999541667901) {
  H_mod_fun(state, out_8226974999541667901);
}
void car_f_fun(double *state, double dt, double *out_1819388275870456989) {
  f_fun(state,  dt, out_1819388275870456989);
}
void car_F_fun(double *state, double dt, double *out_8814330958155469954) {
  F_fun(state,  dt, out_8814330958155469954);
}
void car_h_25(double *state, double *unused, double *out_6941949141033415446) {
  h_25(state, unused, out_6941949141033415446);
}
void car_H_25(double *state, double *unused, double *out_305636966567808096) {
  H_25(state, unused, out_305636966567808096);
}
void car_h_24(double *state, double *unused, double *out_804793284231902407) {
  h_24(state, unused, out_804793284231902407);
}
void car_H_24(double *state, double *unused, double *out_3252288632234515040) {
  H_24(state, unused, out_3252288632234515040);
}
void car_h_30(double *state, double *unused, double *out_1415891704482392333) {
  h_30(state, unused, out_1415891704482392333);
}
void car_H_30(double *state, double *unused, double *out_4833333296695416294) {
  H_30(state, unused, out_4833333296695416294);
}
void car_h_26(double *state, double *unused, double *out_1861561749418745470) {
  h_26(state, unused, out_1861561749418745470);
}
void car_H_26(double *state, double *unused, double *out_4047140285441864320) {
  H_26(state, unused, out_4047140285441864320);
}
void car_h_27(double *state, double *unused, double *out_5774205339957273709) {
  h_27(state, unused, out_5774205339957273709);
}
void car_H_27(double *state, double *unused, double *out_2609739225511473077) {
  H_27(state, unused, out_2609739225511473077);
}
void car_h_29(double *state, double *unused, double *out_6517091537911617778) {
  h_29(state, unused, out_6517091537911617778);
}
void car_H_29(double *state, double *unused, double *out_4323101952381024110) {
  H_29(state, unused, out_4323101952381024110);
}
void car_h_28(double *state, double *unused, double *out_6601755172808230528) {
  h_28(state, unused, out_6601755172808230528);
}
void car_H_28(double *state, double *unused, double *out_9041243104258996932) {
  H_28(state, unused, out_9041243104258996932);
}
void car_h_31(double *state, double *unused, double *out_2864917455957594286) {
  h_31(state, unused, out_2864917455957594286);
}
void car_H_31(double *state, double *unused, double *out_4673348387675215796) {
  H_31(state, unused, out_4673348387675215796);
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
