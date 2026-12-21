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
void err_fun(double *nom_x, double *delta_x, double *out_3038352794805600602) {
   out_3038352794805600602[0] = delta_x[0] + nom_x[0];
   out_3038352794805600602[1] = delta_x[1] + nom_x[1];
   out_3038352794805600602[2] = delta_x[2] + nom_x[2];
   out_3038352794805600602[3] = delta_x[3] + nom_x[3];
   out_3038352794805600602[4] = delta_x[4] + nom_x[4];
   out_3038352794805600602[5] = delta_x[5] + nom_x[5];
   out_3038352794805600602[6] = delta_x[6] + nom_x[6];
   out_3038352794805600602[7] = delta_x[7] + nom_x[7];
   out_3038352794805600602[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6909740211144253472) {
   out_6909740211144253472[0] = -nom_x[0] + true_x[0];
   out_6909740211144253472[1] = -nom_x[1] + true_x[1];
   out_6909740211144253472[2] = -nom_x[2] + true_x[2];
   out_6909740211144253472[3] = -nom_x[3] + true_x[3];
   out_6909740211144253472[4] = -nom_x[4] + true_x[4];
   out_6909740211144253472[5] = -nom_x[5] + true_x[5];
   out_6909740211144253472[6] = -nom_x[6] + true_x[6];
   out_6909740211144253472[7] = -nom_x[7] + true_x[7];
   out_6909740211144253472[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7018566241009301547) {
   out_7018566241009301547[0] = 1.0;
   out_7018566241009301547[1] = 0.0;
   out_7018566241009301547[2] = 0.0;
   out_7018566241009301547[3] = 0.0;
   out_7018566241009301547[4] = 0.0;
   out_7018566241009301547[5] = 0.0;
   out_7018566241009301547[6] = 0.0;
   out_7018566241009301547[7] = 0.0;
   out_7018566241009301547[8] = 0.0;
   out_7018566241009301547[9] = 0.0;
   out_7018566241009301547[10] = 1.0;
   out_7018566241009301547[11] = 0.0;
   out_7018566241009301547[12] = 0.0;
   out_7018566241009301547[13] = 0.0;
   out_7018566241009301547[14] = 0.0;
   out_7018566241009301547[15] = 0.0;
   out_7018566241009301547[16] = 0.0;
   out_7018566241009301547[17] = 0.0;
   out_7018566241009301547[18] = 0.0;
   out_7018566241009301547[19] = 0.0;
   out_7018566241009301547[20] = 1.0;
   out_7018566241009301547[21] = 0.0;
   out_7018566241009301547[22] = 0.0;
   out_7018566241009301547[23] = 0.0;
   out_7018566241009301547[24] = 0.0;
   out_7018566241009301547[25] = 0.0;
   out_7018566241009301547[26] = 0.0;
   out_7018566241009301547[27] = 0.0;
   out_7018566241009301547[28] = 0.0;
   out_7018566241009301547[29] = 0.0;
   out_7018566241009301547[30] = 1.0;
   out_7018566241009301547[31] = 0.0;
   out_7018566241009301547[32] = 0.0;
   out_7018566241009301547[33] = 0.0;
   out_7018566241009301547[34] = 0.0;
   out_7018566241009301547[35] = 0.0;
   out_7018566241009301547[36] = 0.0;
   out_7018566241009301547[37] = 0.0;
   out_7018566241009301547[38] = 0.0;
   out_7018566241009301547[39] = 0.0;
   out_7018566241009301547[40] = 1.0;
   out_7018566241009301547[41] = 0.0;
   out_7018566241009301547[42] = 0.0;
   out_7018566241009301547[43] = 0.0;
   out_7018566241009301547[44] = 0.0;
   out_7018566241009301547[45] = 0.0;
   out_7018566241009301547[46] = 0.0;
   out_7018566241009301547[47] = 0.0;
   out_7018566241009301547[48] = 0.0;
   out_7018566241009301547[49] = 0.0;
   out_7018566241009301547[50] = 1.0;
   out_7018566241009301547[51] = 0.0;
   out_7018566241009301547[52] = 0.0;
   out_7018566241009301547[53] = 0.0;
   out_7018566241009301547[54] = 0.0;
   out_7018566241009301547[55] = 0.0;
   out_7018566241009301547[56] = 0.0;
   out_7018566241009301547[57] = 0.0;
   out_7018566241009301547[58] = 0.0;
   out_7018566241009301547[59] = 0.0;
   out_7018566241009301547[60] = 1.0;
   out_7018566241009301547[61] = 0.0;
   out_7018566241009301547[62] = 0.0;
   out_7018566241009301547[63] = 0.0;
   out_7018566241009301547[64] = 0.0;
   out_7018566241009301547[65] = 0.0;
   out_7018566241009301547[66] = 0.0;
   out_7018566241009301547[67] = 0.0;
   out_7018566241009301547[68] = 0.0;
   out_7018566241009301547[69] = 0.0;
   out_7018566241009301547[70] = 1.0;
   out_7018566241009301547[71] = 0.0;
   out_7018566241009301547[72] = 0.0;
   out_7018566241009301547[73] = 0.0;
   out_7018566241009301547[74] = 0.0;
   out_7018566241009301547[75] = 0.0;
   out_7018566241009301547[76] = 0.0;
   out_7018566241009301547[77] = 0.0;
   out_7018566241009301547[78] = 0.0;
   out_7018566241009301547[79] = 0.0;
   out_7018566241009301547[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4061927223095427563) {
   out_4061927223095427563[0] = state[0];
   out_4061927223095427563[1] = state[1];
   out_4061927223095427563[2] = state[2];
   out_4061927223095427563[3] = state[3];
   out_4061927223095427563[4] = state[4];
   out_4061927223095427563[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4061927223095427563[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4061927223095427563[7] = state[7];
   out_4061927223095427563[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3745278262092349537) {
   out_3745278262092349537[0] = 1;
   out_3745278262092349537[1] = 0;
   out_3745278262092349537[2] = 0;
   out_3745278262092349537[3] = 0;
   out_3745278262092349537[4] = 0;
   out_3745278262092349537[5] = 0;
   out_3745278262092349537[6] = 0;
   out_3745278262092349537[7] = 0;
   out_3745278262092349537[8] = 0;
   out_3745278262092349537[9] = 0;
   out_3745278262092349537[10] = 1;
   out_3745278262092349537[11] = 0;
   out_3745278262092349537[12] = 0;
   out_3745278262092349537[13] = 0;
   out_3745278262092349537[14] = 0;
   out_3745278262092349537[15] = 0;
   out_3745278262092349537[16] = 0;
   out_3745278262092349537[17] = 0;
   out_3745278262092349537[18] = 0;
   out_3745278262092349537[19] = 0;
   out_3745278262092349537[20] = 1;
   out_3745278262092349537[21] = 0;
   out_3745278262092349537[22] = 0;
   out_3745278262092349537[23] = 0;
   out_3745278262092349537[24] = 0;
   out_3745278262092349537[25] = 0;
   out_3745278262092349537[26] = 0;
   out_3745278262092349537[27] = 0;
   out_3745278262092349537[28] = 0;
   out_3745278262092349537[29] = 0;
   out_3745278262092349537[30] = 1;
   out_3745278262092349537[31] = 0;
   out_3745278262092349537[32] = 0;
   out_3745278262092349537[33] = 0;
   out_3745278262092349537[34] = 0;
   out_3745278262092349537[35] = 0;
   out_3745278262092349537[36] = 0;
   out_3745278262092349537[37] = 0;
   out_3745278262092349537[38] = 0;
   out_3745278262092349537[39] = 0;
   out_3745278262092349537[40] = 1;
   out_3745278262092349537[41] = 0;
   out_3745278262092349537[42] = 0;
   out_3745278262092349537[43] = 0;
   out_3745278262092349537[44] = 0;
   out_3745278262092349537[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3745278262092349537[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3745278262092349537[47] = -dt*stiffness_front*state[0]/state[1];
   out_3745278262092349537[48] = -dt*stiffness_front*state[0]/state[1];
   out_3745278262092349537[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3745278262092349537[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3745278262092349537[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3745278262092349537[52] = dt*stiffness_front*state[0]/state[1];
   out_3745278262092349537[53] = -9.8100000000000005*dt;
   out_3745278262092349537[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3745278262092349537[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3745278262092349537[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3745278262092349537[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3745278262092349537[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3745278262092349537[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3745278262092349537[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3745278262092349537[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3745278262092349537[62] = 0;
   out_3745278262092349537[63] = 0;
   out_3745278262092349537[64] = 0;
   out_3745278262092349537[65] = 0;
   out_3745278262092349537[66] = 0;
   out_3745278262092349537[67] = 0;
   out_3745278262092349537[68] = 0;
   out_3745278262092349537[69] = 0;
   out_3745278262092349537[70] = 1;
   out_3745278262092349537[71] = 0;
   out_3745278262092349537[72] = 0;
   out_3745278262092349537[73] = 0;
   out_3745278262092349537[74] = 0;
   out_3745278262092349537[75] = 0;
   out_3745278262092349537[76] = 0;
   out_3745278262092349537[77] = 0;
   out_3745278262092349537[78] = 0;
   out_3745278262092349537[79] = 0;
   out_3745278262092349537[80] = 1;
}
void h_25(double *state, double *unused, double *out_3680138449270019077) {
   out_3680138449270019077[0] = state[6];
}
void H_25(double *state, double *unused, double *out_902771791964558258) {
   out_902771791964558258[0] = 0;
   out_902771791964558258[1] = 0;
   out_902771791964558258[2] = 0;
   out_902771791964558258[3] = 0;
   out_902771791964558258[4] = 0;
   out_902771791964558258[5] = 0;
   out_902771791964558258[6] = 1;
   out_902771791964558258[7] = 0;
   out_902771791964558258[8] = 0;
}
void h_24(double *state, double *unused, double *out_9014341371019227664) {
   out_9014341371019227664[0] = state[4];
   out_9014341371019227664[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3079986215571708231) {
   out_3079986215571708231[0] = 0;
   out_3079986215571708231[1] = 0;
   out_3079986215571708231[2] = 0;
   out_3079986215571708231[3] = 0;
   out_3079986215571708231[4] = 1;
   out_3079986215571708231[5] = 0;
   out_3079986215571708231[6] = 0;
   out_3079986215571708231[7] = 0;
   out_3079986215571708231[8] = 0;
   out_3079986215571708231[9] = 0;
   out_3079986215571708231[10] = 0;
   out_3079986215571708231[11] = 0;
   out_3079986215571708231[12] = 0;
   out_3079986215571708231[13] = 0;
   out_3079986215571708231[14] = 1;
   out_3079986215571708231[15] = 0;
   out_3079986215571708231[16] = 0;
   out_3079986215571708231[17] = 0;
}
void h_30(double *state, double *unused, double *out_6676531374103930237) {
   out_6676531374103930237[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3421104750471806885) {
   out_3421104750471806885[0] = 0;
   out_3421104750471806885[1] = 0;
   out_3421104750471806885[2] = 0;
   out_3421104750471806885[3] = 0;
   out_3421104750471806885[4] = 1;
   out_3421104750471806885[5] = 0;
   out_3421104750471806885[6] = 0;
   out_3421104750471806885[7] = 0;
   out_3421104750471806885[8] = 0;
}
void h_26(double *state, double *unused, double *out_1674858106443084592) {
   out_1674858106443084592[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2838731526909497966) {
   out_2838731526909497966[0] = 0;
   out_2838731526909497966[1] = 0;
   out_2838731526909497966[2] = 0;
   out_2838731526909497966[3] = 0;
   out_2838731526909497966[4] = 0;
   out_2838731526909497966[5] = 0;
   out_2838731526909497966[6] = 0;
   out_2838731526909497966[7] = 1;
   out_2838731526909497966[8] = 0;
}
void h_27(double *state, double *unused, double *out_6546608512536149511) {
   out_6546608512536149511[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1246341438671381974) {
   out_1246341438671381974[0] = 0;
   out_1246341438671381974[1] = 0;
   out_1246341438671381974[2] = 0;
   out_1246341438671381974[3] = 1;
   out_1246341438671381974[4] = 0;
   out_1246341438671381974[5] = 0;
   out_1246341438671381974[6] = 0;
   out_1246341438671381974[7] = 0;
   out_1246341438671381974[8] = 0;
}
void h_29(double *state, double *unused, double *out_5903248880350185242) {
   out_5903248880350185242[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3931336094786199069) {
   out_3931336094786199069[0] = 0;
   out_3931336094786199069[1] = 1;
   out_3931336094786199069[2] = 0;
   out_3931336094786199069[3] = 0;
   out_3931336094786199069[4] = 0;
   out_3931336094786199069[5] = 0;
   out_3931336094786199069[6] = 0;
   out_3931336094786199069[7] = 0;
   out_3931336094786199069[8] = 0;
}
void h_28(double *state, double *unused, double *out_1544935244875303866) {
   out_1544935244875303866[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1151062922283331505) {
   out_1151062922283331505[0] = 1;
   out_1151062922283331505[1] = 0;
   out_1151062922283331505[2] = 0;
   out_1151062922283331505[3] = 0;
   out_1151062922283331505[4] = 0;
   out_1151062922283331505[5] = 0;
   out_1151062922283331505[6] = 0;
   out_1151062922283331505[7] = 0;
   out_1151062922283331505[8] = 0;
}
void h_31(double *state, double *unused, double *out_3928233318831124607) {
   out_3928233318831124607[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3464939629142849442) {
   out_3464939629142849442[0] = 0;
   out_3464939629142849442[1] = 0;
   out_3464939629142849442[2] = 0;
   out_3464939629142849442[3] = 0;
   out_3464939629142849442[4] = 0;
   out_3464939629142849442[5] = 0;
   out_3464939629142849442[6] = 0;
   out_3464939629142849442[7] = 0;
   out_3464939629142849442[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3038352794805600602) {
  err_fun(nom_x, delta_x, out_3038352794805600602);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6909740211144253472) {
  inv_err_fun(nom_x, true_x, out_6909740211144253472);
}
void car_H_mod_fun(double *state, double *out_7018566241009301547) {
  H_mod_fun(state, out_7018566241009301547);
}
void car_f_fun(double *state, double dt, double *out_4061927223095427563) {
  f_fun(state,  dt, out_4061927223095427563);
}
void car_F_fun(double *state, double dt, double *out_3745278262092349537) {
  F_fun(state,  dt, out_3745278262092349537);
}
void car_h_25(double *state, double *unused, double *out_3680138449270019077) {
  h_25(state, unused, out_3680138449270019077);
}
void car_H_25(double *state, double *unused, double *out_902771791964558258) {
  H_25(state, unused, out_902771791964558258);
}
void car_h_24(double *state, double *unused, double *out_9014341371019227664) {
  h_24(state, unused, out_9014341371019227664);
}
void car_H_24(double *state, double *unused, double *out_3079986215571708231) {
  H_24(state, unused, out_3079986215571708231);
}
void car_h_30(double *state, double *unused, double *out_6676531374103930237) {
  h_30(state, unused, out_6676531374103930237);
}
void car_H_30(double *state, double *unused, double *out_3421104750471806885) {
  H_30(state, unused, out_3421104750471806885);
}
void car_h_26(double *state, double *unused, double *out_1674858106443084592) {
  h_26(state, unused, out_1674858106443084592);
}
void car_H_26(double *state, double *unused, double *out_2838731526909497966) {
  H_26(state, unused, out_2838731526909497966);
}
void car_h_27(double *state, double *unused, double *out_6546608512536149511) {
  h_27(state, unused, out_6546608512536149511);
}
void car_H_27(double *state, double *unused, double *out_1246341438671381974) {
  H_27(state, unused, out_1246341438671381974);
}
void car_h_29(double *state, double *unused, double *out_5903248880350185242) {
  h_29(state, unused, out_5903248880350185242);
}
void car_H_29(double *state, double *unused, double *out_3931336094786199069) {
  H_29(state, unused, out_3931336094786199069);
}
void car_h_28(double *state, double *unused, double *out_1544935244875303866) {
  h_28(state, unused, out_1544935244875303866);
}
void car_H_28(double *state, double *unused, double *out_1151062922283331505) {
  H_28(state, unused, out_1151062922283331505);
}
void car_h_31(double *state, double *unused, double *out_3928233318831124607) {
  h_31(state, unused, out_3928233318831124607);
}
void car_H_31(double *state, double *unused, double *out_3464939629142849442) {
  H_31(state, unused, out_3464939629142849442);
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
