#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6630910257253618710) {
   out_6630910257253618710[0] = delta_x[0] + nom_x[0];
   out_6630910257253618710[1] = delta_x[1] + nom_x[1];
   out_6630910257253618710[2] = delta_x[2] + nom_x[2];
   out_6630910257253618710[3] = delta_x[3] + nom_x[3];
   out_6630910257253618710[4] = delta_x[4] + nom_x[4];
   out_6630910257253618710[5] = delta_x[5] + nom_x[5];
   out_6630910257253618710[6] = delta_x[6] + nom_x[6];
   out_6630910257253618710[7] = delta_x[7] + nom_x[7];
   out_6630910257253618710[8] = delta_x[8] + nom_x[8];
   out_6630910257253618710[9] = delta_x[9] + nom_x[9];
   out_6630910257253618710[10] = delta_x[10] + nom_x[10];
   out_6630910257253618710[11] = delta_x[11] + nom_x[11];
   out_6630910257253618710[12] = delta_x[12] + nom_x[12];
   out_6630910257253618710[13] = delta_x[13] + nom_x[13];
   out_6630910257253618710[14] = delta_x[14] + nom_x[14];
   out_6630910257253618710[15] = delta_x[15] + nom_x[15];
   out_6630910257253618710[16] = delta_x[16] + nom_x[16];
   out_6630910257253618710[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7267788934494269832) {
   out_7267788934494269832[0] = -nom_x[0] + true_x[0];
   out_7267788934494269832[1] = -nom_x[1] + true_x[1];
   out_7267788934494269832[2] = -nom_x[2] + true_x[2];
   out_7267788934494269832[3] = -nom_x[3] + true_x[3];
   out_7267788934494269832[4] = -nom_x[4] + true_x[4];
   out_7267788934494269832[5] = -nom_x[5] + true_x[5];
   out_7267788934494269832[6] = -nom_x[6] + true_x[6];
   out_7267788934494269832[7] = -nom_x[7] + true_x[7];
   out_7267788934494269832[8] = -nom_x[8] + true_x[8];
   out_7267788934494269832[9] = -nom_x[9] + true_x[9];
   out_7267788934494269832[10] = -nom_x[10] + true_x[10];
   out_7267788934494269832[11] = -nom_x[11] + true_x[11];
   out_7267788934494269832[12] = -nom_x[12] + true_x[12];
   out_7267788934494269832[13] = -nom_x[13] + true_x[13];
   out_7267788934494269832[14] = -nom_x[14] + true_x[14];
   out_7267788934494269832[15] = -nom_x[15] + true_x[15];
   out_7267788934494269832[16] = -nom_x[16] + true_x[16];
   out_7267788934494269832[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4678436383594686697) {
   out_4678436383594686697[0] = 1.0;
   out_4678436383594686697[1] = 0.0;
   out_4678436383594686697[2] = 0.0;
   out_4678436383594686697[3] = 0.0;
   out_4678436383594686697[4] = 0.0;
   out_4678436383594686697[5] = 0.0;
   out_4678436383594686697[6] = 0.0;
   out_4678436383594686697[7] = 0.0;
   out_4678436383594686697[8] = 0.0;
   out_4678436383594686697[9] = 0.0;
   out_4678436383594686697[10] = 0.0;
   out_4678436383594686697[11] = 0.0;
   out_4678436383594686697[12] = 0.0;
   out_4678436383594686697[13] = 0.0;
   out_4678436383594686697[14] = 0.0;
   out_4678436383594686697[15] = 0.0;
   out_4678436383594686697[16] = 0.0;
   out_4678436383594686697[17] = 0.0;
   out_4678436383594686697[18] = 0.0;
   out_4678436383594686697[19] = 1.0;
   out_4678436383594686697[20] = 0.0;
   out_4678436383594686697[21] = 0.0;
   out_4678436383594686697[22] = 0.0;
   out_4678436383594686697[23] = 0.0;
   out_4678436383594686697[24] = 0.0;
   out_4678436383594686697[25] = 0.0;
   out_4678436383594686697[26] = 0.0;
   out_4678436383594686697[27] = 0.0;
   out_4678436383594686697[28] = 0.0;
   out_4678436383594686697[29] = 0.0;
   out_4678436383594686697[30] = 0.0;
   out_4678436383594686697[31] = 0.0;
   out_4678436383594686697[32] = 0.0;
   out_4678436383594686697[33] = 0.0;
   out_4678436383594686697[34] = 0.0;
   out_4678436383594686697[35] = 0.0;
   out_4678436383594686697[36] = 0.0;
   out_4678436383594686697[37] = 0.0;
   out_4678436383594686697[38] = 1.0;
   out_4678436383594686697[39] = 0.0;
   out_4678436383594686697[40] = 0.0;
   out_4678436383594686697[41] = 0.0;
   out_4678436383594686697[42] = 0.0;
   out_4678436383594686697[43] = 0.0;
   out_4678436383594686697[44] = 0.0;
   out_4678436383594686697[45] = 0.0;
   out_4678436383594686697[46] = 0.0;
   out_4678436383594686697[47] = 0.0;
   out_4678436383594686697[48] = 0.0;
   out_4678436383594686697[49] = 0.0;
   out_4678436383594686697[50] = 0.0;
   out_4678436383594686697[51] = 0.0;
   out_4678436383594686697[52] = 0.0;
   out_4678436383594686697[53] = 0.0;
   out_4678436383594686697[54] = 0.0;
   out_4678436383594686697[55] = 0.0;
   out_4678436383594686697[56] = 0.0;
   out_4678436383594686697[57] = 1.0;
   out_4678436383594686697[58] = 0.0;
   out_4678436383594686697[59] = 0.0;
   out_4678436383594686697[60] = 0.0;
   out_4678436383594686697[61] = 0.0;
   out_4678436383594686697[62] = 0.0;
   out_4678436383594686697[63] = 0.0;
   out_4678436383594686697[64] = 0.0;
   out_4678436383594686697[65] = 0.0;
   out_4678436383594686697[66] = 0.0;
   out_4678436383594686697[67] = 0.0;
   out_4678436383594686697[68] = 0.0;
   out_4678436383594686697[69] = 0.0;
   out_4678436383594686697[70] = 0.0;
   out_4678436383594686697[71] = 0.0;
   out_4678436383594686697[72] = 0.0;
   out_4678436383594686697[73] = 0.0;
   out_4678436383594686697[74] = 0.0;
   out_4678436383594686697[75] = 0.0;
   out_4678436383594686697[76] = 1.0;
   out_4678436383594686697[77] = 0.0;
   out_4678436383594686697[78] = 0.0;
   out_4678436383594686697[79] = 0.0;
   out_4678436383594686697[80] = 0.0;
   out_4678436383594686697[81] = 0.0;
   out_4678436383594686697[82] = 0.0;
   out_4678436383594686697[83] = 0.0;
   out_4678436383594686697[84] = 0.0;
   out_4678436383594686697[85] = 0.0;
   out_4678436383594686697[86] = 0.0;
   out_4678436383594686697[87] = 0.0;
   out_4678436383594686697[88] = 0.0;
   out_4678436383594686697[89] = 0.0;
   out_4678436383594686697[90] = 0.0;
   out_4678436383594686697[91] = 0.0;
   out_4678436383594686697[92] = 0.0;
   out_4678436383594686697[93] = 0.0;
   out_4678436383594686697[94] = 0.0;
   out_4678436383594686697[95] = 1.0;
   out_4678436383594686697[96] = 0.0;
   out_4678436383594686697[97] = 0.0;
   out_4678436383594686697[98] = 0.0;
   out_4678436383594686697[99] = 0.0;
   out_4678436383594686697[100] = 0.0;
   out_4678436383594686697[101] = 0.0;
   out_4678436383594686697[102] = 0.0;
   out_4678436383594686697[103] = 0.0;
   out_4678436383594686697[104] = 0.0;
   out_4678436383594686697[105] = 0.0;
   out_4678436383594686697[106] = 0.0;
   out_4678436383594686697[107] = 0.0;
   out_4678436383594686697[108] = 0.0;
   out_4678436383594686697[109] = 0.0;
   out_4678436383594686697[110] = 0.0;
   out_4678436383594686697[111] = 0.0;
   out_4678436383594686697[112] = 0.0;
   out_4678436383594686697[113] = 0.0;
   out_4678436383594686697[114] = 1.0;
   out_4678436383594686697[115] = 0.0;
   out_4678436383594686697[116] = 0.0;
   out_4678436383594686697[117] = 0.0;
   out_4678436383594686697[118] = 0.0;
   out_4678436383594686697[119] = 0.0;
   out_4678436383594686697[120] = 0.0;
   out_4678436383594686697[121] = 0.0;
   out_4678436383594686697[122] = 0.0;
   out_4678436383594686697[123] = 0.0;
   out_4678436383594686697[124] = 0.0;
   out_4678436383594686697[125] = 0.0;
   out_4678436383594686697[126] = 0.0;
   out_4678436383594686697[127] = 0.0;
   out_4678436383594686697[128] = 0.0;
   out_4678436383594686697[129] = 0.0;
   out_4678436383594686697[130] = 0.0;
   out_4678436383594686697[131] = 0.0;
   out_4678436383594686697[132] = 0.0;
   out_4678436383594686697[133] = 1.0;
   out_4678436383594686697[134] = 0.0;
   out_4678436383594686697[135] = 0.0;
   out_4678436383594686697[136] = 0.0;
   out_4678436383594686697[137] = 0.0;
   out_4678436383594686697[138] = 0.0;
   out_4678436383594686697[139] = 0.0;
   out_4678436383594686697[140] = 0.0;
   out_4678436383594686697[141] = 0.0;
   out_4678436383594686697[142] = 0.0;
   out_4678436383594686697[143] = 0.0;
   out_4678436383594686697[144] = 0.0;
   out_4678436383594686697[145] = 0.0;
   out_4678436383594686697[146] = 0.0;
   out_4678436383594686697[147] = 0.0;
   out_4678436383594686697[148] = 0.0;
   out_4678436383594686697[149] = 0.0;
   out_4678436383594686697[150] = 0.0;
   out_4678436383594686697[151] = 0.0;
   out_4678436383594686697[152] = 1.0;
   out_4678436383594686697[153] = 0.0;
   out_4678436383594686697[154] = 0.0;
   out_4678436383594686697[155] = 0.0;
   out_4678436383594686697[156] = 0.0;
   out_4678436383594686697[157] = 0.0;
   out_4678436383594686697[158] = 0.0;
   out_4678436383594686697[159] = 0.0;
   out_4678436383594686697[160] = 0.0;
   out_4678436383594686697[161] = 0.0;
   out_4678436383594686697[162] = 0.0;
   out_4678436383594686697[163] = 0.0;
   out_4678436383594686697[164] = 0.0;
   out_4678436383594686697[165] = 0.0;
   out_4678436383594686697[166] = 0.0;
   out_4678436383594686697[167] = 0.0;
   out_4678436383594686697[168] = 0.0;
   out_4678436383594686697[169] = 0.0;
   out_4678436383594686697[170] = 0.0;
   out_4678436383594686697[171] = 1.0;
   out_4678436383594686697[172] = 0.0;
   out_4678436383594686697[173] = 0.0;
   out_4678436383594686697[174] = 0.0;
   out_4678436383594686697[175] = 0.0;
   out_4678436383594686697[176] = 0.0;
   out_4678436383594686697[177] = 0.0;
   out_4678436383594686697[178] = 0.0;
   out_4678436383594686697[179] = 0.0;
   out_4678436383594686697[180] = 0.0;
   out_4678436383594686697[181] = 0.0;
   out_4678436383594686697[182] = 0.0;
   out_4678436383594686697[183] = 0.0;
   out_4678436383594686697[184] = 0.0;
   out_4678436383594686697[185] = 0.0;
   out_4678436383594686697[186] = 0.0;
   out_4678436383594686697[187] = 0.0;
   out_4678436383594686697[188] = 0.0;
   out_4678436383594686697[189] = 0.0;
   out_4678436383594686697[190] = 1.0;
   out_4678436383594686697[191] = 0.0;
   out_4678436383594686697[192] = 0.0;
   out_4678436383594686697[193] = 0.0;
   out_4678436383594686697[194] = 0.0;
   out_4678436383594686697[195] = 0.0;
   out_4678436383594686697[196] = 0.0;
   out_4678436383594686697[197] = 0.0;
   out_4678436383594686697[198] = 0.0;
   out_4678436383594686697[199] = 0.0;
   out_4678436383594686697[200] = 0.0;
   out_4678436383594686697[201] = 0.0;
   out_4678436383594686697[202] = 0.0;
   out_4678436383594686697[203] = 0.0;
   out_4678436383594686697[204] = 0.0;
   out_4678436383594686697[205] = 0.0;
   out_4678436383594686697[206] = 0.0;
   out_4678436383594686697[207] = 0.0;
   out_4678436383594686697[208] = 0.0;
   out_4678436383594686697[209] = 1.0;
   out_4678436383594686697[210] = 0.0;
   out_4678436383594686697[211] = 0.0;
   out_4678436383594686697[212] = 0.0;
   out_4678436383594686697[213] = 0.0;
   out_4678436383594686697[214] = 0.0;
   out_4678436383594686697[215] = 0.0;
   out_4678436383594686697[216] = 0.0;
   out_4678436383594686697[217] = 0.0;
   out_4678436383594686697[218] = 0.0;
   out_4678436383594686697[219] = 0.0;
   out_4678436383594686697[220] = 0.0;
   out_4678436383594686697[221] = 0.0;
   out_4678436383594686697[222] = 0.0;
   out_4678436383594686697[223] = 0.0;
   out_4678436383594686697[224] = 0.0;
   out_4678436383594686697[225] = 0.0;
   out_4678436383594686697[226] = 0.0;
   out_4678436383594686697[227] = 0.0;
   out_4678436383594686697[228] = 1.0;
   out_4678436383594686697[229] = 0.0;
   out_4678436383594686697[230] = 0.0;
   out_4678436383594686697[231] = 0.0;
   out_4678436383594686697[232] = 0.0;
   out_4678436383594686697[233] = 0.0;
   out_4678436383594686697[234] = 0.0;
   out_4678436383594686697[235] = 0.0;
   out_4678436383594686697[236] = 0.0;
   out_4678436383594686697[237] = 0.0;
   out_4678436383594686697[238] = 0.0;
   out_4678436383594686697[239] = 0.0;
   out_4678436383594686697[240] = 0.0;
   out_4678436383594686697[241] = 0.0;
   out_4678436383594686697[242] = 0.0;
   out_4678436383594686697[243] = 0.0;
   out_4678436383594686697[244] = 0.0;
   out_4678436383594686697[245] = 0.0;
   out_4678436383594686697[246] = 0.0;
   out_4678436383594686697[247] = 1.0;
   out_4678436383594686697[248] = 0.0;
   out_4678436383594686697[249] = 0.0;
   out_4678436383594686697[250] = 0.0;
   out_4678436383594686697[251] = 0.0;
   out_4678436383594686697[252] = 0.0;
   out_4678436383594686697[253] = 0.0;
   out_4678436383594686697[254] = 0.0;
   out_4678436383594686697[255] = 0.0;
   out_4678436383594686697[256] = 0.0;
   out_4678436383594686697[257] = 0.0;
   out_4678436383594686697[258] = 0.0;
   out_4678436383594686697[259] = 0.0;
   out_4678436383594686697[260] = 0.0;
   out_4678436383594686697[261] = 0.0;
   out_4678436383594686697[262] = 0.0;
   out_4678436383594686697[263] = 0.0;
   out_4678436383594686697[264] = 0.0;
   out_4678436383594686697[265] = 0.0;
   out_4678436383594686697[266] = 1.0;
   out_4678436383594686697[267] = 0.0;
   out_4678436383594686697[268] = 0.0;
   out_4678436383594686697[269] = 0.0;
   out_4678436383594686697[270] = 0.0;
   out_4678436383594686697[271] = 0.0;
   out_4678436383594686697[272] = 0.0;
   out_4678436383594686697[273] = 0.0;
   out_4678436383594686697[274] = 0.0;
   out_4678436383594686697[275] = 0.0;
   out_4678436383594686697[276] = 0.0;
   out_4678436383594686697[277] = 0.0;
   out_4678436383594686697[278] = 0.0;
   out_4678436383594686697[279] = 0.0;
   out_4678436383594686697[280] = 0.0;
   out_4678436383594686697[281] = 0.0;
   out_4678436383594686697[282] = 0.0;
   out_4678436383594686697[283] = 0.0;
   out_4678436383594686697[284] = 0.0;
   out_4678436383594686697[285] = 1.0;
   out_4678436383594686697[286] = 0.0;
   out_4678436383594686697[287] = 0.0;
   out_4678436383594686697[288] = 0.0;
   out_4678436383594686697[289] = 0.0;
   out_4678436383594686697[290] = 0.0;
   out_4678436383594686697[291] = 0.0;
   out_4678436383594686697[292] = 0.0;
   out_4678436383594686697[293] = 0.0;
   out_4678436383594686697[294] = 0.0;
   out_4678436383594686697[295] = 0.0;
   out_4678436383594686697[296] = 0.0;
   out_4678436383594686697[297] = 0.0;
   out_4678436383594686697[298] = 0.0;
   out_4678436383594686697[299] = 0.0;
   out_4678436383594686697[300] = 0.0;
   out_4678436383594686697[301] = 0.0;
   out_4678436383594686697[302] = 0.0;
   out_4678436383594686697[303] = 0.0;
   out_4678436383594686697[304] = 1.0;
   out_4678436383594686697[305] = 0.0;
   out_4678436383594686697[306] = 0.0;
   out_4678436383594686697[307] = 0.0;
   out_4678436383594686697[308] = 0.0;
   out_4678436383594686697[309] = 0.0;
   out_4678436383594686697[310] = 0.0;
   out_4678436383594686697[311] = 0.0;
   out_4678436383594686697[312] = 0.0;
   out_4678436383594686697[313] = 0.0;
   out_4678436383594686697[314] = 0.0;
   out_4678436383594686697[315] = 0.0;
   out_4678436383594686697[316] = 0.0;
   out_4678436383594686697[317] = 0.0;
   out_4678436383594686697[318] = 0.0;
   out_4678436383594686697[319] = 0.0;
   out_4678436383594686697[320] = 0.0;
   out_4678436383594686697[321] = 0.0;
   out_4678436383594686697[322] = 0.0;
   out_4678436383594686697[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7622924467832861098) {
   out_7622924467832861098[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7622924467832861098[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7622924467832861098[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7622924467832861098[3] = dt*state[12] + state[3];
   out_7622924467832861098[4] = dt*state[13] + state[4];
   out_7622924467832861098[5] = dt*state[14] + state[5];
   out_7622924467832861098[6] = state[6];
   out_7622924467832861098[7] = state[7];
   out_7622924467832861098[8] = state[8];
   out_7622924467832861098[9] = state[9];
   out_7622924467832861098[10] = state[10];
   out_7622924467832861098[11] = state[11];
   out_7622924467832861098[12] = state[12];
   out_7622924467832861098[13] = state[13];
   out_7622924467832861098[14] = state[14];
   out_7622924467832861098[15] = state[15];
   out_7622924467832861098[16] = state[16];
   out_7622924467832861098[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1535588408927227106) {
   out_1535588408927227106[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1535588408927227106[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1535588408927227106[2] = 0;
   out_1535588408927227106[3] = 0;
   out_1535588408927227106[4] = 0;
   out_1535588408927227106[5] = 0;
   out_1535588408927227106[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1535588408927227106[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1535588408927227106[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1535588408927227106[9] = 0;
   out_1535588408927227106[10] = 0;
   out_1535588408927227106[11] = 0;
   out_1535588408927227106[12] = 0;
   out_1535588408927227106[13] = 0;
   out_1535588408927227106[14] = 0;
   out_1535588408927227106[15] = 0;
   out_1535588408927227106[16] = 0;
   out_1535588408927227106[17] = 0;
   out_1535588408927227106[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1535588408927227106[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1535588408927227106[20] = 0;
   out_1535588408927227106[21] = 0;
   out_1535588408927227106[22] = 0;
   out_1535588408927227106[23] = 0;
   out_1535588408927227106[24] = 0;
   out_1535588408927227106[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1535588408927227106[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1535588408927227106[27] = 0;
   out_1535588408927227106[28] = 0;
   out_1535588408927227106[29] = 0;
   out_1535588408927227106[30] = 0;
   out_1535588408927227106[31] = 0;
   out_1535588408927227106[32] = 0;
   out_1535588408927227106[33] = 0;
   out_1535588408927227106[34] = 0;
   out_1535588408927227106[35] = 0;
   out_1535588408927227106[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1535588408927227106[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1535588408927227106[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1535588408927227106[39] = 0;
   out_1535588408927227106[40] = 0;
   out_1535588408927227106[41] = 0;
   out_1535588408927227106[42] = 0;
   out_1535588408927227106[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1535588408927227106[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1535588408927227106[45] = 0;
   out_1535588408927227106[46] = 0;
   out_1535588408927227106[47] = 0;
   out_1535588408927227106[48] = 0;
   out_1535588408927227106[49] = 0;
   out_1535588408927227106[50] = 0;
   out_1535588408927227106[51] = 0;
   out_1535588408927227106[52] = 0;
   out_1535588408927227106[53] = 0;
   out_1535588408927227106[54] = 0;
   out_1535588408927227106[55] = 0;
   out_1535588408927227106[56] = 0;
   out_1535588408927227106[57] = 1;
   out_1535588408927227106[58] = 0;
   out_1535588408927227106[59] = 0;
   out_1535588408927227106[60] = 0;
   out_1535588408927227106[61] = 0;
   out_1535588408927227106[62] = 0;
   out_1535588408927227106[63] = 0;
   out_1535588408927227106[64] = 0;
   out_1535588408927227106[65] = 0;
   out_1535588408927227106[66] = dt;
   out_1535588408927227106[67] = 0;
   out_1535588408927227106[68] = 0;
   out_1535588408927227106[69] = 0;
   out_1535588408927227106[70] = 0;
   out_1535588408927227106[71] = 0;
   out_1535588408927227106[72] = 0;
   out_1535588408927227106[73] = 0;
   out_1535588408927227106[74] = 0;
   out_1535588408927227106[75] = 0;
   out_1535588408927227106[76] = 1;
   out_1535588408927227106[77] = 0;
   out_1535588408927227106[78] = 0;
   out_1535588408927227106[79] = 0;
   out_1535588408927227106[80] = 0;
   out_1535588408927227106[81] = 0;
   out_1535588408927227106[82] = 0;
   out_1535588408927227106[83] = 0;
   out_1535588408927227106[84] = 0;
   out_1535588408927227106[85] = dt;
   out_1535588408927227106[86] = 0;
   out_1535588408927227106[87] = 0;
   out_1535588408927227106[88] = 0;
   out_1535588408927227106[89] = 0;
   out_1535588408927227106[90] = 0;
   out_1535588408927227106[91] = 0;
   out_1535588408927227106[92] = 0;
   out_1535588408927227106[93] = 0;
   out_1535588408927227106[94] = 0;
   out_1535588408927227106[95] = 1;
   out_1535588408927227106[96] = 0;
   out_1535588408927227106[97] = 0;
   out_1535588408927227106[98] = 0;
   out_1535588408927227106[99] = 0;
   out_1535588408927227106[100] = 0;
   out_1535588408927227106[101] = 0;
   out_1535588408927227106[102] = 0;
   out_1535588408927227106[103] = 0;
   out_1535588408927227106[104] = dt;
   out_1535588408927227106[105] = 0;
   out_1535588408927227106[106] = 0;
   out_1535588408927227106[107] = 0;
   out_1535588408927227106[108] = 0;
   out_1535588408927227106[109] = 0;
   out_1535588408927227106[110] = 0;
   out_1535588408927227106[111] = 0;
   out_1535588408927227106[112] = 0;
   out_1535588408927227106[113] = 0;
   out_1535588408927227106[114] = 1;
   out_1535588408927227106[115] = 0;
   out_1535588408927227106[116] = 0;
   out_1535588408927227106[117] = 0;
   out_1535588408927227106[118] = 0;
   out_1535588408927227106[119] = 0;
   out_1535588408927227106[120] = 0;
   out_1535588408927227106[121] = 0;
   out_1535588408927227106[122] = 0;
   out_1535588408927227106[123] = 0;
   out_1535588408927227106[124] = 0;
   out_1535588408927227106[125] = 0;
   out_1535588408927227106[126] = 0;
   out_1535588408927227106[127] = 0;
   out_1535588408927227106[128] = 0;
   out_1535588408927227106[129] = 0;
   out_1535588408927227106[130] = 0;
   out_1535588408927227106[131] = 0;
   out_1535588408927227106[132] = 0;
   out_1535588408927227106[133] = 1;
   out_1535588408927227106[134] = 0;
   out_1535588408927227106[135] = 0;
   out_1535588408927227106[136] = 0;
   out_1535588408927227106[137] = 0;
   out_1535588408927227106[138] = 0;
   out_1535588408927227106[139] = 0;
   out_1535588408927227106[140] = 0;
   out_1535588408927227106[141] = 0;
   out_1535588408927227106[142] = 0;
   out_1535588408927227106[143] = 0;
   out_1535588408927227106[144] = 0;
   out_1535588408927227106[145] = 0;
   out_1535588408927227106[146] = 0;
   out_1535588408927227106[147] = 0;
   out_1535588408927227106[148] = 0;
   out_1535588408927227106[149] = 0;
   out_1535588408927227106[150] = 0;
   out_1535588408927227106[151] = 0;
   out_1535588408927227106[152] = 1;
   out_1535588408927227106[153] = 0;
   out_1535588408927227106[154] = 0;
   out_1535588408927227106[155] = 0;
   out_1535588408927227106[156] = 0;
   out_1535588408927227106[157] = 0;
   out_1535588408927227106[158] = 0;
   out_1535588408927227106[159] = 0;
   out_1535588408927227106[160] = 0;
   out_1535588408927227106[161] = 0;
   out_1535588408927227106[162] = 0;
   out_1535588408927227106[163] = 0;
   out_1535588408927227106[164] = 0;
   out_1535588408927227106[165] = 0;
   out_1535588408927227106[166] = 0;
   out_1535588408927227106[167] = 0;
   out_1535588408927227106[168] = 0;
   out_1535588408927227106[169] = 0;
   out_1535588408927227106[170] = 0;
   out_1535588408927227106[171] = 1;
   out_1535588408927227106[172] = 0;
   out_1535588408927227106[173] = 0;
   out_1535588408927227106[174] = 0;
   out_1535588408927227106[175] = 0;
   out_1535588408927227106[176] = 0;
   out_1535588408927227106[177] = 0;
   out_1535588408927227106[178] = 0;
   out_1535588408927227106[179] = 0;
   out_1535588408927227106[180] = 0;
   out_1535588408927227106[181] = 0;
   out_1535588408927227106[182] = 0;
   out_1535588408927227106[183] = 0;
   out_1535588408927227106[184] = 0;
   out_1535588408927227106[185] = 0;
   out_1535588408927227106[186] = 0;
   out_1535588408927227106[187] = 0;
   out_1535588408927227106[188] = 0;
   out_1535588408927227106[189] = 0;
   out_1535588408927227106[190] = 1;
   out_1535588408927227106[191] = 0;
   out_1535588408927227106[192] = 0;
   out_1535588408927227106[193] = 0;
   out_1535588408927227106[194] = 0;
   out_1535588408927227106[195] = 0;
   out_1535588408927227106[196] = 0;
   out_1535588408927227106[197] = 0;
   out_1535588408927227106[198] = 0;
   out_1535588408927227106[199] = 0;
   out_1535588408927227106[200] = 0;
   out_1535588408927227106[201] = 0;
   out_1535588408927227106[202] = 0;
   out_1535588408927227106[203] = 0;
   out_1535588408927227106[204] = 0;
   out_1535588408927227106[205] = 0;
   out_1535588408927227106[206] = 0;
   out_1535588408927227106[207] = 0;
   out_1535588408927227106[208] = 0;
   out_1535588408927227106[209] = 1;
   out_1535588408927227106[210] = 0;
   out_1535588408927227106[211] = 0;
   out_1535588408927227106[212] = 0;
   out_1535588408927227106[213] = 0;
   out_1535588408927227106[214] = 0;
   out_1535588408927227106[215] = 0;
   out_1535588408927227106[216] = 0;
   out_1535588408927227106[217] = 0;
   out_1535588408927227106[218] = 0;
   out_1535588408927227106[219] = 0;
   out_1535588408927227106[220] = 0;
   out_1535588408927227106[221] = 0;
   out_1535588408927227106[222] = 0;
   out_1535588408927227106[223] = 0;
   out_1535588408927227106[224] = 0;
   out_1535588408927227106[225] = 0;
   out_1535588408927227106[226] = 0;
   out_1535588408927227106[227] = 0;
   out_1535588408927227106[228] = 1;
   out_1535588408927227106[229] = 0;
   out_1535588408927227106[230] = 0;
   out_1535588408927227106[231] = 0;
   out_1535588408927227106[232] = 0;
   out_1535588408927227106[233] = 0;
   out_1535588408927227106[234] = 0;
   out_1535588408927227106[235] = 0;
   out_1535588408927227106[236] = 0;
   out_1535588408927227106[237] = 0;
   out_1535588408927227106[238] = 0;
   out_1535588408927227106[239] = 0;
   out_1535588408927227106[240] = 0;
   out_1535588408927227106[241] = 0;
   out_1535588408927227106[242] = 0;
   out_1535588408927227106[243] = 0;
   out_1535588408927227106[244] = 0;
   out_1535588408927227106[245] = 0;
   out_1535588408927227106[246] = 0;
   out_1535588408927227106[247] = 1;
   out_1535588408927227106[248] = 0;
   out_1535588408927227106[249] = 0;
   out_1535588408927227106[250] = 0;
   out_1535588408927227106[251] = 0;
   out_1535588408927227106[252] = 0;
   out_1535588408927227106[253] = 0;
   out_1535588408927227106[254] = 0;
   out_1535588408927227106[255] = 0;
   out_1535588408927227106[256] = 0;
   out_1535588408927227106[257] = 0;
   out_1535588408927227106[258] = 0;
   out_1535588408927227106[259] = 0;
   out_1535588408927227106[260] = 0;
   out_1535588408927227106[261] = 0;
   out_1535588408927227106[262] = 0;
   out_1535588408927227106[263] = 0;
   out_1535588408927227106[264] = 0;
   out_1535588408927227106[265] = 0;
   out_1535588408927227106[266] = 1;
   out_1535588408927227106[267] = 0;
   out_1535588408927227106[268] = 0;
   out_1535588408927227106[269] = 0;
   out_1535588408927227106[270] = 0;
   out_1535588408927227106[271] = 0;
   out_1535588408927227106[272] = 0;
   out_1535588408927227106[273] = 0;
   out_1535588408927227106[274] = 0;
   out_1535588408927227106[275] = 0;
   out_1535588408927227106[276] = 0;
   out_1535588408927227106[277] = 0;
   out_1535588408927227106[278] = 0;
   out_1535588408927227106[279] = 0;
   out_1535588408927227106[280] = 0;
   out_1535588408927227106[281] = 0;
   out_1535588408927227106[282] = 0;
   out_1535588408927227106[283] = 0;
   out_1535588408927227106[284] = 0;
   out_1535588408927227106[285] = 1;
   out_1535588408927227106[286] = 0;
   out_1535588408927227106[287] = 0;
   out_1535588408927227106[288] = 0;
   out_1535588408927227106[289] = 0;
   out_1535588408927227106[290] = 0;
   out_1535588408927227106[291] = 0;
   out_1535588408927227106[292] = 0;
   out_1535588408927227106[293] = 0;
   out_1535588408927227106[294] = 0;
   out_1535588408927227106[295] = 0;
   out_1535588408927227106[296] = 0;
   out_1535588408927227106[297] = 0;
   out_1535588408927227106[298] = 0;
   out_1535588408927227106[299] = 0;
   out_1535588408927227106[300] = 0;
   out_1535588408927227106[301] = 0;
   out_1535588408927227106[302] = 0;
   out_1535588408927227106[303] = 0;
   out_1535588408927227106[304] = 1;
   out_1535588408927227106[305] = 0;
   out_1535588408927227106[306] = 0;
   out_1535588408927227106[307] = 0;
   out_1535588408927227106[308] = 0;
   out_1535588408927227106[309] = 0;
   out_1535588408927227106[310] = 0;
   out_1535588408927227106[311] = 0;
   out_1535588408927227106[312] = 0;
   out_1535588408927227106[313] = 0;
   out_1535588408927227106[314] = 0;
   out_1535588408927227106[315] = 0;
   out_1535588408927227106[316] = 0;
   out_1535588408927227106[317] = 0;
   out_1535588408927227106[318] = 0;
   out_1535588408927227106[319] = 0;
   out_1535588408927227106[320] = 0;
   out_1535588408927227106[321] = 0;
   out_1535588408927227106[322] = 0;
   out_1535588408927227106[323] = 1;
}
void h_4(double *state, double *unused, double *out_7586841748825405274) {
   out_7586841748825405274[0] = state[6] + state[9];
   out_7586841748825405274[1] = state[7] + state[10];
   out_7586841748825405274[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6498135109500983558) {
   out_6498135109500983558[0] = 0;
   out_6498135109500983558[1] = 0;
   out_6498135109500983558[2] = 0;
   out_6498135109500983558[3] = 0;
   out_6498135109500983558[4] = 0;
   out_6498135109500983558[5] = 0;
   out_6498135109500983558[6] = 1;
   out_6498135109500983558[7] = 0;
   out_6498135109500983558[8] = 0;
   out_6498135109500983558[9] = 1;
   out_6498135109500983558[10] = 0;
   out_6498135109500983558[11] = 0;
   out_6498135109500983558[12] = 0;
   out_6498135109500983558[13] = 0;
   out_6498135109500983558[14] = 0;
   out_6498135109500983558[15] = 0;
   out_6498135109500983558[16] = 0;
   out_6498135109500983558[17] = 0;
   out_6498135109500983558[18] = 0;
   out_6498135109500983558[19] = 0;
   out_6498135109500983558[20] = 0;
   out_6498135109500983558[21] = 0;
   out_6498135109500983558[22] = 0;
   out_6498135109500983558[23] = 0;
   out_6498135109500983558[24] = 0;
   out_6498135109500983558[25] = 1;
   out_6498135109500983558[26] = 0;
   out_6498135109500983558[27] = 0;
   out_6498135109500983558[28] = 1;
   out_6498135109500983558[29] = 0;
   out_6498135109500983558[30] = 0;
   out_6498135109500983558[31] = 0;
   out_6498135109500983558[32] = 0;
   out_6498135109500983558[33] = 0;
   out_6498135109500983558[34] = 0;
   out_6498135109500983558[35] = 0;
   out_6498135109500983558[36] = 0;
   out_6498135109500983558[37] = 0;
   out_6498135109500983558[38] = 0;
   out_6498135109500983558[39] = 0;
   out_6498135109500983558[40] = 0;
   out_6498135109500983558[41] = 0;
   out_6498135109500983558[42] = 0;
   out_6498135109500983558[43] = 0;
   out_6498135109500983558[44] = 1;
   out_6498135109500983558[45] = 0;
   out_6498135109500983558[46] = 0;
   out_6498135109500983558[47] = 1;
   out_6498135109500983558[48] = 0;
   out_6498135109500983558[49] = 0;
   out_6498135109500983558[50] = 0;
   out_6498135109500983558[51] = 0;
   out_6498135109500983558[52] = 0;
   out_6498135109500983558[53] = 0;
}
void h_10(double *state, double *unused, double *out_2103425319678365960) {
   out_2103425319678365960[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2103425319678365960[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2103425319678365960[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8569433640826937727) {
   out_8569433640826937727[0] = 0;
   out_8569433640826937727[1] = 9.8100000000000005*cos(state[1]);
   out_8569433640826937727[2] = 0;
   out_8569433640826937727[3] = 0;
   out_8569433640826937727[4] = -state[8];
   out_8569433640826937727[5] = state[7];
   out_8569433640826937727[6] = 0;
   out_8569433640826937727[7] = state[5];
   out_8569433640826937727[8] = -state[4];
   out_8569433640826937727[9] = 0;
   out_8569433640826937727[10] = 0;
   out_8569433640826937727[11] = 0;
   out_8569433640826937727[12] = 1;
   out_8569433640826937727[13] = 0;
   out_8569433640826937727[14] = 0;
   out_8569433640826937727[15] = 1;
   out_8569433640826937727[16] = 0;
   out_8569433640826937727[17] = 0;
   out_8569433640826937727[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8569433640826937727[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8569433640826937727[20] = 0;
   out_8569433640826937727[21] = state[8];
   out_8569433640826937727[22] = 0;
   out_8569433640826937727[23] = -state[6];
   out_8569433640826937727[24] = -state[5];
   out_8569433640826937727[25] = 0;
   out_8569433640826937727[26] = state[3];
   out_8569433640826937727[27] = 0;
   out_8569433640826937727[28] = 0;
   out_8569433640826937727[29] = 0;
   out_8569433640826937727[30] = 0;
   out_8569433640826937727[31] = 1;
   out_8569433640826937727[32] = 0;
   out_8569433640826937727[33] = 0;
   out_8569433640826937727[34] = 1;
   out_8569433640826937727[35] = 0;
   out_8569433640826937727[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8569433640826937727[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8569433640826937727[38] = 0;
   out_8569433640826937727[39] = -state[7];
   out_8569433640826937727[40] = state[6];
   out_8569433640826937727[41] = 0;
   out_8569433640826937727[42] = state[4];
   out_8569433640826937727[43] = -state[3];
   out_8569433640826937727[44] = 0;
   out_8569433640826937727[45] = 0;
   out_8569433640826937727[46] = 0;
   out_8569433640826937727[47] = 0;
   out_8569433640826937727[48] = 0;
   out_8569433640826937727[49] = 0;
   out_8569433640826937727[50] = 1;
   out_8569433640826937727[51] = 0;
   out_8569433640826937727[52] = 0;
   out_8569433640826937727[53] = 1;
}
void h_13(double *state, double *unused, double *out_8950578907799282606) {
   out_8950578907799282606[0] = state[3];
   out_8950578907799282606[1] = state[4];
   out_8950578907799282606[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3285861284168650757) {
   out_3285861284168650757[0] = 0;
   out_3285861284168650757[1] = 0;
   out_3285861284168650757[2] = 0;
   out_3285861284168650757[3] = 1;
   out_3285861284168650757[4] = 0;
   out_3285861284168650757[5] = 0;
   out_3285861284168650757[6] = 0;
   out_3285861284168650757[7] = 0;
   out_3285861284168650757[8] = 0;
   out_3285861284168650757[9] = 0;
   out_3285861284168650757[10] = 0;
   out_3285861284168650757[11] = 0;
   out_3285861284168650757[12] = 0;
   out_3285861284168650757[13] = 0;
   out_3285861284168650757[14] = 0;
   out_3285861284168650757[15] = 0;
   out_3285861284168650757[16] = 0;
   out_3285861284168650757[17] = 0;
   out_3285861284168650757[18] = 0;
   out_3285861284168650757[19] = 0;
   out_3285861284168650757[20] = 0;
   out_3285861284168650757[21] = 0;
   out_3285861284168650757[22] = 1;
   out_3285861284168650757[23] = 0;
   out_3285861284168650757[24] = 0;
   out_3285861284168650757[25] = 0;
   out_3285861284168650757[26] = 0;
   out_3285861284168650757[27] = 0;
   out_3285861284168650757[28] = 0;
   out_3285861284168650757[29] = 0;
   out_3285861284168650757[30] = 0;
   out_3285861284168650757[31] = 0;
   out_3285861284168650757[32] = 0;
   out_3285861284168650757[33] = 0;
   out_3285861284168650757[34] = 0;
   out_3285861284168650757[35] = 0;
   out_3285861284168650757[36] = 0;
   out_3285861284168650757[37] = 0;
   out_3285861284168650757[38] = 0;
   out_3285861284168650757[39] = 0;
   out_3285861284168650757[40] = 0;
   out_3285861284168650757[41] = 1;
   out_3285861284168650757[42] = 0;
   out_3285861284168650757[43] = 0;
   out_3285861284168650757[44] = 0;
   out_3285861284168650757[45] = 0;
   out_3285861284168650757[46] = 0;
   out_3285861284168650757[47] = 0;
   out_3285861284168650757[48] = 0;
   out_3285861284168650757[49] = 0;
   out_3285861284168650757[50] = 0;
   out_3285861284168650757[51] = 0;
   out_3285861284168650757[52] = 0;
   out_3285861284168650757[53] = 0;
}
void h_14(double *state, double *unused, double *out_8997150811763687394) {
   out_8997150811763687394[0] = state[6];
   out_8997150811763687394[1] = state[7];
   out_8997150811763687394[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2534894253161499029) {
   out_2534894253161499029[0] = 0;
   out_2534894253161499029[1] = 0;
   out_2534894253161499029[2] = 0;
   out_2534894253161499029[3] = 0;
   out_2534894253161499029[4] = 0;
   out_2534894253161499029[5] = 0;
   out_2534894253161499029[6] = 1;
   out_2534894253161499029[7] = 0;
   out_2534894253161499029[8] = 0;
   out_2534894253161499029[9] = 0;
   out_2534894253161499029[10] = 0;
   out_2534894253161499029[11] = 0;
   out_2534894253161499029[12] = 0;
   out_2534894253161499029[13] = 0;
   out_2534894253161499029[14] = 0;
   out_2534894253161499029[15] = 0;
   out_2534894253161499029[16] = 0;
   out_2534894253161499029[17] = 0;
   out_2534894253161499029[18] = 0;
   out_2534894253161499029[19] = 0;
   out_2534894253161499029[20] = 0;
   out_2534894253161499029[21] = 0;
   out_2534894253161499029[22] = 0;
   out_2534894253161499029[23] = 0;
   out_2534894253161499029[24] = 0;
   out_2534894253161499029[25] = 1;
   out_2534894253161499029[26] = 0;
   out_2534894253161499029[27] = 0;
   out_2534894253161499029[28] = 0;
   out_2534894253161499029[29] = 0;
   out_2534894253161499029[30] = 0;
   out_2534894253161499029[31] = 0;
   out_2534894253161499029[32] = 0;
   out_2534894253161499029[33] = 0;
   out_2534894253161499029[34] = 0;
   out_2534894253161499029[35] = 0;
   out_2534894253161499029[36] = 0;
   out_2534894253161499029[37] = 0;
   out_2534894253161499029[38] = 0;
   out_2534894253161499029[39] = 0;
   out_2534894253161499029[40] = 0;
   out_2534894253161499029[41] = 0;
   out_2534894253161499029[42] = 0;
   out_2534894253161499029[43] = 0;
   out_2534894253161499029[44] = 1;
   out_2534894253161499029[45] = 0;
   out_2534894253161499029[46] = 0;
   out_2534894253161499029[47] = 0;
   out_2534894253161499029[48] = 0;
   out_2534894253161499029[49] = 0;
   out_2534894253161499029[50] = 0;
   out_2534894253161499029[51] = 0;
   out_2534894253161499029[52] = 0;
   out_2534894253161499029[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_6630910257253618710) {
  err_fun(nom_x, delta_x, out_6630910257253618710);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7267788934494269832) {
  inv_err_fun(nom_x, true_x, out_7267788934494269832);
}
void pose_H_mod_fun(double *state, double *out_4678436383594686697) {
  H_mod_fun(state, out_4678436383594686697);
}
void pose_f_fun(double *state, double dt, double *out_7622924467832861098) {
  f_fun(state,  dt, out_7622924467832861098);
}
void pose_F_fun(double *state, double dt, double *out_1535588408927227106) {
  F_fun(state,  dt, out_1535588408927227106);
}
void pose_h_4(double *state, double *unused, double *out_7586841748825405274) {
  h_4(state, unused, out_7586841748825405274);
}
void pose_H_4(double *state, double *unused, double *out_6498135109500983558) {
  H_4(state, unused, out_6498135109500983558);
}
void pose_h_10(double *state, double *unused, double *out_2103425319678365960) {
  h_10(state, unused, out_2103425319678365960);
}
void pose_H_10(double *state, double *unused, double *out_8569433640826937727) {
  H_10(state, unused, out_8569433640826937727);
}
void pose_h_13(double *state, double *unused, double *out_8950578907799282606) {
  h_13(state, unused, out_8950578907799282606);
}
void pose_H_13(double *state, double *unused, double *out_3285861284168650757) {
  H_13(state, unused, out_3285861284168650757);
}
void pose_h_14(double *state, double *unused, double *out_8997150811763687394) {
  h_14(state, unused, out_8997150811763687394);
}
void pose_H_14(double *state, double *unused, double *out_2534894253161499029) {
  H_14(state, unused, out_2534894253161499029);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
