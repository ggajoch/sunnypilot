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
void err_fun(double *nom_x, double *delta_x, double *out_8308966010703051341) {
   out_8308966010703051341[0] = delta_x[0] + nom_x[0];
   out_8308966010703051341[1] = delta_x[1] + nom_x[1];
   out_8308966010703051341[2] = delta_x[2] + nom_x[2];
   out_8308966010703051341[3] = delta_x[3] + nom_x[3];
   out_8308966010703051341[4] = delta_x[4] + nom_x[4];
   out_8308966010703051341[5] = delta_x[5] + nom_x[5];
   out_8308966010703051341[6] = delta_x[6] + nom_x[6];
   out_8308966010703051341[7] = delta_x[7] + nom_x[7];
   out_8308966010703051341[8] = delta_x[8] + nom_x[8];
   out_8308966010703051341[9] = delta_x[9] + nom_x[9];
   out_8308966010703051341[10] = delta_x[10] + nom_x[10];
   out_8308966010703051341[11] = delta_x[11] + nom_x[11];
   out_8308966010703051341[12] = delta_x[12] + nom_x[12];
   out_8308966010703051341[13] = delta_x[13] + nom_x[13];
   out_8308966010703051341[14] = delta_x[14] + nom_x[14];
   out_8308966010703051341[15] = delta_x[15] + nom_x[15];
   out_8308966010703051341[16] = delta_x[16] + nom_x[16];
   out_8308966010703051341[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5641183388314182854) {
   out_5641183388314182854[0] = -nom_x[0] + true_x[0];
   out_5641183388314182854[1] = -nom_x[1] + true_x[1];
   out_5641183388314182854[2] = -nom_x[2] + true_x[2];
   out_5641183388314182854[3] = -nom_x[3] + true_x[3];
   out_5641183388314182854[4] = -nom_x[4] + true_x[4];
   out_5641183388314182854[5] = -nom_x[5] + true_x[5];
   out_5641183388314182854[6] = -nom_x[6] + true_x[6];
   out_5641183388314182854[7] = -nom_x[7] + true_x[7];
   out_5641183388314182854[8] = -nom_x[8] + true_x[8];
   out_5641183388314182854[9] = -nom_x[9] + true_x[9];
   out_5641183388314182854[10] = -nom_x[10] + true_x[10];
   out_5641183388314182854[11] = -nom_x[11] + true_x[11];
   out_5641183388314182854[12] = -nom_x[12] + true_x[12];
   out_5641183388314182854[13] = -nom_x[13] + true_x[13];
   out_5641183388314182854[14] = -nom_x[14] + true_x[14];
   out_5641183388314182854[15] = -nom_x[15] + true_x[15];
   out_5641183388314182854[16] = -nom_x[16] + true_x[16];
   out_5641183388314182854[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5450245624713800926) {
   out_5450245624713800926[0] = 1.0;
   out_5450245624713800926[1] = 0.0;
   out_5450245624713800926[2] = 0.0;
   out_5450245624713800926[3] = 0.0;
   out_5450245624713800926[4] = 0.0;
   out_5450245624713800926[5] = 0.0;
   out_5450245624713800926[6] = 0.0;
   out_5450245624713800926[7] = 0.0;
   out_5450245624713800926[8] = 0.0;
   out_5450245624713800926[9] = 0.0;
   out_5450245624713800926[10] = 0.0;
   out_5450245624713800926[11] = 0.0;
   out_5450245624713800926[12] = 0.0;
   out_5450245624713800926[13] = 0.0;
   out_5450245624713800926[14] = 0.0;
   out_5450245624713800926[15] = 0.0;
   out_5450245624713800926[16] = 0.0;
   out_5450245624713800926[17] = 0.0;
   out_5450245624713800926[18] = 0.0;
   out_5450245624713800926[19] = 1.0;
   out_5450245624713800926[20] = 0.0;
   out_5450245624713800926[21] = 0.0;
   out_5450245624713800926[22] = 0.0;
   out_5450245624713800926[23] = 0.0;
   out_5450245624713800926[24] = 0.0;
   out_5450245624713800926[25] = 0.0;
   out_5450245624713800926[26] = 0.0;
   out_5450245624713800926[27] = 0.0;
   out_5450245624713800926[28] = 0.0;
   out_5450245624713800926[29] = 0.0;
   out_5450245624713800926[30] = 0.0;
   out_5450245624713800926[31] = 0.0;
   out_5450245624713800926[32] = 0.0;
   out_5450245624713800926[33] = 0.0;
   out_5450245624713800926[34] = 0.0;
   out_5450245624713800926[35] = 0.0;
   out_5450245624713800926[36] = 0.0;
   out_5450245624713800926[37] = 0.0;
   out_5450245624713800926[38] = 1.0;
   out_5450245624713800926[39] = 0.0;
   out_5450245624713800926[40] = 0.0;
   out_5450245624713800926[41] = 0.0;
   out_5450245624713800926[42] = 0.0;
   out_5450245624713800926[43] = 0.0;
   out_5450245624713800926[44] = 0.0;
   out_5450245624713800926[45] = 0.0;
   out_5450245624713800926[46] = 0.0;
   out_5450245624713800926[47] = 0.0;
   out_5450245624713800926[48] = 0.0;
   out_5450245624713800926[49] = 0.0;
   out_5450245624713800926[50] = 0.0;
   out_5450245624713800926[51] = 0.0;
   out_5450245624713800926[52] = 0.0;
   out_5450245624713800926[53] = 0.0;
   out_5450245624713800926[54] = 0.0;
   out_5450245624713800926[55] = 0.0;
   out_5450245624713800926[56] = 0.0;
   out_5450245624713800926[57] = 1.0;
   out_5450245624713800926[58] = 0.0;
   out_5450245624713800926[59] = 0.0;
   out_5450245624713800926[60] = 0.0;
   out_5450245624713800926[61] = 0.0;
   out_5450245624713800926[62] = 0.0;
   out_5450245624713800926[63] = 0.0;
   out_5450245624713800926[64] = 0.0;
   out_5450245624713800926[65] = 0.0;
   out_5450245624713800926[66] = 0.0;
   out_5450245624713800926[67] = 0.0;
   out_5450245624713800926[68] = 0.0;
   out_5450245624713800926[69] = 0.0;
   out_5450245624713800926[70] = 0.0;
   out_5450245624713800926[71] = 0.0;
   out_5450245624713800926[72] = 0.0;
   out_5450245624713800926[73] = 0.0;
   out_5450245624713800926[74] = 0.0;
   out_5450245624713800926[75] = 0.0;
   out_5450245624713800926[76] = 1.0;
   out_5450245624713800926[77] = 0.0;
   out_5450245624713800926[78] = 0.0;
   out_5450245624713800926[79] = 0.0;
   out_5450245624713800926[80] = 0.0;
   out_5450245624713800926[81] = 0.0;
   out_5450245624713800926[82] = 0.0;
   out_5450245624713800926[83] = 0.0;
   out_5450245624713800926[84] = 0.0;
   out_5450245624713800926[85] = 0.0;
   out_5450245624713800926[86] = 0.0;
   out_5450245624713800926[87] = 0.0;
   out_5450245624713800926[88] = 0.0;
   out_5450245624713800926[89] = 0.0;
   out_5450245624713800926[90] = 0.0;
   out_5450245624713800926[91] = 0.0;
   out_5450245624713800926[92] = 0.0;
   out_5450245624713800926[93] = 0.0;
   out_5450245624713800926[94] = 0.0;
   out_5450245624713800926[95] = 1.0;
   out_5450245624713800926[96] = 0.0;
   out_5450245624713800926[97] = 0.0;
   out_5450245624713800926[98] = 0.0;
   out_5450245624713800926[99] = 0.0;
   out_5450245624713800926[100] = 0.0;
   out_5450245624713800926[101] = 0.0;
   out_5450245624713800926[102] = 0.0;
   out_5450245624713800926[103] = 0.0;
   out_5450245624713800926[104] = 0.0;
   out_5450245624713800926[105] = 0.0;
   out_5450245624713800926[106] = 0.0;
   out_5450245624713800926[107] = 0.0;
   out_5450245624713800926[108] = 0.0;
   out_5450245624713800926[109] = 0.0;
   out_5450245624713800926[110] = 0.0;
   out_5450245624713800926[111] = 0.0;
   out_5450245624713800926[112] = 0.0;
   out_5450245624713800926[113] = 0.0;
   out_5450245624713800926[114] = 1.0;
   out_5450245624713800926[115] = 0.0;
   out_5450245624713800926[116] = 0.0;
   out_5450245624713800926[117] = 0.0;
   out_5450245624713800926[118] = 0.0;
   out_5450245624713800926[119] = 0.0;
   out_5450245624713800926[120] = 0.0;
   out_5450245624713800926[121] = 0.0;
   out_5450245624713800926[122] = 0.0;
   out_5450245624713800926[123] = 0.0;
   out_5450245624713800926[124] = 0.0;
   out_5450245624713800926[125] = 0.0;
   out_5450245624713800926[126] = 0.0;
   out_5450245624713800926[127] = 0.0;
   out_5450245624713800926[128] = 0.0;
   out_5450245624713800926[129] = 0.0;
   out_5450245624713800926[130] = 0.0;
   out_5450245624713800926[131] = 0.0;
   out_5450245624713800926[132] = 0.0;
   out_5450245624713800926[133] = 1.0;
   out_5450245624713800926[134] = 0.0;
   out_5450245624713800926[135] = 0.0;
   out_5450245624713800926[136] = 0.0;
   out_5450245624713800926[137] = 0.0;
   out_5450245624713800926[138] = 0.0;
   out_5450245624713800926[139] = 0.0;
   out_5450245624713800926[140] = 0.0;
   out_5450245624713800926[141] = 0.0;
   out_5450245624713800926[142] = 0.0;
   out_5450245624713800926[143] = 0.0;
   out_5450245624713800926[144] = 0.0;
   out_5450245624713800926[145] = 0.0;
   out_5450245624713800926[146] = 0.0;
   out_5450245624713800926[147] = 0.0;
   out_5450245624713800926[148] = 0.0;
   out_5450245624713800926[149] = 0.0;
   out_5450245624713800926[150] = 0.0;
   out_5450245624713800926[151] = 0.0;
   out_5450245624713800926[152] = 1.0;
   out_5450245624713800926[153] = 0.0;
   out_5450245624713800926[154] = 0.0;
   out_5450245624713800926[155] = 0.0;
   out_5450245624713800926[156] = 0.0;
   out_5450245624713800926[157] = 0.0;
   out_5450245624713800926[158] = 0.0;
   out_5450245624713800926[159] = 0.0;
   out_5450245624713800926[160] = 0.0;
   out_5450245624713800926[161] = 0.0;
   out_5450245624713800926[162] = 0.0;
   out_5450245624713800926[163] = 0.0;
   out_5450245624713800926[164] = 0.0;
   out_5450245624713800926[165] = 0.0;
   out_5450245624713800926[166] = 0.0;
   out_5450245624713800926[167] = 0.0;
   out_5450245624713800926[168] = 0.0;
   out_5450245624713800926[169] = 0.0;
   out_5450245624713800926[170] = 0.0;
   out_5450245624713800926[171] = 1.0;
   out_5450245624713800926[172] = 0.0;
   out_5450245624713800926[173] = 0.0;
   out_5450245624713800926[174] = 0.0;
   out_5450245624713800926[175] = 0.0;
   out_5450245624713800926[176] = 0.0;
   out_5450245624713800926[177] = 0.0;
   out_5450245624713800926[178] = 0.0;
   out_5450245624713800926[179] = 0.0;
   out_5450245624713800926[180] = 0.0;
   out_5450245624713800926[181] = 0.0;
   out_5450245624713800926[182] = 0.0;
   out_5450245624713800926[183] = 0.0;
   out_5450245624713800926[184] = 0.0;
   out_5450245624713800926[185] = 0.0;
   out_5450245624713800926[186] = 0.0;
   out_5450245624713800926[187] = 0.0;
   out_5450245624713800926[188] = 0.0;
   out_5450245624713800926[189] = 0.0;
   out_5450245624713800926[190] = 1.0;
   out_5450245624713800926[191] = 0.0;
   out_5450245624713800926[192] = 0.0;
   out_5450245624713800926[193] = 0.0;
   out_5450245624713800926[194] = 0.0;
   out_5450245624713800926[195] = 0.0;
   out_5450245624713800926[196] = 0.0;
   out_5450245624713800926[197] = 0.0;
   out_5450245624713800926[198] = 0.0;
   out_5450245624713800926[199] = 0.0;
   out_5450245624713800926[200] = 0.0;
   out_5450245624713800926[201] = 0.0;
   out_5450245624713800926[202] = 0.0;
   out_5450245624713800926[203] = 0.0;
   out_5450245624713800926[204] = 0.0;
   out_5450245624713800926[205] = 0.0;
   out_5450245624713800926[206] = 0.0;
   out_5450245624713800926[207] = 0.0;
   out_5450245624713800926[208] = 0.0;
   out_5450245624713800926[209] = 1.0;
   out_5450245624713800926[210] = 0.0;
   out_5450245624713800926[211] = 0.0;
   out_5450245624713800926[212] = 0.0;
   out_5450245624713800926[213] = 0.0;
   out_5450245624713800926[214] = 0.0;
   out_5450245624713800926[215] = 0.0;
   out_5450245624713800926[216] = 0.0;
   out_5450245624713800926[217] = 0.0;
   out_5450245624713800926[218] = 0.0;
   out_5450245624713800926[219] = 0.0;
   out_5450245624713800926[220] = 0.0;
   out_5450245624713800926[221] = 0.0;
   out_5450245624713800926[222] = 0.0;
   out_5450245624713800926[223] = 0.0;
   out_5450245624713800926[224] = 0.0;
   out_5450245624713800926[225] = 0.0;
   out_5450245624713800926[226] = 0.0;
   out_5450245624713800926[227] = 0.0;
   out_5450245624713800926[228] = 1.0;
   out_5450245624713800926[229] = 0.0;
   out_5450245624713800926[230] = 0.0;
   out_5450245624713800926[231] = 0.0;
   out_5450245624713800926[232] = 0.0;
   out_5450245624713800926[233] = 0.0;
   out_5450245624713800926[234] = 0.0;
   out_5450245624713800926[235] = 0.0;
   out_5450245624713800926[236] = 0.0;
   out_5450245624713800926[237] = 0.0;
   out_5450245624713800926[238] = 0.0;
   out_5450245624713800926[239] = 0.0;
   out_5450245624713800926[240] = 0.0;
   out_5450245624713800926[241] = 0.0;
   out_5450245624713800926[242] = 0.0;
   out_5450245624713800926[243] = 0.0;
   out_5450245624713800926[244] = 0.0;
   out_5450245624713800926[245] = 0.0;
   out_5450245624713800926[246] = 0.0;
   out_5450245624713800926[247] = 1.0;
   out_5450245624713800926[248] = 0.0;
   out_5450245624713800926[249] = 0.0;
   out_5450245624713800926[250] = 0.0;
   out_5450245624713800926[251] = 0.0;
   out_5450245624713800926[252] = 0.0;
   out_5450245624713800926[253] = 0.0;
   out_5450245624713800926[254] = 0.0;
   out_5450245624713800926[255] = 0.0;
   out_5450245624713800926[256] = 0.0;
   out_5450245624713800926[257] = 0.0;
   out_5450245624713800926[258] = 0.0;
   out_5450245624713800926[259] = 0.0;
   out_5450245624713800926[260] = 0.0;
   out_5450245624713800926[261] = 0.0;
   out_5450245624713800926[262] = 0.0;
   out_5450245624713800926[263] = 0.0;
   out_5450245624713800926[264] = 0.0;
   out_5450245624713800926[265] = 0.0;
   out_5450245624713800926[266] = 1.0;
   out_5450245624713800926[267] = 0.0;
   out_5450245624713800926[268] = 0.0;
   out_5450245624713800926[269] = 0.0;
   out_5450245624713800926[270] = 0.0;
   out_5450245624713800926[271] = 0.0;
   out_5450245624713800926[272] = 0.0;
   out_5450245624713800926[273] = 0.0;
   out_5450245624713800926[274] = 0.0;
   out_5450245624713800926[275] = 0.0;
   out_5450245624713800926[276] = 0.0;
   out_5450245624713800926[277] = 0.0;
   out_5450245624713800926[278] = 0.0;
   out_5450245624713800926[279] = 0.0;
   out_5450245624713800926[280] = 0.0;
   out_5450245624713800926[281] = 0.0;
   out_5450245624713800926[282] = 0.0;
   out_5450245624713800926[283] = 0.0;
   out_5450245624713800926[284] = 0.0;
   out_5450245624713800926[285] = 1.0;
   out_5450245624713800926[286] = 0.0;
   out_5450245624713800926[287] = 0.0;
   out_5450245624713800926[288] = 0.0;
   out_5450245624713800926[289] = 0.0;
   out_5450245624713800926[290] = 0.0;
   out_5450245624713800926[291] = 0.0;
   out_5450245624713800926[292] = 0.0;
   out_5450245624713800926[293] = 0.0;
   out_5450245624713800926[294] = 0.0;
   out_5450245624713800926[295] = 0.0;
   out_5450245624713800926[296] = 0.0;
   out_5450245624713800926[297] = 0.0;
   out_5450245624713800926[298] = 0.0;
   out_5450245624713800926[299] = 0.0;
   out_5450245624713800926[300] = 0.0;
   out_5450245624713800926[301] = 0.0;
   out_5450245624713800926[302] = 0.0;
   out_5450245624713800926[303] = 0.0;
   out_5450245624713800926[304] = 1.0;
   out_5450245624713800926[305] = 0.0;
   out_5450245624713800926[306] = 0.0;
   out_5450245624713800926[307] = 0.0;
   out_5450245624713800926[308] = 0.0;
   out_5450245624713800926[309] = 0.0;
   out_5450245624713800926[310] = 0.0;
   out_5450245624713800926[311] = 0.0;
   out_5450245624713800926[312] = 0.0;
   out_5450245624713800926[313] = 0.0;
   out_5450245624713800926[314] = 0.0;
   out_5450245624713800926[315] = 0.0;
   out_5450245624713800926[316] = 0.0;
   out_5450245624713800926[317] = 0.0;
   out_5450245624713800926[318] = 0.0;
   out_5450245624713800926[319] = 0.0;
   out_5450245624713800926[320] = 0.0;
   out_5450245624713800926[321] = 0.0;
   out_5450245624713800926[322] = 0.0;
   out_5450245624713800926[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3086197872035989095) {
   out_3086197872035989095[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3086197872035989095[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3086197872035989095[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3086197872035989095[3] = dt*state[12] + state[3];
   out_3086197872035989095[4] = dt*state[13] + state[4];
   out_3086197872035989095[5] = dt*state[14] + state[5];
   out_3086197872035989095[6] = state[6];
   out_3086197872035989095[7] = state[7];
   out_3086197872035989095[8] = state[8];
   out_3086197872035989095[9] = state[9];
   out_3086197872035989095[10] = state[10];
   out_3086197872035989095[11] = state[11];
   out_3086197872035989095[12] = state[12];
   out_3086197872035989095[13] = state[13];
   out_3086197872035989095[14] = state[14];
   out_3086197872035989095[15] = state[15];
   out_3086197872035989095[16] = state[16];
   out_3086197872035989095[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2781433355646740761) {
   out_2781433355646740761[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2781433355646740761[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2781433355646740761[2] = 0;
   out_2781433355646740761[3] = 0;
   out_2781433355646740761[4] = 0;
   out_2781433355646740761[5] = 0;
   out_2781433355646740761[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2781433355646740761[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2781433355646740761[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2781433355646740761[9] = 0;
   out_2781433355646740761[10] = 0;
   out_2781433355646740761[11] = 0;
   out_2781433355646740761[12] = 0;
   out_2781433355646740761[13] = 0;
   out_2781433355646740761[14] = 0;
   out_2781433355646740761[15] = 0;
   out_2781433355646740761[16] = 0;
   out_2781433355646740761[17] = 0;
   out_2781433355646740761[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2781433355646740761[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2781433355646740761[20] = 0;
   out_2781433355646740761[21] = 0;
   out_2781433355646740761[22] = 0;
   out_2781433355646740761[23] = 0;
   out_2781433355646740761[24] = 0;
   out_2781433355646740761[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2781433355646740761[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2781433355646740761[27] = 0;
   out_2781433355646740761[28] = 0;
   out_2781433355646740761[29] = 0;
   out_2781433355646740761[30] = 0;
   out_2781433355646740761[31] = 0;
   out_2781433355646740761[32] = 0;
   out_2781433355646740761[33] = 0;
   out_2781433355646740761[34] = 0;
   out_2781433355646740761[35] = 0;
   out_2781433355646740761[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2781433355646740761[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2781433355646740761[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2781433355646740761[39] = 0;
   out_2781433355646740761[40] = 0;
   out_2781433355646740761[41] = 0;
   out_2781433355646740761[42] = 0;
   out_2781433355646740761[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2781433355646740761[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2781433355646740761[45] = 0;
   out_2781433355646740761[46] = 0;
   out_2781433355646740761[47] = 0;
   out_2781433355646740761[48] = 0;
   out_2781433355646740761[49] = 0;
   out_2781433355646740761[50] = 0;
   out_2781433355646740761[51] = 0;
   out_2781433355646740761[52] = 0;
   out_2781433355646740761[53] = 0;
   out_2781433355646740761[54] = 0;
   out_2781433355646740761[55] = 0;
   out_2781433355646740761[56] = 0;
   out_2781433355646740761[57] = 1;
   out_2781433355646740761[58] = 0;
   out_2781433355646740761[59] = 0;
   out_2781433355646740761[60] = 0;
   out_2781433355646740761[61] = 0;
   out_2781433355646740761[62] = 0;
   out_2781433355646740761[63] = 0;
   out_2781433355646740761[64] = 0;
   out_2781433355646740761[65] = 0;
   out_2781433355646740761[66] = dt;
   out_2781433355646740761[67] = 0;
   out_2781433355646740761[68] = 0;
   out_2781433355646740761[69] = 0;
   out_2781433355646740761[70] = 0;
   out_2781433355646740761[71] = 0;
   out_2781433355646740761[72] = 0;
   out_2781433355646740761[73] = 0;
   out_2781433355646740761[74] = 0;
   out_2781433355646740761[75] = 0;
   out_2781433355646740761[76] = 1;
   out_2781433355646740761[77] = 0;
   out_2781433355646740761[78] = 0;
   out_2781433355646740761[79] = 0;
   out_2781433355646740761[80] = 0;
   out_2781433355646740761[81] = 0;
   out_2781433355646740761[82] = 0;
   out_2781433355646740761[83] = 0;
   out_2781433355646740761[84] = 0;
   out_2781433355646740761[85] = dt;
   out_2781433355646740761[86] = 0;
   out_2781433355646740761[87] = 0;
   out_2781433355646740761[88] = 0;
   out_2781433355646740761[89] = 0;
   out_2781433355646740761[90] = 0;
   out_2781433355646740761[91] = 0;
   out_2781433355646740761[92] = 0;
   out_2781433355646740761[93] = 0;
   out_2781433355646740761[94] = 0;
   out_2781433355646740761[95] = 1;
   out_2781433355646740761[96] = 0;
   out_2781433355646740761[97] = 0;
   out_2781433355646740761[98] = 0;
   out_2781433355646740761[99] = 0;
   out_2781433355646740761[100] = 0;
   out_2781433355646740761[101] = 0;
   out_2781433355646740761[102] = 0;
   out_2781433355646740761[103] = 0;
   out_2781433355646740761[104] = dt;
   out_2781433355646740761[105] = 0;
   out_2781433355646740761[106] = 0;
   out_2781433355646740761[107] = 0;
   out_2781433355646740761[108] = 0;
   out_2781433355646740761[109] = 0;
   out_2781433355646740761[110] = 0;
   out_2781433355646740761[111] = 0;
   out_2781433355646740761[112] = 0;
   out_2781433355646740761[113] = 0;
   out_2781433355646740761[114] = 1;
   out_2781433355646740761[115] = 0;
   out_2781433355646740761[116] = 0;
   out_2781433355646740761[117] = 0;
   out_2781433355646740761[118] = 0;
   out_2781433355646740761[119] = 0;
   out_2781433355646740761[120] = 0;
   out_2781433355646740761[121] = 0;
   out_2781433355646740761[122] = 0;
   out_2781433355646740761[123] = 0;
   out_2781433355646740761[124] = 0;
   out_2781433355646740761[125] = 0;
   out_2781433355646740761[126] = 0;
   out_2781433355646740761[127] = 0;
   out_2781433355646740761[128] = 0;
   out_2781433355646740761[129] = 0;
   out_2781433355646740761[130] = 0;
   out_2781433355646740761[131] = 0;
   out_2781433355646740761[132] = 0;
   out_2781433355646740761[133] = 1;
   out_2781433355646740761[134] = 0;
   out_2781433355646740761[135] = 0;
   out_2781433355646740761[136] = 0;
   out_2781433355646740761[137] = 0;
   out_2781433355646740761[138] = 0;
   out_2781433355646740761[139] = 0;
   out_2781433355646740761[140] = 0;
   out_2781433355646740761[141] = 0;
   out_2781433355646740761[142] = 0;
   out_2781433355646740761[143] = 0;
   out_2781433355646740761[144] = 0;
   out_2781433355646740761[145] = 0;
   out_2781433355646740761[146] = 0;
   out_2781433355646740761[147] = 0;
   out_2781433355646740761[148] = 0;
   out_2781433355646740761[149] = 0;
   out_2781433355646740761[150] = 0;
   out_2781433355646740761[151] = 0;
   out_2781433355646740761[152] = 1;
   out_2781433355646740761[153] = 0;
   out_2781433355646740761[154] = 0;
   out_2781433355646740761[155] = 0;
   out_2781433355646740761[156] = 0;
   out_2781433355646740761[157] = 0;
   out_2781433355646740761[158] = 0;
   out_2781433355646740761[159] = 0;
   out_2781433355646740761[160] = 0;
   out_2781433355646740761[161] = 0;
   out_2781433355646740761[162] = 0;
   out_2781433355646740761[163] = 0;
   out_2781433355646740761[164] = 0;
   out_2781433355646740761[165] = 0;
   out_2781433355646740761[166] = 0;
   out_2781433355646740761[167] = 0;
   out_2781433355646740761[168] = 0;
   out_2781433355646740761[169] = 0;
   out_2781433355646740761[170] = 0;
   out_2781433355646740761[171] = 1;
   out_2781433355646740761[172] = 0;
   out_2781433355646740761[173] = 0;
   out_2781433355646740761[174] = 0;
   out_2781433355646740761[175] = 0;
   out_2781433355646740761[176] = 0;
   out_2781433355646740761[177] = 0;
   out_2781433355646740761[178] = 0;
   out_2781433355646740761[179] = 0;
   out_2781433355646740761[180] = 0;
   out_2781433355646740761[181] = 0;
   out_2781433355646740761[182] = 0;
   out_2781433355646740761[183] = 0;
   out_2781433355646740761[184] = 0;
   out_2781433355646740761[185] = 0;
   out_2781433355646740761[186] = 0;
   out_2781433355646740761[187] = 0;
   out_2781433355646740761[188] = 0;
   out_2781433355646740761[189] = 0;
   out_2781433355646740761[190] = 1;
   out_2781433355646740761[191] = 0;
   out_2781433355646740761[192] = 0;
   out_2781433355646740761[193] = 0;
   out_2781433355646740761[194] = 0;
   out_2781433355646740761[195] = 0;
   out_2781433355646740761[196] = 0;
   out_2781433355646740761[197] = 0;
   out_2781433355646740761[198] = 0;
   out_2781433355646740761[199] = 0;
   out_2781433355646740761[200] = 0;
   out_2781433355646740761[201] = 0;
   out_2781433355646740761[202] = 0;
   out_2781433355646740761[203] = 0;
   out_2781433355646740761[204] = 0;
   out_2781433355646740761[205] = 0;
   out_2781433355646740761[206] = 0;
   out_2781433355646740761[207] = 0;
   out_2781433355646740761[208] = 0;
   out_2781433355646740761[209] = 1;
   out_2781433355646740761[210] = 0;
   out_2781433355646740761[211] = 0;
   out_2781433355646740761[212] = 0;
   out_2781433355646740761[213] = 0;
   out_2781433355646740761[214] = 0;
   out_2781433355646740761[215] = 0;
   out_2781433355646740761[216] = 0;
   out_2781433355646740761[217] = 0;
   out_2781433355646740761[218] = 0;
   out_2781433355646740761[219] = 0;
   out_2781433355646740761[220] = 0;
   out_2781433355646740761[221] = 0;
   out_2781433355646740761[222] = 0;
   out_2781433355646740761[223] = 0;
   out_2781433355646740761[224] = 0;
   out_2781433355646740761[225] = 0;
   out_2781433355646740761[226] = 0;
   out_2781433355646740761[227] = 0;
   out_2781433355646740761[228] = 1;
   out_2781433355646740761[229] = 0;
   out_2781433355646740761[230] = 0;
   out_2781433355646740761[231] = 0;
   out_2781433355646740761[232] = 0;
   out_2781433355646740761[233] = 0;
   out_2781433355646740761[234] = 0;
   out_2781433355646740761[235] = 0;
   out_2781433355646740761[236] = 0;
   out_2781433355646740761[237] = 0;
   out_2781433355646740761[238] = 0;
   out_2781433355646740761[239] = 0;
   out_2781433355646740761[240] = 0;
   out_2781433355646740761[241] = 0;
   out_2781433355646740761[242] = 0;
   out_2781433355646740761[243] = 0;
   out_2781433355646740761[244] = 0;
   out_2781433355646740761[245] = 0;
   out_2781433355646740761[246] = 0;
   out_2781433355646740761[247] = 1;
   out_2781433355646740761[248] = 0;
   out_2781433355646740761[249] = 0;
   out_2781433355646740761[250] = 0;
   out_2781433355646740761[251] = 0;
   out_2781433355646740761[252] = 0;
   out_2781433355646740761[253] = 0;
   out_2781433355646740761[254] = 0;
   out_2781433355646740761[255] = 0;
   out_2781433355646740761[256] = 0;
   out_2781433355646740761[257] = 0;
   out_2781433355646740761[258] = 0;
   out_2781433355646740761[259] = 0;
   out_2781433355646740761[260] = 0;
   out_2781433355646740761[261] = 0;
   out_2781433355646740761[262] = 0;
   out_2781433355646740761[263] = 0;
   out_2781433355646740761[264] = 0;
   out_2781433355646740761[265] = 0;
   out_2781433355646740761[266] = 1;
   out_2781433355646740761[267] = 0;
   out_2781433355646740761[268] = 0;
   out_2781433355646740761[269] = 0;
   out_2781433355646740761[270] = 0;
   out_2781433355646740761[271] = 0;
   out_2781433355646740761[272] = 0;
   out_2781433355646740761[273] = 0;
   out_2781433355646740761[274] = 0;
   out_2781433355646740761[275] = 0;
   out_2781433355646740761[276] = 0;
   out_2781433355646740761[277] = 0;
   out_2781433355646740761[278] = 0;
   out_2781433355646740761[279] = 0;
   out_2781433355646740761[280] = 0;
   out_2781433355646740761[281] = 0;
   out_2781433355646740761[282] = 0;
   out_2781433355646740761[283] = 0;
   out_2781433355646740761[284] = 0;
   out_2781433355646740761[285] = 1;
   out_2781433355646740761[286] = 0;
   out_2781433355646740761[287] = 0;
   out_2781433355646740761[288] = 0;
   out_2781433355646740761[289] = 0;
   out_2781433355646740761[290] = 0;
   out_2781433355646740761[291] = 0;
   out_2781433355646740761[292] = 0;
   out_2781433355646740761[293] = 0;
   out_2781433355646740761[294] = 0;
   out_2781433355646740761[295] = 0;
   out_2781433355646740761[296] = 0;
   out_2781433355646740761[297] = 0;
   out_2781433355646740761[298] = 0;
   out_2781433355646740761[299] = 0;
   out_2781433355646740761[300] = 0;
   out_2781433355646740761[301] = 0;
   out_2781433355646740761[302] = 0;
   out_2781433355646740761[303] = 0;
   out_2781433355646740761[304] = 1;
   out_2781433355646740761[305] = 0;
   out_2781433355646740761[306] = 0;
   out_2781433355646740761[307] = 0;
   out_2781433355646740761[308] = 0;
   out_2781433355646740761[309] = 0;
   out_2781433355646740761[310] = 0;
   out_2781433355646740761[311] = 0;
   out_2781433355646740761[312] = 0;
   out_2781433355646740761[313] = 0;
   out_2781433355646740761[314] = 0;
   out_2781433355646740761[315] = 0;
   out_2781433355646740761[316] = 0;
   out_2781433355646740761[317] = 0;
   out_2781433355646740761[318] = 0;
   out_2781433355646740761[319] = 0;
   out_2781433355646740761[320] = 0;
   out_2781433355646740761[321] = 0;
   out_2781433355646740761[322] = 0;
   out_2781433355646740761[323] = 1;
}
void h_4(double *state, double *unused, double *out_8921797872428280738) {
   out_8921797872428280738[0] = state[6] + state[9];
   out_8921797872428280738[1] = state[7] + state[10];
   out_8921797872428280738[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7843980063956669955) {
   out_7843980063956669955[0] = 0;
   out_7843980063956669955[1] = 0;
   out_7843980063956669955[2] = 0;
   out_7843980063956669955[3] = 0;
   out_7843980063956669955[4] = 0;
   out_7843980063956669955[5] = 0;
   out_7843980063956669955[6] = 1;
   out_7843980063956669955[7] = 0;
   out_7843980063956669955[8] = 0;
   out_7843980063956669955[9] = 1;
   out_7843980063956669955[10] = 0;
   out_7843980063956669955[11] = 0;
   out_7843980063956669955[12] = 0;
   out_7843980063956669955[13] = 0;
   out_7843980063956669955[14] = 0;
   out_7843980063956669955[15] = 0;
   out_7843980063956669955[16] = 0;
   out_7843980063956669955[17] = 0;
   out_7843980063956669955[18] = 0;
   out_7843980063956669955[19] = 0;
   out_7843980063956669955[20] = 0;
   out_7843980063956669955[21] = 0;
   out_7843980063956669955[22] = 0;
   out_7843980063956669955[23] = 0;
   out_7843980063956669955[24] = 0;
   out_7843980063956669955[25] = 1;
   out_7843980063956669955[26] = 0;
   out_7843980063956669955[27] = 0;
   out_7843980063956669955[28] = 1;
   out_7843980063956669955[29] = 0;
   out_7843980063956669955[30] = 0;
   out_7843980063956669955[31] = 0;
   out_7843980063956669955[32] = 0;
   out_7843980063956669955[33] = 0;
   out_7843980063956669955[34] = 0;
   out_7843980063956669955[35] = 0;
   out_7843980063956669955[36] = 0;
   out_7843980063956669955[37] = 0;
   out_7843980063956669955[38] = 0;
   out_7843980063956669955[39] = 0;
   out_7843980063956669955[40] = 0;
   out_7843980063956669955[41] = 0;
   out_7843980063956669955[42] = 0;
   out_7843980063956669955[43] = 0;
   out_7843980063956669955[44] = 1;
   out_7843980063956669955[45] = 0;
   out_7843980063956669955[46] = 0;
   out_7843980063956669955[47] = 1;
   out_7843980063956669955[48] = 0;
   out_7843980063956669955[49] = 0;
   out_7843980063956669955[50] = 0;
   out_7843980063956669955[51] = 0;
   out_7843980063956669955[52] = 0;
   out_7843980063956669955[53] = 0;
}
void h_10(double *state, double *unused, double *out_3305251723608119534) {
   out_3305251723608119534[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3305251723608119534[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3305251723608119534[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6998609095998593428) {
   out_6998609095998593428[0] = 0;
   out_6998609095998593428[1] = 9.8100000000000005*cos(state[1]);
   out_6998609095998593428[2] = 0;
   out_6998609095998593428[3] = 0;
   out_6998609095998593428[4] = -state[8];
   out_6998609095998593428[5] = state[7];
   out_6998609095998593428[6] = 0;
   out_6998609095998593428[7] = state[5];
   out_6998609095998593428[8] = -state[4];
   out_6998609095998593428[9] = 0;
   out_6998609095998593428[10] = 0;
   out_6998609095998593428[11] = 0;
   out_6998609095998593428[12] = 1;
   out_6998609095998593428[13] = 0;
   out_6998609095998593428[14] = 0;
   out_6998609095998593428[15] = 1;
   out_6998609095998593428[16] = 0;
   out_6998609095998593428[17] = 0;
   out_6998609095998593428[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6998609095998593428[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6998609095998593428[20] = 0;
   out_6998609095998593428[21] = state[8];
   out_6998609095998593428[22] = 0;
   out_6998609095998593428[23] = -state[6];
   out_6998609095998593428[24] = -state[5];
   out_6998609095998593428[25] = 0;
   out_6998609095998593428[26] = state[3];
   out_6998609095998593428[27] = 0;
   out_6998609095998593428[28] = 0;
   out_6998609095998593428[29] = 0;
   out_6998609095998593428[30] = 0;
   out_6998609095998593428[31] = 1;
   out_6998609095998593428[32] = 0;
   out_6998609095998593428[33] = 0;
   out_6998609095998593428[34] = 1;
   out_6998609095998593428[35] = 0;
   out_6998609095998593428[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6998609095998593428[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6998609095998593428[38] = 0;
   out_6998609095998593428[39] = -state[7];
   out_6998609095998593428[40] = state[6];
   out_6998609095998593428[41] = 0;
   out_6998609095998593428[42] = state[4];
   out_6998609095998593428[43] = -state[3];
   out_6998609095998593428[44] = 0;
   out_6998609095998593428[45] = 0;
   out_6998609095998593428[46] = 0;
   out_6998609095998593428[47] = 0;
   out_6998609095998593428[48] = 0;
   out_6998609095998593428[49] = 0;
   out_6998609095998593428[50] = 1;
   out_6998609095998593428[51] = 0;
   out_6998609095998593428[52] = 0;
   out_6998609095998593428[53] = 1;
}
void h_13(double *state, double *unused, double *out_1651224933631715290) {
   out_1651224933631715290[0] = state[3];
   out_1651224933631715290[1] = state[4];
   out_1651224933631715290[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6769008546450357637) {
   out_6769008546450357637[0] = 0;
   out_6769008546450357637[1] = 0;
   out_6769008546450357637[2] = 0;
   out_6769008546450357637[3] = 1;
   out_6769008546450357637[4] = 0;
   out_6769008546450357637[5] = 0;
   out_6769008546450357637[6] = 0;
   out_6769008546450357637[7] = 0;
   out_6769008546450357637[8] = 0;
   out_6769008546450357637[9] = 0;
   out_6769008546450357637[10] = 0;
   out_6769008546450357637[11] = 0;
   out_6769008546450357637[12] = 0;
   out_6769008546450357637[13] = 0;
   out_6769008546450357637[14] = 0;
   out_6769008546450357637[15] = 0;
   out_6769008546450357637[16] = 0;
   out_6769008546450357637[17] = 0;
   out_6769008546450357637[18] = 0;
   out_6769008546450357637[19] = 0;
   out_6769008546450357637[20] = 0;
   out_6769008546450357637[21] = 0;
   out_6769008546450357637[22] = 1;
   out_6769008546450357637[23] = 0;
   out_6769008546450357637[24] = 0;
   out_6769008546450357637[25] = 0;
   out_6769008546450357637[26] = 0;
   out_6769008546450357637[27] = 0;
   out_6769008546450357637[28] = 0;
   out_6769008546450357637[29] = 0;
   out_6769008546450357637[30] = 0;
   out_6769008546450357637[31] = 0;
   out_6769008546450357637[32] = 0;
   out_6769008546450357637[33] = 0;
   out_6769008546450357637[34] = 0;
   out_6769008546450357637[35] = 0;
   out_6769008546450357637[36] = 0;
   out_6769008546450357637[37] = 0;
   out_6769008546450357637[38] = 0;
   out_6769008546450357637[39] = 0;
   out_6769008546450357637[40] = 0;
   out_6769008546450357637[41] = 1;
   out_6769008546450357637[42] = 0;
   out_6769008546450357637[43] = 0;
   out_6769008546450357637[44] = 0;
   out_6769008546450357637[45] = 0;
   out_6769008546450357637[46] = 0;
   out_6769008546450357637[47] = 0;
   out_6769008546450357637[48] = 0;
   out_6769008546450357637[49] = 0;
   out_6769008546450357637[50] = 0;
   out_6769008546450357637[51] = 0;
   out_6769008546450357637[52] = 0;
   out_6769008546450357637[53] = 0;
}
void h_14(double *state, double *unused, double *out_3907015574426392504) {
   out_3907015574426392504[0] = state[6];
   out_3907015574426392504[1] = state[7];
   out_3907015574426392504[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7519975577457509365) {
   out_7519975577457509365[0] = 0;
   out_7519975577457509365[1] = 0;
   out_7519975577457509365[2] = 0;
   out_7519975577457509365[3] = 0;
   out_7519975577457509365[4] = 0;
   out_7519975577457509365[5] = 0;
   out_7519975577457509365[6] = 1;
   out_7519975577457509365[7] = 0;
   out_7519975577457509365[8] = 0;
   out_7519975577457509365[9] = 0;
   out_7519975577457509365[10] = 0;
   out_7519975577457509365[11] = 0;
   out_7519975577457509365[12] = 0;
   out_7519975577457509365[13] = 0;
   out_7519975577457509365[14] = 0;
   out_7519975577457509365[15] = 0;
   out_7519975577457509365[16] = 0;
   out_7519975577457509365[17] = 0;
   out_7519975577457509365[18] = 0;
   out_7519975577457509365[19] = 0;
   out_7519975577457509365[20] = 0;
   out_7519975577457509365[21] = 0;
   out_7519975577457509365[22] = 0;
   out_7519975577457509365[23] = 0;
   out_7519975577457509365[24] = 0;
   out_7519975577457509365[25] = 1;
   out_7519975577457509365[26] = 0;
   out_7519975577457509365[27] = 0;
   out_7519975577457509365[28] = 0;
   out_7519975577457509365[29] = 0;
   out_7519975577457509365[30] = 0;
   out_7519975577457509365[31] = 0;
   out_7519975577457509365[32] = 0;
   out_7519975577457509365[33] = 0;
   out_7519975577457509365[34] = 0;
   out_7519975577457509365[35] = 0;
   out_7519975577457509365[36] = 0;
   out_7519975577457509365[37] = 0;
   out_7519975577457509365[38] = 0;
   out_7519975577457509365[39] = 0;
   out_7519975577457509365[40] = 0;
   out_7519975577457509365[41] = 0;
   out_7519975577457509365[42] = 0;
   out_7519975577457509365[43] = 0;
   out_7519975577457509365[44] = 1;
   out_7519975577457509365[45] = 0;
   out_7519975577457509365[46] = 0;
   out_7519975577457509365[47] = 0;
   out_7519975577457509365[48] = 0;
   out_7519975577457509365[49] = 0;
   out_7519975577457509365[50] = 0;
   out_7519975577457509365[51] = 0;
   out_7519975577457509365[52] = 0;
   out_7519975577457509365[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8308966010703051341) {
  err_fun(nom_x, delta_x, out_8308966010703051341);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5641183388314182854) {
  inv_err_fun(nom_x, true_x, out_5641183388314182854);
}
void pose_H_mod_fun(double *state, double *out_5450245624713800926) {
  H_mod_fun(state, out_5450245624713800926);
}
void pose_f_fun(double *state, double dt, double *out_3086197872035989095) {
  f_fun(state,  dt, out_3086197872035989095);
}
void pose_F_fun(double *state, double dt, double *out_2781433355646740761) {
  F_fun(state,  dt, out_2781433355646740761);
}
void pose_h_4(double *state, double *unused, double *out_8921797872428280738) {
  h_4(state, unused, out_8921797872428280738);
}
void pose_H_4(double *state, double *unused, double *out_7843980063956669955) {
  H_4(state, unused, out_7843980063956669955);
}
void pose_h_10(double *state, double *unused, double *out_3305251723608119534) {
  h_10(state, unused, out_3305251723608119534);
}
void pose_H_10(double *state, double *unused, double *out_6998609095998593428) {
  H_10(state, unused, out_6998609095998593428);
}
void pose_h_13(double *state, double *unused, double *out_1651224933631715290) {
  h_13(state, unused, out_1651224933631715290);
}
void pose_H_13(double *state, double *unused, double *out_6769008546450357637) {
  H_13(state, unused, out_6769008546450357637);
}
void pose_h_14(double *state, double *unused, double *out_3907015574426392504) {
  h_14(state, unused, out_3907015574426392504);
}
void pose_H_14(double *state, double *unused, double *out_7519975577457509365) {
  H_14(state, unused, out_7519975577457509365);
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
