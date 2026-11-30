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
void err_fun(double *nom_x, double *delta_x, double *out_3294933529312026479) {
   out_3294933529312026479[0] = delta_x[0] + nom_x[0];
   out_3294933529312026479[1] = delta_x[1] + nom_x[1];
   out_3294933529312026479[2] = delta_x[2] + nom_x[2];
   out_3294933529312026479[3] = delta_x[3] + nom_x[3];
   out_3294933529312026479[4] = delta_x[4] + nom_x[4];
   out_3294933529312026479[5] = delta_x[5] + nom_x[5];
   out_3294933529312026479[6] = delta_x[6] + nom_x[6];
   out_3294933529312026479[7] = delta_x[7] + nom_x[7];
   out_3294933529312026479[8] = delta_x[8] + nom_x[8];
   out_3294933529312026479[9] = delta_x[9] + nom_x[9];
   out_3294933529312026479[10] = delta_x[10] + nom_x[10];
   out_3294933529312026479[11] = delta_x[11] + nom_x[11];
   out_3294933529312026479[12] = delta_x[12] + nom_x[12];
   out_3294933529312026479[13] = delta_x[13] + nom_x[13];
   out_3294933529312026479[14] = delta_x[14] + nom_x[14];
   out_3294933529312026479[15] = delta_x[15] + nom_x[15];
   out_3294933529312026479[16] = delta_x[16] + nom_x[16];
   out_3294933529312026479[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3531720301186452409) {
   out_3531720301186452409[0] = -nom_x[0] + true_x[0];
   out_3531720301186452409[1] = -nom_x[1] + true_x[1];
   out_3531720301186452409[2] = -nom_x[2] + true_x[2];
   out_3531720301186452409[3] = -nom_x[3] + true_x[3];
   out_3531720301186452409[4] = -nom_x[4] + true_x[4];
   out_3531720301186452409[5] = -nom_x[5] + true_x[5];
   out_3531720301186452409[6] = -nom_x[6] + true_x[6];
   out_3531720301186452409[7] = -nom_x[7] + true_x[7];
   out_3531720301186452409[8] = -nom_x[8] + true_x[8];
   out_3531720301186452409[9] = -nom_x[9] + true_x[9];
   out_3531720301186452409[10] = -nom_x[10] + true_x[10];
   out_3531720301186452409[11] = -nom_x[11] + true_x[11];
   out_3531720301186452409[12] = -nom_x[12] + true_x[12];
   out_3531720301186452409[13] = -nom_x[13] + true_x[13];
   out_3531720301186452409[14] = -nom_x[14] + true_x[14];
   out_3531720301186452409[15] = -nom_x[15] + true_x[15];
   out_3531720301186452409[16] = -nom_x[16] + true_x[16];
   out_3531720301186452409[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4923233643560399897) {
   out_4923233643560399897[0] = 1.0;
   out_4923233643560399897[1] = 0.0;
   out_4923233643560399897[2] = 0.0;
   out_4923233643560399897[3] = 0.0;
   out_4923233643560399897[4] = 0.0;
   out_4923233643560399897[5] = 0.0;
   out_4923233643560399897[6] = 0.0;
   out_4923233643560399897[7] = 0.0;
   out_4923233643560399897[8] = 0.0;
   out_4923233643560399897[9] = 0.0;
   out_4923233643560399897[10] = 0.0;
   out_4923233643560399897[11] = 0.0;
   out_4923233643560399897[12] = 0.0;
   out_4923233643560399897[13] = 0.0;
   out_4923233643560399897[14] = 0.0;
   out_4923233643560399897[15] = 0.0;
   out_4923233643560399897[16] = 0.0;
   out_4923233643560399897[17] = 0.0;
   out_4923233643560399897[18] = 0.0;
   out_4923233643560399897[19] = 1.0;
   out_4923233643560399897[20] = 0.0;
   out_4923233643560399897[21] = 0.0;
   out_4923233643560399897[22] = 0.0;
   out_4923233643560399897[23] = 0.0;
   out_4923233643560399897[24] = 0.0;
   out_4923233643560399897[25] = 0.0;
   out_4923233643560399897[26] = 0.0;
   out_4923233643560399897[27] = 0.0;
   out_4923233643560399897[28] = 0.0;
   out_4923233643560399897[29] = 0.0;
   out_4923233643560399897[30] = 0.0;
   out_4923233643560399897[31] = 0.0;
   out_4923233643560399897[32] = 0.0;
   out_4923233643560399897[33] = 0.0;
   out_4923233643560399897[34] = 0.0;
   out_4923233643560399897[35] = 0.0;
   out_4923233643560399897[36] = 0.0;
   out_4923233643560399897[37] = 0.0;
   out_4923233643560399897[38] = 1.0;
   out_4923233643560399897[39] = 0.0;
   out_4923233643560399897[40] = 0.0;
   out_4923233643560399897[41] = 0.0;
   out_4923233643560399897[42] = 0.0;
   out_4923233643560399897[43] = 0.0;
   out_4923233643560399897[44] = 0.0;
   out_4923233643560399897[45] = 0.0;
   out_4923233643560399897[46] = 0.0;
   out_4923233643560399897[47] = 0.0;
   out_4923233643560399897[48] = 0.0;
   out_4923233643560399897[49] = 0.0;
   out_4923233643560399897[50] = 0.0;
   out_4923233643560399897[51] = 0.0;
   out_4923233643560399897[52] = 0.0;
   out_4923233643560399897[53] = 0.0;
   out_4923233643560399897[54] = 0.0;
   out_4923233643560399897[55] = 0.0;
   out_4923233643560399897[56] = 0.0;
   out_4923233643560399897[57] = 1.0;
   out_4923233643560399897[58] = 0.0;
   out_4923233643560399897[59] = 0.0;
   out_4923233643560399897[60] = 0.0;
   out_4923233643560399897[61] = 0.0;
   out_4923233643560399897[62] = 0.0;
   out_4923233643560399897[63] = 0.0;
   out_4923233643560399897[64] = 0.0;
   out_4923233643560399897[65] = 0.0;
   out_4923233643560399897[66] = 0.0;
   out_4923233643560399897[67] = 0.0;
   out_4923233643560399897[68] = 0.0;
   out_4923233643560399897[69] = 0.0;
   out_4923233643560399897[70] = 0.0;
   out_4923233643560399897[71] = 0.0;
   out_4923233643560399897[72] = 0.0;
   out_4923233643560399897[73] = 0.0;
   out_4923233643560399897[74] = 0.0;
   out_4923233643560399897[75] = 0.0;
   out_4923233643560399897[76] = 1.0;
   out_4923233643560399897[77] = 0.0;
   out_4923233643560399897[78] = 0.0;
   out_4923233643560399897[79] = 0.0;
   out_4923233643560399897[80] = 0.0;
   out_4923233643560399897[81] = 0.0;
   out_4923233643560399897[82] = 0.0;
   out_4923233643560399897[83] = 0.0;
   out_4923233643560399897[84] = 0.0;
   out_4923233643560399897[85] = 0.0;
   out_4923233643560399897[86] = 0.0;
   out_4923233643560399897[87] = 0.0;
   out_4923233643560399897[88] = 0.0;
   out_4923233643560399897[89] = 0.0;
   out_4923233643560399897[90] = 0.0;
   out_4923233643560399897[91] = 0.0;
   out_4923233643560399897[92] = 0.0;
   out_4923233643560399897[93] = 0.0;
   out_4923233643560399897[94] = 0.0;
   out_4923233643560399897[95] = 1.0;
   out_4923233643560399897[96] = 0.0;
   out_4923233643560399897[97] = 0.0;
   out_4923233643560399897[98] = 0.0;
   out_4923233643560399897[99] = 0.0;
   out_4923233643560399897[100] = 0.0;
   out_4923233643560399897[101] = 0.0;
   out_4923233643560399897[102] = 0.0;
   out_4923233643560399897[103] = 0.0;
   out_4923233643560399897[104] = 0.0;
   out_4923233643560399897[105] = 0.0;
   out_4923233643560399897[106] = 0.0;
   out_4923233643560399897[107] = 0.0;
   out_4923233643560399897[108] = 0.0;
   out_4923233643560399897[109] = 0.0;
   out_4923233643560399897[110] = 0.0;
   out_4923233643560399897[111] = 0.0;
   out_4923233643560399897[112] = 0.0;
   out_4923233643560399897[113] = 0.0;
   out_4923233643560399897[114] = 1.0;
   out_4923233643560399897[115] = 0.0;
   out_4923233643560399897[116] = 0.0;
   out_4923233643560399897[117] = 0.0;
   out_4923233643560399897[118] = 0.0;
   out_4923233643560399897[119] = 0.0;
   out_4923233643560399897[120] = 0.0;
   out_4923233643560399897[121] = 0.0;
   out_4923233643560399897[122] = 0.0;
   out_4923233643560399897[123] = 0.0;
   out_4923233643560399897[124] = 0.0;
   out_4923233643560399897[125] = 0.0;
   out_4923233643560399897[126] = 0.0;
   out_4923233643560399897[127] = 0.0;
   out_4923233643560399897[128] = 0.0;
   out_4923233643560399897[129] = 0.0;
   out_4923233643560399897[130] = 0.0;
   out_4923233643560399897[131] = 0.0;
   out_4923233643560399897[132] = 0.0;
   out_4923233643560399897[133] = 1.0;
   out_4923233643560399897[134] = 0.0;
   out_4923233643560399897[135] = 0.0;
   out_4923233643560399897[136] = 0.0;
   out_4923233643560399897[137] = 0.0;
   out_4923233643560399897[138] = 0.0;
   out_4923233643560399897[139] = 0.0;
   out_4923233643560399897[140] = 0.0;
   out_4923233643560399897[141] = 0.0;
   out_4923233643560399897[142] = 0.0;
   out_4923233643560399897[143] = 0.0;
   out_4923233643560399897[144] = 0.0;
   out_4923233643560399897[145] = 0.0;
   out_4923233643560399897[146] = 0.0;
   out_4923233643560399897[147] = 0.0;
   out_4923233643560399897[148] = 0.0;
   out_4923233643560399897[149] = 0.0;
   out_4923233643560399897[150] = 0.0;
   out_4923233643560399897[151] = 0.0;
   out_4923233643560399897[152] = 1.0;
   out_4923233643560399897[153] = 0.0;
   out_4923233643560399897[154] = 0.0;
   out_4923233643560399897[155] = 0.0;
   out_4923233643560399897[156] = 0.0;
   out_4923233643560399897[157] = 0.0;
   out_4923233643560399897[158] = 0.0;
   out_4923233643560399897[159] = 0.0;
   out_4923233643560399897[160] = 0.0;
   out_4923233643560399897[161] = 0.0;
   out_4923233643560399897[162] = 0.0;
   out_4923233643560399897[163] = 0.0;
   out_4923233643560399897[164] = 0.0;
   out_4923233643560399897[165] = 0.0;
   out_4923233643560399897[166] = 0.0;
   out_4923233643560399897[167] = 0.0;
   out_4923233643560399897[168] = 0.0;
   out_4923233643560399897[169] = 0.0;
   out_4923233643560399897[170] = 0.0;
   out_4923233643560399897[171] = 1.0;
   out_4923233643560399897[172] = 0.0;
   out_4923233643560399897[173] = 0.0;
   out_4923233643560399897[174] = 0.0;
   out_4923233643560399897[175] = 0.0;
   out_4923233643560399897[176] = 0.0;
   out_4923233643560399897[177] = 0.0;
   out_4923233643560399897[178] = 0.0;
   out_4923233643560399897[179] = 0.0;
   out_4923233643560399897[180] = 0.0;
   out_4923233643560399897[181] = 0.0;
   out_4923233643560399897[182] = 0.0;
   out_4923233643560399897[183] = 0.0;
   out_4923233643560399897[184] = 0.0;
   out_4923233643560399897[185] = 0.0;
   out_4923233643560399897[186] = 0.0;
   out_4923233643560399897[187] = 0.0;
   out_4923233643560399897[188] = 0.0;
   out_4923233643560399897[189] = 0.0;
   out_4923233643560399897[190] = 1.0;
   out_4923233643560399897[191] = 0.0;
   out_4923233643560399897[192] = 0.0;
   out_4923233643560399897[193] = 0.0;
   out_4923233643560399897[194] = 0.0;
   out_4923233643560399897[195] = 0.0;
   out_4923233643560399897[196] = 0.0;
   out_4923233643560399897[197] = 0.0;
   out_4923233643560399897[198] = 0.0;
   out_4923233643560399897[199] = 0.0;
   out_4923233643560399897[200] = 0.0;
   out_4923233643560399897[201] = 0.0;
   out_4923233643560399897[202] = 0.0;
   out_4923233643560399897[203] = 0.0;
   out_4923233643560399897[204] = 0.0;
   out_4923233643560399897[205] = 0.0;
   out_4923233643560399897[206] = 0.0;
   out_4923233643560399897[207] = 0.0;
   out_4923233643560399897[208] = 0.0;
   out_4923233643560399897[209] = 1.0;
   out_4923233643560399897[210] = 0.0;
   out_4923233643560399897[211] = 0.0;
   out_4923233643560399897[212] = 0.0;
   out_4923233643560399897[213] = 0.0;
   out_4923233643560399897[214] = 0.0;
   out_4923233643560399897[215] = 0.0;
   out_4923233643560399897[216] = 0.0;
   out_4923233643560399897[217] = 0.0;
   out_4923233643560399897[218] = 0.0;
   out_4923233643560399897[219] = 0.0;
   out_4923233643560399897[220] = 0.0;
   out_4923233643560399897[221] = 0.0;
   out_4923233643560399897[222] = 0.0;
   out_4923233643560399897[223] = 0.0;
   out_4923233643560399897[224] = 0.0;
   out_4923233643560399897[225] = 0.0;
   out_4923233643560399897[226] = 0.0;
   out_4923233643560399897[227] = 0.0;
   out_4923233643560399897[228] = 1.0;
   out_4923233643560399897[229] = 0.0;
   out_4923233643560399897[230] = 0.0;
   out_4923233643560399897[231] = 0.0;
   out_4923233643560399897[232] = 0.0;
   out_4923233643560399897[233] = 0.0;
   out_4923233643560399897[234] = 0.0;
   out_4923233643560399897[235] = 0.0;
   out_4923233643560399897[236] = 0.0;
   out_4923233643560399897[237] = 0.0;
   out_4923233643560399897[238] = 0.0;
   out_4923233643560399897[239] = 0.0;
   out_4923233643560399897[240] = 0.0;
   out_4923233643560399897[241] = 0.0;
   out_4923233643560399897[242] = 0.0;
   out_4923233643560399897[243] = 0.0;
   out_4923233643560399897[244] = 0.0;
   out_4923233643560399897[245] = 0.0;
   out_4923233643560399897[246] = 0.0;
   out_4923233643560399897[247] = 1.0;
   out_4923233643560399897[248] = 0.0;
   out_4923233643560399897[249] = 0.0;
   out_4923233643560399897[250] = 0.0;
   out_4923233643560399897[251] = 0.0;
   out_4923233643560399897[252] = 0.0;
   out_4923233643560399897[253] = 0.0;
   out_4923233643560399897[254] = 0.0;
   out_4923233643560399897[255] = 0.0;
   out_4923233643560399897[256] = 0.0;
   out_4923233643560399897[257] = 0.0;
   out_4923233643560399897[258] = 0.0;
   out_4923233643560399897[259] = 0.0;
   out_4923233643560399897[260] = 0.0;
   out_4923233643560399897[261] = 0.0;
   out_4923233643560399897[262] = 0.0;
   out_4923233643560399897[263] = 0.0;
   out_4923233643560399897[264] = 0.0;
   out_4923233643560399897[265] = 0.0;
   out_4923233643560399897[266] = 1.0;
   out_4923233643560399897[267] = 0.0;
   out_4923233643560399897[268] = 0.0;
   out_4923233643560399897[269] = 0.0;
   out_4923233643560399897[270] = 0.0;
   out_4923233643560399897[271] = 0.0;
   out_4923233643560399897[272] = 0.0;
   out_4923233643560399897[273] = 0.0;
   out_4923233643560399897[274] = 0.0;
   out_4923233643560399897[275] = 0.0;
   out_4923233643560399897[276] = 0.0;
   out_4923233643560399897[277] = 0.0;
   out_4923233643560399897[278] = 0.0;
   out_4923233643560399897[279] = 0.0;
   out_4923233643560399897[280] = 0.0;
   out_4923233643560399897[281] = 0.0;
   out_4923233643560399897[282] = 0.0;
   out_4923233643560399897[283] = 0.0;
   out_4923233643560399897[284] = 0.0;
   out_4923233643560399897[285] = 1.0;
   out_4923233643560399897[286] = 0.0;
   out_4923233643560399897[287] = 0.0;
   out_4923233643560399897[288] = 0.0;
   out_4923233643560399897[289] = 0.0;
   out_4923233643560399897[290] = 0.0;
   out_4923233643560399897[291] = 0.0;
   out_4923233643560399897[292] = 0.0;
   out_4923233643560399897[293] = 0.0;
   out_4923233643560399897[294] = 0.0;
   out_4923233643560399897[295] = 0.0;
   out_4923233643560399897[296] = 0.0;
   out_4923233643560399897[297] = 0.0;
   out_4923233643560399897[298] = 0.0;
   out_4923233643560399897[299] = 0.0;
   out_4923233643560399897[300] = 0.0;
   out_4923233643560399897[301] = 0.0;
   out_4923233643560399897[302] = 0.0;
   out_4923233643560399897[303] = 0.0;
   out_4923233643560399897[304] = 1.0;
   out_4923233643560399897[305] = 0.0;
   out_4923233643560399897[306] = 0.0;
   out_4923233643560399897[307] = 0.0;
   out_4923233643560399897[308] = 0.0;
   out_4923233643560399897[309] = 0.0;
   out_4923233643560399897[310] = 0.0;
   out_4923233643560399897[311] = 0.0;
   out_4923233643560399897[312] = 0.0;
   out_4923233643560399897[313] = 0.0;
   out_4923233643560399897[314] = 0.0;
   out_4923233643560399897[315] = 0.0;
   out_4923233643560399897[316] = 0.0;
   out_4923233643560399897[317] = 0.0;
   out_4923233643560399897[318] = 0.0;
   out_4923233643560399897[319] = 0.0;
   out_4923233643560399897[320] = 0.0;
   out_4923233643560399897[321] = 0.0;
   out_4923233643560399897[322] = 0.0;
   out_4923233643560399897[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3588493089974500185) {
   out_3588493089974500185[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3588493089974500185[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3588493089974500185[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3588493089974500185[3] = dt*state[12] + state[3];
   out_3588493089974500185[4] = dt*state[13] + state[4];
   out_3588493089974500185[5] = dt*state[14] + state[5];
   out_3588493089974500185[6] = state[6];
   out_3588493089974500185[7] = state[7];
   out_3588493089974500185[8] = state[8];
   out_3588493089974500185[9] = state[9];
   out_3588493089974500185[10] = state[10];
   out_3588493089974500185[11] = state[11];
   out_3588493089974500185[12] = state[12];
   out_3588493089974500185[13] = state[13];
   out_3588493089974500185[14] = state[14];
   out_3588493089974500185[15] = state[15];
   out_3588493089974500185[16] = state[16];
   out_3588493089974500185[17] = state[17];
}
void F_fun(double *state, double dt, double *out_677208966931675913) {
   out_677208966931675913[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_677208966931675913[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_677208966931675913[2] = 0;
   out_677208966931675913[3] = 0;
   out_677208966931675913[4] = 0;
   out_677208966931675913[5] = 0;
   out_677208966931675913[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_677208966931675913[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_677208966931675913[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_677208966931675913[9] = 0;
   out_677208966931675913[10] = 0;
   out_677208966931675913[11] = 0;
   out_677208966931675913[12] = 0;
   out_677208966931675913[13] = 0;
   out_677208966931675913[14] = 0;
   out_677208966931675913[15] = 0;
   out_677208966931675913[16] = 0;
   out_677208966931675913[17] = 0;
   out_677208966931675913[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_677208966931675913[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_677208966931675913[20] = 0;
   out_677208966931675913[21] = 0;
   out_677208966931675913[22] = 0;
   out_677208966931675913[23] = 0;
   out_677208966931675913[24] = 0;
   out_677208966931675913[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_677208966931675913[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_677208966931675913[27] = 0;
   out_677208966931675913[28] = 0;
   out_677208966931675913[29] = 0;
   out_677208966931675913[30] = 0;
   out_677208966931675913[31] = 0;
   out_677208966931675913[32] = 0;
   out_677208966931675913[33] = 0;
   out_677208966931675913[34] = 0;
   out_677208966931675913[35] = 0;
   out_677208966931675913[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_677208966931675913[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_677208966931675913[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_677208966931675913[39] = 0;
   out_677208966931675913[40] = 0;
   out_677208966931675913[41] = 0;
   out_677208966931675913[42] = 0;
   out_677208966931675913[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_677208966931675913[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_677208966931675913[45] = 0;
   out_677208966931675913[46] = 0;
   out_677208966931675913[47] = 0;
   out_677208966931675913[48] = 0;
   out_677208966931675913[49] = 0;
   out_677208966931675913[50] = 0;
   out_677208966931675913[51] = 0;
   out_677208966931675913[52] = 0;
   out_677208966931675913[53] = 0;
   out_677208966931675913[54] = 0;
   out_677208966931675913[55] = 0;
   out_677208966931675913[56] = 0;
   out_677208966931675913[57] = 1;
   out_677208966931675913[58] = 0;
   out_677208966931675913[59] = 0;
   out_677208966931675913[60] = 0;
   out_677208966931675913[61] = 0;
   out_677208966931675913[62] = 0;
   out_677208966931675913[63] = 0;
   out_677208966931675913[64] = 0;
   out_677208966931675913[65] = 0;
   out_677208966931675913[66] = dt;
   out_677208966931675913[67] = 0;
   out_677208966931675913[68] = 0;
   out_677208966931675913[69] = 0;
   out_677208966931675913[70] = 0;
   out_677208966931675913[71] = 0;
   out_677208966931675913[72] = 0;
   out_677208966931675913[73] = 0;
   out_677208966931675913[74] = 0;
   out_677208966931675913[75] = 0;
   out_677208966931675913[76] = 1;
   out_677208966931675913[77] = 0;
   out_677208966931675913[78] = 0;
   out_677208966931675913[79] = 0;
   out_677208966931675913[80] = 0;
   out_677208966931675913[81] = 0;
   out_677208966931675913[82] = 0;
   out_677208966931675913[83] = 0;
   out_677208966931675913[84] = 0;
   out_677208966931675913[85] = dt;
   out_677208966931675913[86] = 0;
   out_677208966931675913[87] = 0;
   out_677208966931675913[88] = 0;
   out_677208966931675913[89] = 0;
   out_677208966931675913[90] = 0;
   out_677208966931675913[91] = 0;
   out_677208966931675913[92] = 0;
   out_677208966931675913[93] = 0;
   out_677208966931675913[94] = 0;
   out_677208966931675913[95] = 1;
   out_677208966931675913[96] = 0;
   out_677208966931675913[97] = 0;
   out_677208966931675913[98] = 0;
   out_677208966931675913[99] = 0;
   out_677208966931675913[100] = 0;
   out_677208966931675913[101] = 0;
   out_677208966931675913[102] = 0;
   out_677208966931675913[103] = 0;
   out_677208966931675913[104] = dt;
   out_677208966931675913[105] = 0;
   out_677208966931675913[106] = 0;
   out_677208966931675913[107] = 0;
   out_677208966931675913[108] = 0;
   out_677208966931675913[109] = 0;
   out_677208966931675913[110] = 0;
   out_677208966931675913[111] = 0;
   out_677208966931675913[112] = 0;
   out_677208966931675913[113] = 0;
   out_677208966931675913[114] = 1;
   out_677208966931675913[115] = 0;
   out_677208966931675913[116] = 0;
   out_677208966931675913[117] = 0;
   out_677208966931675913[118] = 0;
   out_677208966931675913[119] = 0;
   out_677208966931675913[120] = 0;
   out_677208966931675913[121] = 0;
   out_677208966931675913[122] = 0;
   out_677208966931675913[123] = 0;
   out_677208966931675913[124] = 0;
   out_677208966931675913[125] = 0;
   out_677208966931675913[126] = 0;
   out_677208966931675913[127] = 0;
   out_677208966931675913[128] = 0;
   out_677208966931675913[129] = 0;
   out_677208966931675913[130] = 0;
   out_677208966931675913[131] = 0;
   out_677208966931675913[132] = 0;
   out_677208966931675913[133] = 1;
   out_677208966931675913[134] = 0;
   out_677208966931675913[135] = 0;
   out_677208966931675913[136] = 0;
   out_677208966931675913[137] = 0;
   out_677208966931675913[138] = 0;
   out_677208966931675913[139] = 0;
   out_677208966931675913[140] = 0;
   out_677208966931675913[141] = 0;
   out_677208966931675913[142] = 0;
   out_677208966931675913[143] = 0;
   out_677208966931675913[144] = 0;
   out_677208966931675913[145] = 0;
   out_677208966931675913[146] = 0;
   out_677208966931675913[147] = 0;
   out_677208966931675913[148] = 0;
   out_677208966931675913[149] = 0;
   out_677208966931675913[150] = 0;
   out_677208966931675913[151] = 0;
   out_677208966931675913[152] = 1;
   out_677208966931675913[153] = 0;
   out_677208966931675913[154] = 0;
   out_677208966931675913[155] = 0;
   out_677208966931675913[156] = 0;
   out_677208966931675913[157] = 0;
   out_677208966931675913[158] = 0;
   out_677208966931675913[159] = 0;
   out_677208966931675913[160] = 0;
   out_677208966931675913[161] = 0;
   out_677208966931675913[162] = 0;
   out_677208966931675913[163] = 0;
   out_677208966931675913[164] = 0;
   out_677208966931675913[165] = 0;
   out_677208966931675913[166] = 0;
   out_677208966931675913[167] = 0;
   out_677208966931675913[168] = 0;
   out_677208966931675913[169] = 0;
   out_677208966931675913[170] = 0;
   out_677208966931675913[171] = 1;
   out_677208966931675913[172] = 0;
   out_677208966931675913[173] = 0;
   out_677208966931675913[174] = 0;
   out_677208966931675913[175] = 0;
   out_677208966931675913[176] = 0;
   out_677208966931675913[177] = 0;
   out_677208966931675913[178] = 0;
   out_677208966931675913[179] = 0;
   out_677208966931675913[180] = 0;
   out_677208966931675913[181] = 0;
   out_677208966931675913[182] = 0;
   out_677208966931675913[183] = 0;
   out_677208966931675913[184] = 0;
   out_677208966931675913[185] = 0;
   out_677208966931675913[186] = 0;
   out_677208966931675913[187] = 0;
   out_677208966931675913[188] = 0;
   out_677208966931675913[189] = 0;
   out_677208966931675913[190] = 1;
   out_677208966931675913[191] = 0;
   out_677208966931675913[192] = 0;
   out_677208966931675913[193] = 0;
   out_677208966931675913[194] = 0;
   out_677208966931675913[195] = 0;
   out_677208966931675913[196] = 0;
   out_677208966931675913[197] = 0;
   out_677208966931675913[198] = 0;
   out_677208966931675913[199] = 0;
   out_677208966931675913[200] = 0;
   out_677208966931675913[201] = 0;
   out_677208966931675913[202] = 0;
   out_677208966931675913[203] = 0;
   out_677208966931675913[204] = 0;
   out_677208966931675913[205] = 0;
   out_677208966931675913[206] = 0;
   out_677208966931675913[207] = 0;
   out_677208966931675913[208] = 0;
   out_677208966931675913[209] = 1;
   out_677208966931675913[210] = 0;
   out_677208966931675913[211] = 0;
   out_677208966931675913[212] = 0;
   out_677208966931675913[213] = 0;
   out_677208966931675913[214] = 0;
   out_677208966931675913[215] = 0;
   out_677208966931675913[216] = 0;
   out_677208966931675913[217] = 0;
   out_677208966931675913[218] = 0;
   out_677208966931675913[219] = 0;
   out_677208966931675913[220] = 0;
   out_677208966931675913[221] = 0;
   out_677208966931675913[222] = 0;
   out_677208966931675913[223] = 0;
   out_677208966931675913[224] = 0;
   out_677208966931675913[225] = 0;
   out_677208966931675913[226] = 0;
   out_677208966931675913[227] = 0;
   out_677208966931675913[228] = 1;
   out_677208966931675913[229] = 0;
   out_677208966931675913[230] = 0;
   out_677208966931675913[231] = 0;
   out_677208966931675913[232] = 0;
   out_677208966931675913[233] = 0;
   out_677208966931675913[234] = 0;
   out_677208966931675913[235] = 0;
   out_677208966931675913[236] = 0;
   out_677208966931675913[237] = 0;
   out_677208966931675913[238] = 0;
   out_677208966931675913[239] = 0;
   out_677208966931675913[240] = 0;
   out_677208966931675913[241] = 0;
   out_677208966931675913[242] = 0;
   out_677208966931675913[243] = 0;
   out_677208966931675913[244] = 0;
   out_677208966931675913[245] = 0;
   out_677208966931675913[246] = 0;
   out_677208966931675913[247] = 1;
   out_677208966931675913[248] = 0;
   out_677208966931675913[249] = 0;
   out_677208966931675913[250] = 0;
   out_677208966931675913[251] = 0;
   out_677208966931675913[252] = 0;
   out_677208966931675913[253] = 0;
   out_677208966931675913[254] = 0;
   out_677208966931675913[255] = 0;
   out_677208966931675913[256] = 0;
   out_677208966931675913[257] = 0;
   out_677208966931675913[258] = 0;
   out_677208966931675913[259] = 0;
   out_677208966931675913[260] = 0;
   out_677208966931675913[261] = 0;
   out_677208966931675913[262] = 0;
   out_677208966931675913[263] = 0;
   out_677208966931675913[264] = 0;
   out_677208966931675913[265] = 0;
   out_677208966931675913[266] = 1;
   out_677208966931675913[267] = 0;
   out_677208966931675913[268] = 0;
   out_677208966931675913[269] = 0;
   out_677208966931675913[270] = 0;
   out_677208966931675913[271] = 0;
   out_677208966931675913[272] = 0;
   out_677208966931675913[273] = 0;
   out_677208966931675913[274] = 0;
   out_677208966931675913[275] = 0;
   out_677208966931675913[276] = 0;
   out_677208966931675913[277] = 0;
   out_677208966931675913[278] = 0;
   out_677208966931675913[279] = 0;
   out_677208966931675913[280] = 0;
   out_677208966931675913[281] = 0;
   out_677208966931675913[282] = 0;
   out_677208966931675913[283] = 0;
   out_677208966931675913[284] = 0;
   out_677208966931675913[285] = 1;
   out_677208966931675913[286] = 0;
   out_677208966931675913[287] = 0;
   out_677208966931675913[288] = 0;
   out_677208966931675913[289] = 0;
   out_677208966931675913[290] = 0;
   out_677208966931675913[291] = 0;
   out_677208966931675913[292] = 0;
   out_677208966931675913[293] = 0;
   out_677208966931675913[294] = 0;
   out_677208966931675913[295] = 0;
   out_677208966931675913[296] = 0;
   out_677208966931675913[297] = 0;
   out_677208966931675913[298] = 0;
   out_677208966931675913[299] = 0;
   out_677208966931675913[300] = 0;
   out_677208966931675913[301] = 0;
   out_677208966931675913[302] = 0;
   out_677208966931675913[303] = 0;
   out_677208966931675913[304] = 1;
   out_677208966931675913[305] = 0;
   out_677208966931675913[306] = 0;
   out_677208966931675913[307] = 0;
   out_677208966931675913[308] = 0;
   out_677208966931675913[309] = 0;
   out_677208966931675913[310] = 0;
   out_677208966931675913[311] = 0;
   out_677208966931675913[312] = 0;
   out_677208966931675913[313] = 0;
   out_677208966931675913[314] = 0;
   out_677208966931675913[315] = 0;
   out_677208966931675913[316] = 0;
   out_677208966931675913[317] = 0;
   out_677208966931675913[318] = 0;
   out_677208966931675913[319] = 0;
   out_677208966931675913[320] = 0;
   out_677208966931675913[321] = 0;
   out_677208966931675913[322] = 0;
   out_677208966931675913[323] = 1;
}
void h_4(double *state, double *unused, double *out_1246041245108343566) {
   out_1246041245108343566[0] = state[6] + state[9];
   out_1246041245108343566[1] = state[7] + state[10];
   out_1246041245108343566[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3325564600784543459) {
   out_3325564600784543459[0] = 0;
   out_3325564600784543459[1] = 0;
   out_3325564600784543459[2] = 0;
   out_3325564600784543459[3] = 0;
   out_3325564600784543459[4] = 0;
   out_3325564600784543459[5] = 0;
   out_3325564600784543459[6] = 1;
   out_3325564600784543459[7] = 0;
   out_3325564600784543459[8] = 0;
   out_3325564600784543459[9] = 1;
   out_3325564600784543459[10] = 0;
   out_3325564600784543459[11] = 0;
   out_3325564600784543459[12] = 0;
   out_3325564600784543459[13] = 0;
   out_3325564600784543459[14] = 0;
   out_3325564600784543459[15] = 0;
   out_3325564600784543459[16] = 0;
   out_3325564600784543459[17] = 0;
   out_3325564600784543459[18] = 0;
   out_3325564600784543459[19] = 0;
   out_3325564600784543459[20] = 0;
   out_3325564600784543459[21] = 0;
   out_3325564600784543459[22] = 0;
   out_3325564600784543459[23] = 0;
   out_3325564600784543459[24] = 0;
   out_3325564600784543459[25] = 1;
   out_3325564600784543459[26] = 0;
   out_3325564600784543459[27] = 0;
   out_3325564600784543459[28] = 1;
   out_3325564600784543459[29] = 0;
   out_3325564600784543459[30] = 0;
   out_3325564600784543459[31] = 0;
   out_3325564600784543459[32] = 0;
   out_3325564600784543459[33] = 0;
   out_3325564600784543459[34] = 0;
   out_3325564600784543459[35] = 0;
   out_3325564600784543459[36] = 0;
   out_3325564600784543459[37] = 0;
   out_3325564600784543459[38] = 0;
   out_3325564600784543459[39] = 0;
   out_3325564600784543459[40] = 0;
   out_3325564600784543459[41] = 0;
   out_3325564600784543459[42] = 0;
   out_3325564600784543459[43] = 0;
   out_3325564600784543459[44] = 1;
   out_3325564600784543459[45] = 0;
   out_3325564600784543459[46] = 0;
   out_3325564600784543459[47] = 1;
   out_3325564600784543459[48] = 0;
   out_3325564600784543459[49] = 0;
   out_3325564600784543459[50] = 0;
   out_3325564600784543459[51] = 0;
   out_3325564600784543459[52] = 0;
   out_3325564600784543459[53] = 0;
}
void h_10(double *state, double *unused, double *out_4731754967662417907) {
   out_4731754967662417907[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4731754967662417907[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4731754967662417907[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8368964190364220638) {
   out_8368964190364220638[0] = 0;
   out_8368964190364220638[1] = 9.8100000000000005*cos(state[1]);
   out_8368964190364220638[2] = 0;
   out_8368964190364220638[3] = 0;
   out_8368964190364220638[4] = -state[8];
   out_8368964190364220638[5] = state[7];
   out_8368964190364220638[6] = 0;
   out_8368964190364220638[7] = state[5];
   out_8368964190364220638[8] = -state[4];
   out_8368964190364220638[9] = 0;
   out_8368964190364220638[10] = 0;
   out_8368964190364220638[11] = 0;
   out_8368964190364220638[12] = 1;
   out_8368964190364220638[13] = 0;
   out_8368964190364220638[14] = 0;
   out_8368964190364220638[15] = 1;
   out_8368964190364220638[16] = 0;
   out_8368964190364220638[17] = 0;
   out_8368964190364220638[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8368964190364220638[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8368964190364220638[20] = 0;
   out_8368964190364220638[21] = state[8];
   out_8368964190364220638[22] = 0;
   out_8368964190364220638[23] = -state[6];
   out_8368964190364220638[24] = -state[5];
   out_8368964190364220638[25] = 0;
   out_8368964190364220638[26] = state[3];
   out_8368964190364220638[27] = 0;
   out_8368964190364220638[28] = 0;
   out_8368964190364220638[29] = 0;
   out_8368964190364220638[30] = 0;
   out_8368964190364220638[31] = 1;
   out_8368964190364220638[32] = 0;
   out_8368964190364220638[33] = 0;
   out_8368964190364220638[34] = 1;
   out_8368964190364220638[35] = 0;
   out_8368964190364220638[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8368964190364220638[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8368964190364220638[38] = 0;
   out_8368964190364220638[39] = -state[7];
   out_8368964190364220638[40] = state[6];
   out_8368964190364220638[41] = 0;
   out_8368964190364220638[42] = state[4];
   out_8368964190364220638[43] = -state[3];
   out_8368964190364220638[44] = 0;
   out_8368964190364220638[45] = 0;
   out_8368964190364220638[46] = 0;
   out_8368964190364220638[47] = 0;
   out_8368964190364220638[48] = 0;
   out_8368964190364220638[49] = 0;
   out_8368964190364220638[50] = 1;
   out_8368964190364220638[51] = 0;
   out_8368964190364220638[52] = 0;
   out_8368964190364220638[53] = 1;
}
void h_13(double *state, double *unused, double *out_2287400446978281320) {
   out_2287400446978281320[0] = state[3];
   out_2287400446978281320[1] = state[4];
   out_2287400446978281320[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6537838426116876260) {
   out_6537838426116876260[0] = 0;
   out_6537838426116876260[1] = 0;
   out_6537838426116876260[2] = 0;
   out_6537838426116876260[3] = 1;
   out_6537838426116876260[4] = 0;
   out_6537838426116876260[5] = 0;
   out_6537838426116876260[6] = 0;
   out_6537838426116876260[7] = 0;
   out_6537838426116876260[8] = 0;
   out_6537838426116876260[9] = 0;
   out_6537838426116876260[10] = 0;
   out_6537838426116876260[11] = 0;
   out_6537838426116876260[12] = 0;
   out_6537838426116876260[13] = 0;
   out_6537838426116876260[14] = 0;
   out_6537838426116876260[15] = 0;
   out_6537838426116876260[16] = 0;
   out_6537838426116876260[17] = 0;
   out_6537838426116876260[18] = 0;
   out_6537838426116876260[19] = 0;
   out_6537838426116876260[20] = 0;
   out_6537838426116876260[21] = 0;
   out_6537838426116876260[22] = 1;
   out_6537838426116876260[23] = 0;
   out_6537838426116876260[24] = 0;
   out_6537838426116876260[25] = 0;
   out_6537838426116876260[26] = 0;
   out_6537838426116876260[27] = 0;
   out_6537838426116876260[28] = 0;
   out_6537838426116876260[29] = 0;
   out_6537838426116876260[30] = 0;
   out_6537838426116876260[31] = 0;
   out_6537838426116876260[32] = 0;
   out_6537838426116876260[33] = 0;
   out_6537838426116876260[34] = 0;
   out_6537838426116876260[35] = 0;
   out_6537838426116876260[36] = 0;
   out_6537838426116876260[37] = 0;
   out_6537838426116876260[38] = 0;
   out_6537838426116876260[39] = 0;
   out_6537838426116876260[40] = 0;
   out_6537838426116876260[41] = 1;
   out_6537838426116876260[42] = 0;
   out_6537838426116876260[43] = 0;
   out_6537838426116876260[44] = 0;
   out_6537838426116876260[45] = 0;
   out_6537838426116876260[46] = 0;
   out_6537838426116876260[47] = 0;
   out_6537838426116876260[48] = 0;
   out_6537838426116876260[49] = 0;
   out_6537838426116876260[50] = 0;
   out_6537838426116876260[51] = 0;
   out_6537838426116876260[52] = 0;
   out_6537838426116876260[53] = 0;
}
void h_14(double *state, double *unused, double *out_1609613484464194540) {
   out_1609613484464194540[0] = state[6];
   out_1609613484464194540[1] = state[7];
   out_1609613484464194540[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7288805457124027988) {
   out_7288805457124027988[0] = 0;
   out_7288805457124027988[1] = 0;
   out_7288805457124027988[2] = 0;
   out_7288805457124027988[3] = 0;
   out_7288805457124027988[4] = 0;
   out_7288805457124027988[5] = 0;
   out_7288805457124027988[6] = 1;
   out_7288805457124027988[7] = 0;
   out_7288805457124027988[8] = 0;
   out_7288805457124027988[9] = 0;
   out_7288805457124027988[10] = 0;
   out_7288805457124027988[11] = 0;
   out_7288805457124027988[12] = 0;
   out_7288805457124027988[13] = 0;
   out_7288805457124027988[14] = 0;
   out_7288805457124027988[15] = 0;
   out_7288805457124027988[16] = 0;
   out_7288805457124027988[17] = 0;
   out_7288805457124027988[18] = 0;
   out_7288805457124027988[19] = 0;
   out_7288805457124027988[20] = 0;
   out_7288805457124027988[21] = 0;
   out_7288805457124027988[22] = 0;
   out_7288805457124027988[23] = 0;
   out_7288805457124027988[24] = 0;
   out_7288805457124027988[25] = 1;
   out_7288805457124027988[26] = 0;
   out_7288805457124027988[27] = 0;
   out_7288805457124027988[28] = 0;
   out_7288805457124027988[29] = 0;
   out_7288805457124027988[30] = 0;
   out_7288805457124027988[31] = 0;
   out_7288805457124027988[32] = 0;
   out_7288805457124027988[33] = 0;
   out_7288805457124027988[34] = 0;
   out_7288805457124027988[35] = 0;
   out_7288805457124027988[36] = 0;
   out_7288805457124027988[37] = 0;
   out_7288805457124027988[38] = 0;
   out_7288805457124027988[39] = 0;
   out_7288805457124027988[40] = 0;
   out_7288805457124027988[41] = 0;
   out_7288805457124027988[42] = 0;
   out_7288805457124027988[43] = 0;
   out_7288805457124027988[44] = 1;
   out_7288805457124027988[45] = 0;
   out_7288805457124027988[46] = 0;
   out_7288805457124027988[47] = 0;
   out_7288805457124027988[48] = 0;
   out_7288805457124027988[49] = 0;
   out_7288805457124027988[50] = 0;
   out_7288805457124027988[51] = 0;
   out_7288805457124027988[52] = 0;
   out_7288805457124027988[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3294933529312026479) {
  err_fun(nom_x, delta_x, out_3294933529312026479);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3531720301186452409) {
  inv_err_fun(nom_x, true_x, out_3531720301186452409);
}
void pose_H_mod_fun(double *state, double *out_4923233643560399897) {
  H_mod_fun(state, out_4923233643560399897);
}
void pose_f_fun(double *state, double dt, double *out_3588493089974500185) {
  f_fun(state,  dt, out_3588493089974500185);
}
void pose_F_fun(double *state, double dt, double *out_677208966931675913) {
  F_fun(state,  dt, out_677208966931675913);
}
void pose_h_4(double *state, double *unused, double *out_1246041245108343566) {
  h_4(state, unused, out_1246041245108343566);
}
void pose_H_4(double *state, double *unused, double *out_3325564600784543459) {
  H_4(state, unused, out_3325564600784543459);
}
void pose_h_10(double *state, double *unused, double *out_4731754967662417907) {
  h_10(state, unused, out_4731754967662417907);
}
void pose_H_10(double *state, double *unused, double *out_8368964190364220638) {
  H_10(state, unused, out_8368964190364220638);
}
void pose_h_13(double *state, double *unused, double *out_2287400446978281320) {
  h_13(state, unused, out_2287400446978281320);
}
void pose_H_13(double *state, double *unused, double *out_6537838426116876260) {
  H_13(state, unused, out_6537838426116876260);
}
void pose_h_14(double *state, double *unused, double *out_1609613484464194540) {
  h_14(state, unused, out_1609613484464194540);
}
void pose_H_14(double *state, double *unused, double *out_7288805457124027988) {
  H_14(state, unused, out_7288805457124027988);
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
