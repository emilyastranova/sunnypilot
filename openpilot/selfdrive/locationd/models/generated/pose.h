#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6630910257253618710);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7267788934494269832);
void pose_H_mod_fun(double *state, double *out_4678436383594686697);
void pose_f_fun(double *state, double dt, double *out_7622924467832861098);
void pose_F_fun(double *state, double dt, double *out_1535588408927227106);
void pose_h_4(double *state, double *unused, double *out_7586841748825405274);
void pose_H_4(double *state, double *unused, double *out_6498135109500983558);
void pose_h_10(double *state, double *unused, double *out_2103425319678365960);
void pose_H_10(double *state, double *unused, double *out_8569433640826937727);
void pose_h_13(double *state, double *unused, double *out_8950578907799282606);
void pose_H_13(double *state, double *unused, double *out_3285861284168650757);
void pose_h_14(double *state, double *unused, double *out_8997150811763687394);
void pose_H_14(double *state, double *unused, double *out_2534894253161499029);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}