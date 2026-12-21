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
void car_err_fun(double *nom_x, double *delta_x, double *out_3038352794805600602);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6909740211144253472);
void car_H_mod_fun(double *state, double *out_7018566241009301547);
void car_f_fun(double *state, double dt, double *out_4061927223095427563);
void car_F_fun(double *state, double dt, double *out_3745278262092349537);
void car_h_25(double *state, double *unused, double *out_3680138449270019077);
void car_H_25(double *state, double *unused, double *out_902771791964558258);
void car_h_24(double *state, double *unused, double *out_9014341371019227664);
void car_H_24(double *state, double *unused, double *out_3079986215571708231);
void car_h_30(double *state, double *unused, double *out_6676531374103930237);
void car_H_30(double *state, double *unused, double *out_3421104750471806885);
void car_h_26(double *state, double *unused, double *out_1674858106443084592);
void car_H_26(double *state, double *unused, double *out_2838731526909497966);
void car_h_27(double *state, double *unused, double *out_6546608512536149511);
void car_H_27(double *state, double *unused, double *out_1246341438671381974);
void car_h_29(double *state, double *unused, double *out_5903248880350185242);
void car_H_29(double *state, double *unused, double *out_3931336094786199069);
void car_h_28(double *state, double *unused, double *out_1544935244875303866);
void car_H_28(double *state, double *unused, double *out_1151062922283331505);
void car_h_31(double *state, double *unused, double *out_3928233318831124607);
void car_H_31(double *state, double *unused, double *out_3464939629142849442);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}