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
void err_fun(double *nom_x, double *delta_x, double *out_7592824953809777490) {
   out_7592824953809777490[0] = delta_x[0] + nom_x[0];
   out_7592824953809777490[1] = delta_x[1] + nom_x[1];
   out_7592824953809777490[2] = delta_x[2] + nom_x[2];
   out_7592824953809777490[3] = delta_x[3] + nom_x[3];
   out_7592824953809777490[4] = delta_x[4] + nom_x[4];
   out_7592824953809777490[5] = delta_x[5] + nom_x[5];
   out_7592824953809777490[6] = delta_x[6] + nom_x[6];
   out_7592824953809777490[7] = delta_x[7] + nom_x[7];
   out_7592824953809777490[8] = delta_x[8] + nom_x[8];
   out_7592824953809777490[9] = delta_x[9] + nom_x[9];
   out_7592824953809777490[10] = delta_x[10] + nom_x[10];
   out_7592824953809777490[11] = delta_x[11] + nom_x[11];
   out_7592824953809777490[12] = delta_x[12] + nom_x[12];
   out_7592824953809777490[13] = delta_x[13] + nom_x[13];
   out_7592824953809777490[14] = delta_x[14] + nom_x[14];
   out_7592824953809777490[15] = delta_x[15] + nom_x[15];
   out_7592824953809777490[16] = delta_x[16] + nom_x[16];
   out_7592824953809777490[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_456517535878658965) {
   out_456517535878658965[0] = -nom_x[0] + true_x[0];
   out_456517535878658965[1] = -nom_x[1] + true_x[1];
   out_456517535878658965[2] = -nom_x[2] + true_x[2];
   out_456517535878658965[3] = -nom_x[3] + true_x[3];
   out_456517535878658965[4] = -nom_x[4] + true_x[4];
   out_456517535878658965[5] = -nom_x[5] + true_x[5];
   out_456517535878658965[6] = -nom_x[6] + true_x[6];
   out_456517535878658965[7] = -nom_x[7] + true_x[7];
   out_456517535878658965[8] = -nom_x[8] + true_x[8];
   out_456517535878658965[9] = -nom_x[9] + true_x[9];
   out_456517535878658965[10] = -nom_x[10] + true_x[10];
   out_456517535878658965[11] = -nom_x[11] + true_x[11];
   out_456517535878658965[12] = -nom_x[12] + true_x[12];
   out_456517535878658965[13] = -nom_x[13] + true_x[13];
   out_456517535878658965[14] = -nom_x[14] + true_x[14];
   out_456517535878658965[15] = -nom_x[15] + true_x[15];
   out_456517535878658965[16] = -nom_x[16] + true_x[16];
   out_456517535878658965[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2068862402385641051) {
   out_2068862402385641051[0] = 1.0;
   out_2068862402385641051[1] = 0.0;
   out_2068862402385641051[2] = 0.0;
   out_2068862402385641051[3] = 0.0;
   out_2068862402385641051[4] = 0.0;
   out_2068862402385641051[5] = 0.0;
   out_2068862402385641051[6] = 0.0;
   out_2068862402385641051[7] = 0.0;
   out_2068862402385641051[8] = 0.0;
   out_2068862402385641051[9] = 0.0;
   out_2068862402385641051[10] = 0.0;
   out_2068862402385641051[11] = 0.0;
   out_2068862402385641051[12] = 0.0;
   out_2068862402385641051[13] = 0.0;
   out_2068862402385641051[14] = 0.0;
   out_2068862402385641051[15] = 0.0;
   out_2068862402385641051[16] = 0.0;
   out_2068862402385641051[17] = 0.0;
   out_2068862402385641051[18] = 0.0;
   out_2068862402385641051[19] = 1.0;
   out_2068862402385641051[20] = 0.0;
   out_2068862402385641051[21] = 0.0;
   out_2068862402385641051[22] = 0.0;
   out_2068862402385641051[23] = 0.0;
   out_2068862402385641051[24] = 0.0;
   out_2068862402385641051[25] = 0.0;
   out_2068862402385641051[26] = 0.0;
   out_2068862402385641051[27] = 0.0;
   out_2068862402385641051[28] = 0.0;
   out_2068862402385641051[29] = 0.0;
   out_2068862402385641051[30] = 0.0;
   out_2068862402385641051[31] = 0.0;
   out_2068862402385641051[32] = 0.0;
   out_2068862402385641051[33] = 0.0;
   out_2068862402385641051[34] = 0.0;
   out_2068862402385641051[35] = 0.0;
   out_2068862402385641051[36] = 0.0;
   out_2068862402385641051[37] = 0.0;
   out_2068862402385641051[38] = 1.0;
   out_2068862402385641051[39] = 0.0;
   out_2068862402385641051[40] = 0.0;
   out_2068862402385641051[41] = 0.0;
   out_2068862402385641051[42] = 0.0;
   out_2068862402385641051[43] = 0.0;
   out_2068862402385641051[44] = 0.0;
   out_2068862402385641051[45] = 0.0;
   out_2068862402385641051[46] = 0.0;
   out_2068862402385641051[47] = 0.0;
   out_2068862402385641051[48] = 0.0;
   out_2068862402385641051[49] = 0.0;
   out_2068862402385641051[50] = 0.0;
   out_2068862402385641051[51] = 0.0;
   out_2068862402385641051[52] = 0.0;
   out_2068862402385641051[53] = 0.0;
   out_2068862402385641051[54] = 0.0;
   out_2068862402385641051[55] = 0.0;
   out_2068862402385641051[56] = 0.0;
   out_2068862402385641051[57] = 1.0;
   out_2068862402385641051[58] = 0.0;
   out_2068862402385641051[59] = 0.0;
   out_2068862402385641051[60] = 0.0;
   out_2068862402385641051[61] = 0.0;
   out_2068862402385641051[62] = 0.0;
   out_2068862402385641051[63] = 0.0;
   out_2068862402385641051[64] = 0.0;
   out_2068862402385641051[65] = 0.0;
   out_2068862402385641051[66] = 0.0;
   out_2068862402385641051[67] = 0.0;
   out_2068862402385641051[68] = 0.0;
   out_2068862402385641051[69] = 0.0;
   out_2068862402385641051[70] = 0.0;
   out_2068862402385641051[71] = 0.0;
   out_2068862402385641051[72] = 0.0;
   out_2068862402385641051[73] = 0.0;
   out_2068862402385641051[74] = 0.0;
   out_2068862402385641051[75] = 0.0;
   out_2068862402385641051[76] = 1.0;
   out_2068862402385641051[77] = 0.0;
   out_2068862402385641051[78] = 0.0;
   out_2068862402385641051[79] = 0.0;
   out_2068862402385641051[80] = 0.0;
   out_2068862402385641051[81] = 0.0;
   out_2068862402385641051[82] = 0.0;
   out_2068862402385641051[83] = 0.0;
   out_2068862402385641051[84] = 0.0;
   out_2068862402385641051[85] = 0.0;
   out_2068862402385641051[86] = 0.0;
   out_2068862402385641051[87] = 0.0;
   out_2068862402385641051[88] = 0.0;
   out_2068862402385641051[89] = 0.0;
   out_2068862402385641051[90] = 0.0;
   out_2068862402385641051[91] = 0.0;
   out_2068862402385641051[92] = 0.0;
   out_2068862402385641051[93] = 0.0;
   out_2068862402385641051[94] = 0.0;
   out_2068862402385641051[95] = 1.0;
   out_2068862402385641051[96] = 0.0;
   out_2068862402385641051[97] = 0.0;
   out_2068862402385641051[98] = 0.0;
   out_2068862402385641051[99] = 0.0;
   out_2068862402385641051[100] = 0.0;
   out_2068862402385641051[101] = 0.0;
   out_2068862402385641051[102] = 0.0;
   out_2068862402385641051[103] = 0.0;
   out_2068862402385641051[104] = 0.0;
   out_2068862402385641051[105] = 0.0;
   out_2068862402385641051[106] = 0.0;
   out_2068862402385641051[107] = 0.0;
   out_2068862402385641051[108] = 0.0;
   out_2068862402385641051[109] = 0.0;
   out_2068862402385641051[110] = 0.0;
   out_2068862402385641051[111] = 0.0;
   out_2068862402385641051[112] = 0.0;
   out_2068862402385641051[113] = 0.0;
   out_2068862402385641051[114] = 1.0;
   out_2068862402385641051[115] = 0.0;
   out_2068862402385641051[116] = 0.0;
   out_2068862402385641051[117] = 0.0;
   out_2068862402385641051[118] = 0.0;
   out_2068862402385641051[119] = 0.0;
   out_2068862402385641051[120] = 0.0;
   out_2068862402385641051[121] = 0.0;
   out_2068862402385641051[122] = 0.0;
   out_2068862402385641051[123] = 0.0;
   out_2068862402385641051[124] = 0.0;
   out_2068862402385641051[125] = 0.0;
   out_2068862402385641051[126] = 0.0;
   out_2068862402385641051[127] = 0.0;
   out_2068862402385641051[128] = 0.0;
   out_2068862402385641051[129] = 0.0;
   out_2068862402385641051[130] = 0.0;
   out_2068862402385641051[131] = 0.0;
   out_2068862402385641051[132] = 0.0;
   out_2068862402385641051[133] = 1.0;
   out_2068862402385641051[134] = 0.0;
   out_2068862402385641051[135] = 0.0;
   out_2068862402385641051[136] = 0.0;
   out_2068862402385641051[137] = 0.0;
   out_2068862402385641051[138] = 0.0;
   out_2068862402385641051[139] = 0.0;
   out_2068862402385641051[140] = 0.0;
   out_2068862402385641051[141] = 0.0;
   out_2068862402385641051[142] = 0.0;
   out_2068862402385641051[143] = 0.0;
   out_2068862402385641051[144] = 0.0;
   out_2068862402385641051[145] = 0.0;
   out_2068862402385641051[146] = 0.0;
   out_2068862402385641051[147] = 0.0;
   out_2068862402385641051[148] = 0.0;
   out_2068862402385641051[149] = 0.0;
   out_2068862402385641051[150] = 0.0;
   out_2068862402385641051[151] = 0.0;
   out_2068862402385641051[152] = 1.0;
   out_2068862402385641051[153] = 0.0;
   out_2068862402385641051[154] = 0.0;
   out_2068862402385641051[155] = 0.0;
   out_2068862402385641051[156] = 0.0;
   out_2068862402385641051[157] = 0.0;
   out_2068862402385641051[158] = 0.0;
   out_2068862402385641051[159] = 0.0;
   out_2068862402385641051[160] = 0.0;
   out_2068862402385641051[161] = 0.0;
   out_2068862402385641051[162] = 0.0;
   out_2068862402385641051[163] = 0.0;
   out_2068862402385641051[164] = 0.0;
   out_2068862402385641051[165] = 0.0;
   out_2068862402385641051[166] = 0.0;
   out_2068862402385641051[167] = 0.0;
   out_2068862402385641051[168] = 0.0;
   out_2068862402385641051[169] = 0.0;
   out_2068862402385641051[170] = 0.0;
   out_2068862402385641051[171] = 1.0;
   out_2068862402385641051[172] = 0.0;
   out_2068862402385641051[173] = 0.0;
   out_2068862402385641051[174] = 0.0;
   out_2068862402385641051[175] = 0.0;
   out_2068862402385641051[176] = 0.0;
   out_2068862402385641051[177] = 0.0;
   out_2068862402385641051[178] = 0.0;
   out_2068862402385641051[179] = 0.0;
   out_2068862402385641051[180] = 0.0;
   out_2068862402385641051[181] = 0.0;
   out_2068862402385641051[182] = 0.0;
   out_2068862402385641051[183] = 0.0;
   out_2068862402385641051[184] = 0.0;
   out_2068862402385641051[185] = 0.0;
   out_2068862402385641051[186] = 0.0;
   out_2068862402385641051[187] = 0.0;
   out_2068862402385641051[188] = 0.0;
   out_2068862402385641051[189] = 0.0;
   out_2068862402385641051[190] = 1.0;
   out_2068862402385641051[191] = 0.0;
   out_2068862402385641051[192] = 0.0;
   out_2068862402385641051[193] = 0.0;
   out_2068862402385641051[194] = 0.0;
   out_2068862402385641051[195] = 0.0;
   out_2068862402385641051[196] = 0.0;
   out_2068862402385641051[197] = 0.0;
   out_2068862402385641051[198] = 0.0;
   out_2068862402385641051[199] = 0.0;
   out_2068862402385641051[200] = 0.0;
   out_2068862402385641051[201] = 0.0;
   out_2068862402385641051[202] = 0.0;
   out_2068862402385641051[203] = 0.0;
   out_2068862402385641051[204] = 0.0;
   out_2068862402385641051[205] = 0.0;
   out_2068862402385641051[206] = 0.0;
   out_2068862402385641051[207] = 0.0;
   out_2068862402385641051[208] = 0.0;
   out_2068862402385641051[209] = 1.0;
   out_2068862402385641051[210] = 0.0;
   out_2068862402385641051[211] = 0.0;
   out_2068862402385641051[212] = 0.0;
   out_2068862402385641051[213] = 0.0;
   out_2068862402385641051[214] = 0.0;
   out_2068862402385641051[215] = 0.0;
   out_2068862402385641051[216] = 0.0;
   out_2068862402385641051[217] = 0.0;
   out_2068862402385641051[218] = 0.0;
   out_2068862402385641051[219] = 0.0;
   out_2068862402385641051[220] = 0.0;
   out_2068862402385641051[221] = 0.0;
   out_2068862402385641051[222] = 0.0;
   out_2068862402385641051[223] = 0.0;
   out_2068862402385641051[224] = 0.0;
   out_2068862402385641051[225] = 0.0;
   out_2068862402385641051[226] = 0.0;
   out_2068862402385641051[227] = 0.0;
   out_2068862402385641051[228] = 1.0;
   out_2068862402385641051[229] = 0.0;
   out_2068862402385641051[230] = 0.0;
   out_2068862402385641051[231] = 0.0;
   out_2068862402385641051[232] = 0.0;
   out_2068862402385641051[233] = 0.0;
   out_2068862402385641051[234] = 0.0;
   out_2068862402385641051[235] = 0.0;
   out_2068862402385641051[236] = 0.0;
   out_2068862402385641051[237] = 0.0;
   out_2068862402385641051[238] = 0.0;
   out_2068862402385641051[239] = 0.0;
   out_2068862402385641051[240] = 0.0;
   out_2068862402385641051[241] = 0.0;
   out_2068862402385641051[242] = 0.0;
   out_2068862402385641051[243] = 0.0;
   out_2068862402385641051[244] = 0.0;
   out_2068862402385641051[245] = 0.0;
   out_2068862402385641051[246] = 0.0;
   out_2068862402385641051[247] = 1.0;
   out_2068862402385641051[248] = 0.0;
   out_2068862402385641051[249] = 0.0;
   out_2068862402385641051[250] = 0.0;
   out_2068862402385641051[251] = 0.0;
   out_2068862402385641051[252] = 0.0;
   out_2068862402385641051[253] = 0.0;
   out_2068862402385641051[254] = 0.0;
   out_2068862402385641051[255] = 0.0;
   out_2068862402385641051[256] = 0.0;
   out_2068862402385641051[257] = 0.0;
   out_2068862402385641051[258] = 0.0;
   out_2068862402385641051[259] = 0.0;
   out_2068862402385641051[260] = 0.0;
   out_2068862402385641051[261] = 0.0;
   out_2068862402385641051[262] = 0.0;
   out_2068862402385641051[263] = 0.0;
   out_2068862402385641051[264] = 0.0;
   out_2068862402385641051[265] = 0.0;
   out_2068862402385641051[266] = 1.0;
   out_2068862402385641051[267] = 0.0;
   out_2068862402385641051[268] = 0.0;
   out_2068862402385641051[269] = 0.0;
   out_2068862402385641051[270] = 0.0;
   out_2068862402385641051[271] = 0.0;
   out_2068862402385641051[272] = 0.0;
   out_2068862402385641051[273] = 0.0;
   out_2068862402385641051[274] = 0.0;
   out_2068862402385641051[275] = 0.0;
   out_2068862402385641051[276] = 0.0;
   out_2068862402385641051[277] = 0.0;
   out_2068862402385641051[278] = 0.0;
   out_2068862402385641051[279] = 0.0;
   out_2068862402385641051[280] = 0.0;
   out_2068862402385641051[281] = 0.0;
   out_2068862402385641051[282] = 0.0;
   out_2068862402385641051[283] = 0.0;
   out_2068862402385641051[284] = 0.0;
   out_2068862402385641051[285] = 1.0;
   out_2068862402385641051[286] = 0.0;
   out_2068862402385641051[287] = 0.0;
   out_2068862402385641051[288] = 0.0;
   out_2068862402385641051[289] = 0.0;
   out_2068862402385641051[290] = 0.0;
   out_2068862402385641051[291] = 0.0;
   out_2068862402385641051[292] = 0.0;
   out_2068862402385641051[293] = 0.0;
   out_2068862402385641051[294] = 0.0;
   out_2068862402385641051[295] = 0.0;
   out_2068862402385641051[296] = 0.0;
   out_2068862402385641051[297] = 0.0;
   out_2068862402385641051[298] = 0.0;
   out_2068862402385641051[299] = 0.0;
   out_2068862402385641051[300] = 0.0;
   out_2068862402385641051[301] = 0.0;
   out_2068862402385641051[302] = 0.0;
   out_2068862402385641051[303] = 0.0;
   out_2068862402385641051[304] = 1.0;
   out_2068862402385641051[305] = 0.0;
   out_2068862402385641051[306] = 0.0;
   out_2068862402385641051[307] = 0.0;
   out_2068862402385641051[308] = 0.0;
   out_2068862402385641051[309] = 0.0;
   out_2068862402385641051[310] = 0.0;
   out_2068862402385641051[311] = 0.0;
   out_2068862402385641051[312] = 0.0;
   out_2068862402385641051[313] = 0.0;
   out_2068862402385641051[314] = 0.0;
   out_2068862402385641051[315] = 0.0;
   out_2068862402385641051[316] = 0.0;
   out_2068862402385641051[317] = 0.0;
   out_2068862402385641051[318] = 0.0;
   out_2068862402385641051[319] = 0.0;
   out_2068862402385641051[320] = 0.0;
   out_2068862402385641051[321] = 0.0;
   out_2068862402385641051[322] = 0.0;
   out_2068862402385641051[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1152643037574636004) {
   out_1152643037574636004[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1152643037574636004[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1152643037574636004[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1152643037574636004[3] = dt*state[12] + state[3];
   out_1152643037574636004[4] = dt*state[13] + state[4];
   out_1152643037574636004[5] = dt*state[14] + state[5];
   out_1152643037574636004[6] = state[6];
   out_1152643037574636004[7] = state[7];
   out_1152643037574636004[8] = state[8];
   out_1152643037574636004[9] = state[9];
   out_1152643037574636004[10] = state[10];
   out_1152643037574636004[11] = state[11];
   out_1152643037574636004[12] = state[12];
   out_1152643037574636004[13] = state[13];
   out_1152643037574636004[14] = state[14];
   out_1152643037574636004[15] = state[15];
   out_1152643037574636004[16] = state[16];
   out_1152643037574636004[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2871506608417981660) {
   out_2871506608417981660[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2871506608417981660[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2871506608417981660[2] = 0;
   out_2871506608417981660[3] = 0;
   out_2871506608417981660[4] = 0;
   out_2871506608417981660[5] = 0;
   out_2871506608417981660[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2871506608417981660[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2871506608417981660[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2871506608417981660[9] = 0;
   out_2871506608417981660[10] = 0;
   out_2871506608417981660[11] = 0;
   out_2871506608417981660[12] = 0;
   out_2871506608417981660[13] = 0;
   out_2871506608417981660[14] = 0;
   out_2871506608417981660[15] = 0;
   out_2871506608417981660[16] = 0;
   out_2871506608417981660[17] = 0;
   out_2871506608417981660[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2871506608417981660[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2871506608417981660[20] = 0;
   out_2871506608417981660[21] = 0;
   out_2871506608417981660[22] = 0;
   out_2871506608417981660[23] = 0;
   out_2871506608417981660[24] = 0;
   out_2871506608417981660[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2871506608417981660[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2871506608417981660[27] = 0;
   out_2871506608417981660[28] = 0;
   out_2871506608417981660[29] = 0;
   out_2871506608417981660[30] = 0;
   out_2871506608417981660[31] = 0;
   out_2871506608417981660[32] = 0;
   out_2871506608417981660[33] = 0;
   out_2871506608417981660[34] = 0;
   out_2871506608417981660[35] = 0;
   out_2871506608417981660[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2871506608417981660[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2871506608417981660[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2871506608417981660[39] = 0;
   out_2871506608417981660[40] = 0;
   out_2871506608417981660[41] = 0;
   out_2871506608417981660[42] = 0;
   out_2871506608417981660[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2871506608417981660[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2871506608417981660[45] = 0;
   out_2871506608417981660[46] = 0;
   out_2871506608417981660[47] = 0;
   out_2871506608417981660[48] = 0;
   out_2871506608417981660[49] = 0;
   out_2871506608417981660[50] = 0;
   out_2871506608417981660[51] = 0;
   out_2871506608417981660[52] = 0;
   out_2871506608417981660[53] = 0;
   out_2871506608417981660[54] = 0;
   out_2871506608417981660[55] = 0;
   out_2871506608417981660[56] = 0;
   out_2871506608417981660[57] = 1;
   out_2871506608417981660[58] = 0;
   out_2871506608417981660[59] = 0;
   out_2871506608417981660[60] = 0;
   out_2871506608417981660[61] = 0;
   out_2871506608417981660[62] = 0;
   out_2871506608417981660[63] = 0;
   out_2871506608417981660[64] = 0;
   out_2871506608417981660[65] = 0;
   out_2871506608417981660[66] = dt;
   out_2871506608417981660[67] = 0;
   out_2871506608417981660[68] = 0;
   out_2871506608417981660[69] = 0;
   out_2871506608417981660[70] = 0;
   out_2871506608417981660[71] = 0;
   out_2871506608417981660[72] = 0;
   out_2871506608417981660[73] = 0;
   out_2871506608417981660[74] = 0;
   out_2871506608417981660[75] = 0;
   out_2871506608417981660[76] = 1;
   out_2871506608417981660[77] = 0;
   out_2871506608417981660[78] = 0;
   out_2871506608417981660[79] = 0;
   out_2871506608417981660[80] = 0;
   out_2871506608417981660[81] = 0;
   out_2871506608417981660[82] = 0;
   out_2871506608417981660[83] = 0;
   out_2871506608417981660[84] = 0;
   out_2871506608417981660[85] = dt;
   out_2871506608417981660[86] = 0;
   out_2871506608417981660[87] = 0;
   out_2871506608417981660[88] = 0;
   out_2871506608417981660[89] = 0;
   out_2871506608417981660[90] = 0;
   out_2871506608417981660[91] = 0;
   out_2871506608417981660[92] = 0;
   out_2871506608417981660[93] = 0;
   out_2871506608417981660[94] = 0;
   out_2871506608417981660[95] = 1;
   out_2871506608417981660[96] = 0;
   out_2871506608417981660[97] = 0;
   out_2871506608417981660[98] = 0;
   out_2871506608417981660[99] = 0;
   out_2871506608417981660[100] = 0;
   out_2871506608417981660[101] = 0;
   out_2871506608417981660[102] = 0;
   out_2871506608417981660[103] = 0;
   out_2871506608417981660[104] = dt;
   out_2871506608417981660[105] = 0;
   out_2871506608417981660[106] = 0;
   out_2871506608417981660[107] = 0;
   out_2871506608417981660[108] = 0;
   out_2871506608417981660[109] = 0;
   out_2871506608417981660[110] = 0;
   out_2871506608417981660[111] = 0;
   out_2871506608417981660[112] = 0;
   out_2871506608417981660[113] = 0;
   out_2871506608417981660[114] = 1;
   out_2871506608417981660[115] = 0;
   out_2871506608417981660[116] = 0;
   out_2871506608417981660[117] = 0;
   out_2871506608417981660[118] = 0;
   out_2871506608417981660[119] = 0;
   out_2871506608417981660[120] = 0;
   out_2871506608417981660[121] = 0;
   out_2871506608417981660[122] = 0;
   out_2871506608417981660[123] = 0;
   out_2871506608417981660[124] = 0;
   out_2871506608417981660[125] = 0;
   out_2871506608417981660[126] = 0;
   out_2871506608417981660[127] = 0;
   out_2871506608417981660[128] = 0;
   out_2871506608417981660[129] = 0;
   out_2871506608417981660[130] = 0;
   out_2871506608417981660[131] = 0;
   out_2871506608417981660[132] = 0;
   out_2871506608417981660[133] = 1;
   out_2871506608417981660[134] = 0;
   out_2871506608417981660[135] = 0;
   out_2871506608417981660[136] = 0;
   out_2871506608417981660[137] = 0;
   out_2871506608417981660[138] = 0;
   out_2871506608417981660[139] = 0;
   out_2871506608417981660[140] = 0;
   out_2871506608417981660[141] = 0;
   out_2871506608417981660[142] = 0;
   out_2871506608417981660[143] = 0;
   out_2871506608417981660[144] = 0;
   out_2871506608417981660[145] = 0;
   out_2871506608417981660[146] = 0;
   out_2871506608417981660[147] = 0;
   out_2871506608417981660[148] = 0;
   out_2871506608417981660[149] = 0;
   out_2871506608417981660[150] = 0;
   out_2871506608417981660[151] = 0;
   out_2871506608417981660[152] = 1;
   out_2871506608417981660[153] = 0;
   out_2871506608417981660[154] = 0;
   out_2871506608417981660[155] = 0;
   out_2871506608417981660[156] = 0;
   out_2871506608417981660[157] = 0;
   out_2871506608417981660[158] = 0;
   out_2871506608417981660[159] = 0;
   out_2871506608417981660[160] = 0;
   out_2871506608417981660[161] = 0;
   out_2871506608417981660[162] = 0;
   out_2871506608417981660[163] = 0;
   out_2871506608417981660[164] = 0;
   out_2871506608417981660[165] = 0;
   out_2871506608417981660[166] = 0;
   out_2871506608417981660[167] = 0;
   out_2871506608417981660[168] = 0;
   out_2871506608417981660[169] = 0;
   out_2871506608417981660[170] = 0;
   out_2871506608417981660[171] = 1;
   out_2871506608417981660[172] = 0;
   out_2871506608417981660[173] = 0;
   out_2871506608417981660[174] = 0;
   out_2871506608417981660[175] = 0;
   out_2871506608417981660[176] = 0;
   out_2871506608417981660[177] = 0;
   out_2871506608417981660[178] = 0;
   out_2871506608417981660[179] = 0;
   out_2871506608417981660[180] = 0;
   out_2871506608417981660[181] = 0;
   out_2871506608417981660[182] = 0;
   out_2871506608417981660[183] = 0;
   out_2871506608417981660[184] = 0;
   out_2871506608417981660[185] = 0;
   out_2871506608417981660[186] = 0;
   out_2871506608417981660[187] = 0;
   out_2871506608417981660[188] = 0;
   out_2871506608417981660[189] = 0;
   out_2871506608417981660[190] = 1;
   out_2871506608417981660[191] = 0;
   out_2871506608417981660[192] = 0;
   out_2871506608417981660[193] = 0;
   out_2871506608417981660[194] = 0;
   out_2871506608417981660[195] = 0;
   out_2871506608417981660[196] = 0;
   out_2871506608417981660[197] = 0;
   out_2871506608417981660[198] = 0;
   out_2871506608417981660[199] = 0;
   out_2871506608417981660[200] = 0;
   out_2871506608417981660[201] = 0;
   out_2871506608417981660[202] = 0;
   out_2871506608417981660[203] = 0;
   out_2871506608417981660[204] = 0;
   out_2871506608417981660[205] = 0;
   out_2871506608417981660[206] = 0;
   out_2871506608417981660[207] = 0;
   out_2871506608417981660[208] = 0;
   out_2871506608417981660[209] = 1;
   out_2871506608417981660[210] = 0;
   out_2871506608417981660[211] = 0;
   out_2871506608417981660[212] = 0;
   out_2871506608417981660[213] = 0;
   out_2871506608417981660[214] = 0;
   out_2871506608417981660[215] = 0;
   out_2871506608417981660[216] = 0;
   out_2871506608417981660[217] = 0;
   out_2871506608417981660[218] = 0;
   out_2871506608417981660[219] = 0;
   out_2871506608417981660[220] = 0;
   out_2871506608417981660[221] = 0;
   out_2871506608417981660[222] = 0;
   out_2871506608417981660[223] = 0;
   out_2871506608417981660[224] = 0;
   out_2871506608417981660[225] = 0;
   out_2871506608417981660[226] = 0;
   out_2871506608417981660[227] = 0;
   out_2871506608417981660[228] = 1;
   out_2871506608417981660[229] = 0;
   out_2871506608417981660[230] = 0;
   out_2871506608417981660[231] = 0;
   out_2871506608417981660[232] = 0;
   out_2871506608417981660[233] = 0;
   out_2871506608417981660[234] = 0;
   out_2871506608417981660[235] = 0;
   out_2871506608417981660[236] = 0;
   out_2871506608417981660[237] = 0;
   out_2871506608417981660[238] = 0;
   out_2871506608417981660[239] = 0;
   out_2871506608417981660[240] = 0;
   out_2871506608417981660[241] = 0;
   out_2871506608417981660[242] = 0;
   out_2871506608417981660[243] = 0;
   out_2871506608417981660[244] = 0;
   out_2871506608417981660[245] = 0;
   out_2871506608417981660[246] = 0;
   out_2871506608417981660[247] = 1;
   out_2871506608417981660[248] = 0;
   out_2871506608417981660[249] = 0;
   out_2871506608417981660[250] = 0;
   out_2871506608417981660[251] = 0;
   out_2871506608417981660[252] = 0;
   out_2871506608417981660[253] = 0;
   out_2871506608417981660[254] = 0;
   out_2871506608417981660[255] = 0;
   out_2871506608417981660[256] = 0;
   out_2871506608417981660[257] = 0;
   out_2871506608417981660[258] = 0;
   out_2871506608417981660[259] = 0;
   out_2871506608417981660[260] = 0;
   out_2871506608417981660[261] = 0;
   out_2871506608417981660[262] = 0;
   out_2871506608417981660[263] = 0;
   out_2871506608417981660[264] = 0;
   out_2871506608417981660[265] = 0;
   out_2871506608417981660[266] = 1;
   out_2871506608417981660[267] = 0;
   out_2871506608417981660[268] = 0;
   out_2871506608417981660[269] = 0;
   out_2871506608417981660[270] = 0;
   out_2871506608417981660[271] = 0;
   out_2871506608417981660[272] = 0;
   out_2871506608417981660[273] = 0;
   out_2871506608417981660[274] = 0;
   out_2871506608417981660[275] = 0;
   out_2871506608417981660[276] = 0;
   out_2871506608417981660[277] = 0;
   out_2871506608417981660[278] = 0;
   out_2871506608417981660[279] = 0;
   out_2871506608417981660[280] = 0;
   out_2871506608417981660[281] = 0;
   out_2871506608417981660[282] = 0;
   out_2871506608417981660[283] = 0;
   out_2871506608417981660[284] = 0;
   out_2871506608417981660[285] = 1;
   out_2871506608417981660[286] = 0;
   out_2871506608417981660[287] = 0;
   out_2871506608417981660[288] = 0;
   out_2871506608417981660[289] = 0;
   out_2871506608417981660[290] = 0;
   out_2871506608417981660[291] = 0;
   out_2871506608417981660[292] = 0;
   out_2871506608417981660[293] = 0;
   out_2871506608417981660[294] = 0;
   out_2871506608417981660[295] = 0;
   out_2871506608417981660[296] = 0;
   out_2871506608417981660[297] = 0;
   out_2871506608417981660[298] = 0;
   out_2871506608417981660[299] = 0;
   out_2871506608417981660[300] = 0;
   out_2871506608417981660[301] = 0;
   out_2871506608417981660[302] = 0;
   out_2871506608417981660[303] = 0;
   out_2871506608417981660[304] = 1;
   out_2871506608417981660[305] = 0;
   out_2871506608417981660[306] = 0;
   out_2871506608417981660[307] = 0;
   out_2871506608417981660[308] = 0;
   out_2871506608417981660[309] = 0;
   out_2871506608417981660[310] = 0;
   out_2871506608417981660[311] = 0;
   out_2871506608417981660[312] = 0;
   out_2871506608417981660[313] = 0;
   out_2871506608417981660[314] = 0;
   out_2871506608417981660[315] = 0;
   out_2871506608417981660[316] = 0;
   out_2871506608417981660[317] = 0;
   out_2871506608417981660[318] = 0;
   out_2871506608417981660[319] = 0;
   out_2871506608417981660[320] = 0;
   out_2871506608417981660[321] = 0;
   out_2871506608417981660[322] = 0;
   out_2871506608417981660[323] = 1;
}
void h_4(double *state, double *unused, double *out_4111507183774269852) {
   out_4111507183774269852[0] = state[6] + state[9];
   out_4111507183774269852[1] = state[7] + state[10];
   out_4111507183774269852[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6669333829697348087) {
   out_6669333829697348087[0] = 0;
   out_6669333829697348087[1] = 0;
   out_6669333829697348087[2] = 0;
   out_6669333829697348087[3] = 0;
   out_6669333829697348087[4] = 0;
   out_6669333829697348087[5] = 0;
   out_6669333829697348087[6] = 1;
   out_6669333829697348087[7] = 0;
   out_6669333829697348087[8] = 0;
   out_6669333829697348087[9] = 1;
   out_6669333829697348087[10] = 0;
   out_6669333829697348087[11] = 0;
   out_6669333829697348087[12] = 0;
   out_6669333829697348087[13] = 0;
   out_6669333829697348087[14] = 0;
   out_6669333829697348087[15] = 0;
   out_6669333829697348087[16] = 0;
   out_6669333829697348087[17] = 0;
   out_6669333829697348087[18] = 0;
   out_6669333829697348087[19] = 0;
   out_6669333829697348087[20] = 0;
   out_6669333829697348087[21] = 0;
   out_6669333829697348087[22] = 0;
   out_6669333829697348087[23] = 0;
   out_6669333829697348087[24] = 0;
   out_6669333829697348087[25] = 1;
   out_6669333829697348087[26] = 0;
   out_6669333829697348087[27] = 0;
   out_6669333829697348087[28] = 1;
   out_6669333829697348087[29] = 0;
   out_6669333829697348087[30] = 0;
   out_6669333829697348087[31] = 0;
   out_6669333829697348087[32] = 0;
   out_6669333829697348087[33] = 0;
   out_6669333829697348087[34] = 0;
   out_6669333829697348087[35] = 0;
   out_6669333829697348087[36] = 0;
   out_6669333829697348087[37] = 0;
   out_6669333829697348087[38] = 0;
   out_6669333829697348087[39] = 0;
   out_6669333829697348087[40] = 0;
   out_6669333829697348087[41] = 0;
   out_6669333829697348087[42] = 0;
   out_6669333829697348087[43] = 0;
   out_6669333829697348087[44] = 1;
   out_6669333829697348087[45] = 0;
   out_6669333829697348087[46] = 0;
   out_6669333829697348087[47] = 1;
   out_6669333829697348087[48] = 0;
   out_6669333829697348087[49] = 0;
   out_6669333829697348087[50] = 0;
   out_6669333829697348087[51] = 0;
   out_6669333829697348087[52] = 0;
   out_6669333829697348087[53] = 0;
}
void h_10(double *state, double *unused, double *out_4450495605277066081) {
   out_4450495605277066081[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4450495605277066081[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4450495605277066081[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4073570283606264245) {
   out_4073570283606264245[0] = 0;
   out_4073570283606264245[1] = 9.8100000000000005*cos(state[1]);
   out_4073570283606264245[2] = 0;
   out_4073570283606264245[3] = 0;
   out_4073570283606264245[4] = -state[8];
   out_4073570283606264245[5] = state[7];
   out_4073570283606264245[6] = 0;
   out_4073570283606264245[7] = state[5];
   out_4073570283606264245[8] = -state[4];
   out_4073570283606264245[9] = 0;
   out_4073570283606264245[10] = 0;
   out_4073570283606264245[11] = 0;
   out_4073570283606264245[12] = 1;
   out_4073570283606264245[13] = 0;
   out_4073570283606264245[14] = 0;
   out_4073570283606264245[15] = 1;
   out_4073570283606264245[16] = 0;
   out_4073570283606264245[17] = 0;
   out_4073570283606264245[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4073570283606264245[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4073570283606264245[20] = 0;
   out_4073570283606264245[21] = state[8];
   out_4073570283606264245[22] = 0;
   out_4073570283606264245[23] = -state[6];
   out_4073570283606264245[24] = -state[5];
   out_4073570283606264245[25] = 0;
   out_4073570283606264245[26] = state[3];
   out_4073570283606264245[27] = 0;
   out_4073570283606264245[28] = 0;
   out_4073570283606264245[29] = 0;
   out_4073570283606264245[30] = 0;
   out_4073570283606264245[31] = 1;
   out_4073570283606264245[32] = 0;
   out_4073570283606264245[33] = 0;
   out_4073570283606264245[34] = 1;
   out_4073570283606264245[35] = 0;
   out_4073570283606264245[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4073570283606264245[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4073570283606264245[38] = 0;
   out_4073570283606264245[39] = -state[7];
   out_4073570283606264245[40] = state[6];
   out_4073570283606264245[41] = 0;
   out_4073570283606264245[42] = state[4];
   out_4073570283606264245[43] = -state[3];
   out_4073570283606264245[44] = 0;
   out_4073570283606264245[45] = 0;
   out_4073570283606264245[46] = 0;
   out_4073570283606264245[47] = 0;
   out_4073570283606264245[48] = 0;
   out_4073570283606264245[49] = 0;
   out_4073570283606264245[50] = 1;
   out_4073570283606264245[51] = 0;
   out_4073570283606264245[52] = 0;
   out_4073570283606264245[53] = 1;
}
void h_13(double *state, double *unused, double *out_793893654735412725) {
   out_793893654735412725[0] = state[3];
   out_793893654735412725[1] = state[4];
   out_793893654735412725[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4166779035695502600) {
   out_4166779035695502600[0] = 0;
   out_4166779035695502600[1] = 0;
   out_4166779035695502600[2] = 0;
   out_4166779035695502600[3] = 1;
   out_4166779035695502600[4] = 0;
   out_4166779035695502600[5] = 0;
   out_4166779035695502600[6] = 0;
   out_4166779035695502600[7] = 0;
   out_4166779035695502600[8] = 0;
   out_4166779035695502600[9] = 0;
   out_4166779035695502600[10] = 0;
   out_4166779035695502600[11] = 0;
   out_4166779035695502600[12] = 0;
   out_4166779035695502600[13] = 0;
   out_4166779035695502600[14] = 0;
   out_4166779035695502600[15] = 0;
   out_4166779035695502600[16] = 0;
   out_4166779035695502600[17] = 0;
   out_4166779035695502600[18] = 0;
   out_4166779035695502600[19] = 0;
   out_4166779035695502600[20] = 0;
   out_4166779035695502600[21] = 0;
   out_4166779035695502600[22] = 1;
   out_4166779035695502600[23] = 0;
   out_4166779035695502600[24] = 0;
   out_4166779035695502600[25] = 0;
   out_4166779035695502600[26] = 0;
   out_4166779035695502600[27] = 0;
   out_4166779035695502600[28] = 0;
   out_4166779035695502600[29] = 0;
   out_4166779035695502600[30] = 0;
   out_4166779035695502600[31] = 0;
   out_4166779035695502600[32] = 0;
   out_4166779035695502600[33] = 0;
   out_4166779035695502600[34] = 0;
   out_4166779035695502600[35] = 0;
   out_4166779035695502600[36] = 0;
   out_4166779035695502600[37] = 0;
   out_4166779035695502600[38] = 0;
   out_4166779035695502600[39] = 0;
   out_4166779035695502600[40] = 0;
   out_4166779035695502600[41] = 1;
   out_4166779035695502600[42] = 0;
   out_4166779035695502600[43] = 0;
   out_4166779035695502600[44] = 0;
   out_4166779035695502600[45] = 0;
   out_4166779035695502600[46] = 0;
   out_4166779035695502600[47] = 0;
   out_4166779035695502600[48] = 0;
   out_4166779035695502600[49] = 0;
   out_4166779035695502600[50] = 0;
   out_4166779035695502600[51] = 0;
   out_4166779035695502600[52] = 0;
   out_4166779035695502600[53] = 0;
}
void h_14(double *state, double *unused, double *out_7083587447686540129) {
   out_7083587447686540129[0] = state[6];
   out_7083587447686540129[1] = state[7];
   out_7083587447686540129[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3586545397401975791) {
   out_3586545397401975791[0] = 0;
   out_3586545397401975791[1] = 0;
   out_3586545397401975791[2] = 0;
   out_3586545397401975791[3] = 0;
   out_3586545397401975791[4] = 0;
   out_3586545397401975791[5] = 0;
   out_3586545397401975791[6] = 1;
   out_3586545397401975791[7] = 0;
   out_3586545397401975791[8] = 0;
   out_3586545397401975791[9] = 0;
   out_3586545397401975791[10] = 0;
   out_3586545397401975791[11] = 0;
   out_3586545397401975791[12] = 0;
   out_3586545397401975791[13] = 0;
   out_3586545397401975791[14] = 0;
   out_3586545397401975791[15] = 0;
   out_3586545397401975791[16] = 0;
   out_3586545397401975791[17] = 0;
   out_3586545397401975791[18] = 0;
   out_3586545397401975791[19] = 0;
   out_3586545397401975791[20] = 0;
   out_3586545397401975791[21] = 0;
   out_3586545397401975791[22] = 0;
   out_3586545397401975791[23] = 0;
   out_3586545397401975791[24] = 0;
   out_3586545397401975791[25] = 1;
   out_3586545397401975791[26] = 0;
   out_3586545397401975791[27] = 0;
   out_3586545397401975791[28] = 0;
   out_3586545397401975791[29] = 0;
   out_3586545397401975791[30] = 0;
   out_3586545397401975791[31] = 0;
   out_3586545397401975791[32] = 0;
   out_3586545397401975791[33] = 0;
   out_3586545397401975791[34] = 0;
   out_3586545397401975791[35] = 0;
   out_3586545397401975791[36] = 0;
   out_3586545397401975791[37] = 0;
   out_3586545397401975791[38] = 0;
   out_3586545397401975791[39] = 0;
   out_3586545397401975791[40] = 0;
   out_3586545397401975791[41] = 0;
   out_3586545397401975791[42] = 0;
   out_3586545397401975791[43] = 0;
   out_3586545397401975791[44] = 1;
   out_3586545397401975791[45] = 0;
   out_3586545397401975791[46] = 0;
   out_3586545397401975791[47] = 0;
   out_3586545397401975791[48] = 0;
   out_3586545397401975791[49] = 0;
   out_3586545397401975791[50] = 0;
   out_3586545397401975791[51] = 0;
   out_3586545397401975791[52] = 0;
   out_3586545397401975791[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7592824953809777490) {
  err_fun(nom_x, delta_x, out_7592824953809777490);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_456517535878658965) {
  inv_err_fun(nom_x, true_x, out_456517535878658965);
}
void pose_H_mod_fun(double *state, double *out_2068862402385641051) {
  H_mod_fun(state, out_2068862402385641051);
}
void pose_f_fun(double *state, double dt, double *out_1152643037574636004) {
  f_fun(state,  dt, out_1152643037574636004);
}
void pose_F_fun(double *state, double dt, double *out_2871506608417981660) {
  F_fun(state,  dt, out_2871506608417981660);
}
void pose_h_4(double *state, double *unused, double *out_4111507183774269852) {
  h_4(state, unused, out_4111507183774269852);
}
void pose_H_4(double *state, double *unused, double *out_6669333829697348087) {
  H_4(state, unused, out_6669333829697348087);
}
void pose_h_10(double *state, double *unused, double *out_4450495605277066081) {
  h_10(state, unused, out_4450495605277066081);
}
void pose_H_10(double *state, double *unused, double *out_4073570283606264245) {
  H_10(state, unused, out_4073570283606264245);
}
void pose_h_13(double *state, double *unused, double *out_793893654735412725) {
  h_13(state, unused, out_793893654735412725);
}
void pose_H_13(double *state, double *unused, double *out_4166779035695502600) {
  H_13(state, unused, out_4166779035695502600);
}
void pose_h_14(double *state, double *unused, double *out_7083587447686540129) {
  h_14(state, unused, out_7083587447686540129);
}
void pose_H_14(double *state, double *unused, double *out_3586545397401975791) {
  H_14(state, unused, out_3586545397401975791);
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
