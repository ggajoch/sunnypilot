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
void err_fun(double *nom_x, double *delta_x, double *out_6751738105388663101) {
   out_6751738105388663101[0] = delta_x[0] + nom_x[0];
   out_6751738105388663101[1] = delta_x[1] + nom_x[1];
   out_6751738105388663101[2] = delta_x[2] + nom_x[2];
   out_6751738105388663101[3] = delta_x[3] + nom_x[3];
   out_6751738105388663101[4] = delta_x[4] + nom_x[4];
   out_6751738105388663101[5] = delta_x[5] + nom_x[5];
   out_6751738105388663101[6] = delta_x[6] + nom_x[6];
   out_6751738105388663101[7] = delta_x[7] + nom_x[7];
   out_6751738105388663101[8] = delta_x[8] + nom_x[8];
   out_6751738105388663101[9] = delta_x[9] + nom_x[9];
   out_6751738105388663101[10] = delta_x[10] + nom_x[10];
   out_6751738105388663101[11] = delta_x[11] + nom_x[11];
   out_6751738105388663101[12] = delta_x[12] + nom_x[12];
   out_6751738105388663101[13] = delta_x[13] + nom_x[13];
   out_6751738105388663101[14] = delta_x[14] + nom_x[14];
   out_6751738105388663101[15] = delta_x[15] + nom_x[15];
   out_6751738105388663101[16] = delta_x[16] + nom_x[16];
   out_6751738105388663101[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1387395741313330950) {
   out_1387395741313330950[0] = -nom_x[0] + true_x[0];
   out_1387395741313330950[1] = -nom_x[1] + true_x[1];
   out_1387395741313330950[2] = -nom_x[2] + true_x[2];
   out_1387395741313330950[3] = -nom_x[3] + true_x[3];
   out_1387395741313330950[4] = -nom_x[4] + true_x[4];
   out_1387395741313330950[5] = -nom_x[5] + true_x[5];
   out_1387395741313330950[6] = -nom_x[6] + true_x[6];
   out_1387395741313330950[7] = -nom_x[7] + true_x[7];
   out_1387395741313330950[8] = -nom_x[8] + true_x[8];
   out_1387395741313330950[9] = -nom_x[9] + true_x[9];
   out_1387395741313330950[10] = -nom_x[10] + true_x[10];
   out_1387395741313330950[11] = -nom_x[11] + true_x[11];
   out_1387395741313330950[12] = -nom_x[12] + true_x[12];
   out_1387395741313330950[13] = -nom_x[13] + true_x[13];
   out_1387395741313330950[14] = -nom_x[14] + true_x[14];
   out_1387395741313330950[15] = -nom_x[15] + true_x[15];
   out_1387395741313330950[16] = -nom_x[16] + true_x[16];
   out_1387395741313330950[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1102113424080247275) {
   out_1102113424080247275[0] = 1.0;
   out_1102113424080247275[1] = 0.0;
   out_1102113424080247275[2] = 0.0;
   out_1102113424080247275[3] = 0.0;
   out_1102113424080247275[4] = 0.0;
   out_1102113424080247275[5] = 0.0;
   out_1102113424080247275[6] = 0.0;
   out_1102113424080247275[7] = 0.0;
   out_1102113424080247275[8] = 0.0;
   out_1102113424080247275[9] = 0.0;
   out_1102113424080247275[10] = 0.0;
   out_1102113424080247275[11] = 0.0;
   out_1102113424080247275[12] = 0.0;
   out_1102113424080247275[13] = 0.0;
   out_1102113424080247275[14] = 0.0;
   out_1102113424080247275[15] = 0.0;
   out_1102113424080247275[16] = 0.0;
   out_1102113424080247275[17] = 0.0;
   out_1102113424080247275[18] = 0.0;
   out_1102113424080247275[19] = 1.0;
   out_1102113424080247275[20] = 0.0;
   out_1102113424080247275[21] = 0.0;
   out_1102113424080247275[22] = 0.0;
   out_1102113424080247275[23] = 0.0;
   out_1102113424080247275[24] = 0.0;
   out_1102113424080247275[25] = 0.0;
   out_1102113424080247275[26] = 0.0;
   out_1102113424080247275[27] = 0.0;
   out_1102113424080247275[28] = 0.0;
   out_1102113424080247275[29] = 0.0;
   out_1102113424080247275[30] = 0.0;
   out_1102113424080247275[31] = 0.0;
   out_1102113424080247275[32] = 0.0;
   out_1102113424080247275[33] = 0.0;
   out_1102113424080247275[34] = 0.0;
   out_1102113424080247275[35] = 0.0;
   out_1102113424080247275[36] = 0.0;
   out_1102113424080247275[37] = 0.0;
   out_1102113424080247275[38] = 1.0;
   out_1102113424080247275[39] = 0.0;
   out_1102113424080247275[40] = 0.0;
   out_1102113424080247275[41] = 0.0;
   out_1102113424080247275[42] = 0.0;
   out_1102113424080247275[43] = 0.0;
   out_1102113424080247275[44] = 0.0;
   out_1102113424080247275[45] = 0.0;
   out_1102113424080247275[46] = 0.0;
   out_1102113424080247275[47] = 0.0;
   out_1102113424080247275[48] = 0.0;
   out_1102113424080247275[49] = 0.0;
   out_1102113424080247275[50] = 0.0;
   out_1102113424080247275[51] = 0.0;
   out_1102113424080247275[52] = 0.0;
   out_1102113424080247275[53] = 0.0;
   out_1102113424080247275[54] = 0.0;
   out_1102113424080247275[55] = 0.0;
   out_1102113424080247275[56] = 0.0;
   out_1102113424080247275[57] = 1.0;
   out_1102113424080247275[58] = 0.0;
   out_1102113424080247275[59] = 0.0;
   out_1102113424080247275[60] = 0.0;
   out_1102113424080247275[61] = 0.0;
   out_1102113424080247275[62] = 0.0;
   out_1102113424080247275[63] = 0.0;
   out_1102113424080247275[64] = 0.0;
   out_1102113424080247275[65] = 0.0;
   out_1102113424080247275[66] = 0.0;
   out_1102113424080247275[67] = 0.0;
   out_1102113424080247275[68] = 0.0;
   out_1102113424080247275[69] = 0.0;
   out_1102113424080247275[70] = 0.0;
   out_1102113424080247275[71] = 0.0;
   out_1102113424080247275[72] = 0.0;
   out_1102113424080247275[73] = 0.0;
   out_1102113424080247275[74] = 0.0;
   out_1102113424080247275[75] = 0.0;
   out_1102113424080247275[76] = 1.0;
   out_1102113424080247275[77] = 0.0;
   out_1102113424080247275[78] = 0.0;
   out_1102113424080247275[79] = 0.0;
   out_1102113424080247275[80] = 0.0;
   out_1102113424080247275[81] = 0.0;
   out_1102113424080247275[82] = 0.0;
   out_1102113424080247275[83] = 0.0;
   out_1102113424080247275[84] = 0.0;
   out_1102113424080247275[85] = 0.0;
   out_1102113424080247275[86] = 0.0;
   out_1102113424080247275[87] = 0.0;
   out_1102113424080247275[88] = 0.0;
   out_1102113424080247275[89] = 0.0;
   out_1102113424080247275[90] = 0.0;
   out_1102113424080247275[91] = 0.0;
   out_1102113424080247275[92] = 0.0;
   out_1102113424080247275[93] = 0.0;
   out_1102113424080247275[94] = 0.0;
   out_1102113424080247275[95] = 1.0;
   out_1102113424080247275[96] = 0.0;
   out_1102113424080247275[97] = 0.0;
   out_1102113424080247275[98] = 0.0;
   out_1102113424080247275[99] = 0.0;
   out_1102113424080247275[100] = 0.0;
   out_1102113424080247275[101] = 0.0;
   out_1102113424080247275[102] = 0.0;
   out_1102113424080247275[103] = 0.0;
   out_1102113424080247275[104] = 0.0;
   out_1102113424080247275[105] = 0.0;
   out_1102113424080247275[106] = 0.0;
   out_1102113424080247275[107] = 0.0;
   out_1102113424080247275[108] = 0.0;
   out_1102113424080247275[109] = 0.0;
   out_1102113424080247275[110] = 0.0;
   out_1102113424080247275[111] = 0.0;
   out_1102113424080247275[112] = 0.0;
   out_1102113424080247275[113] = 0.0;
   out_1102113424080247275[114] = 1.0;
   out_1102113424080247275[115] = 0.0;
   out_1102113424080247275[116] = 0.0;
   out_1102113424080247275[117] = 0.0;
   out_1102113424080247275[118] = 0.0;
   out_1102113424080247275[119] = 0.0;
   out_1102113424080247275[120] = 0.0;
   out_1102113424080247275[121] = 0.0;
   out_1102113424080247275[122] = 0.0;
   out_1102113424080247275[123] = 0.0;
   out_1102113424080247275[124] = 0.0;
   out_1102113424080247275[125] = 0.0;
   out_1102113424080247275[126] = 0.0;
   out_1102113424080247275[127] = 0.0;
   out_1102113424080247275[128] = 0.0;
   out_1102113424080247275[129] = 0.0;
   out_1102113424080247275[130] = 0.0;
   out_1102113424080247275[131] = 0.0;
   out_1102113424080247275[132] = 0.0;
   out_1102113424080247275[133] = 1.0;
   out_1102113424080247275[134] = 0.0;
   out_1102113424080247275[135] = 0.0;
   out_1102113424080247275[136] = 0.0;
   out_1102113424080247275[137] = 0.0;
   out_1102113424080247275[138] = 0.0;
   out_1102113424080247275[139] = 0.0;
   out_1102113424080247275[140] = 0.0;
   out_1102113424080247275[141] = 0.0;
   out_1102113424080247275[142] = 0.0;
   out_1102113424080247275[143] = 0.0;
   out_1102113424080247275[144] = 0.0;
   out_1102113424080247275[145] = 0.0;
   out_1102113424080247275[146] = 0.0;
   out_1102113424080247275[147] = 0.0;
   out_1102113424080247275[148] = 0.0;
   out_1102113424080247275[149] = 0.0;
   out_1102113424080247275[150] = 0.0;
   out_1102113424080247275[151] = 0.0;
   out_1102113424080247275[152] = 1.0;
   out_1102113424080247275[153] = 0.0;
   out_1102113424080247275[154] = 0.0;
   out_1102113424080247275[155] = 0.0;
   out_1102113424080247275[156] = 0.0;
   out_1102113424080247275[157] = 0.0;
   out_1102113424080247275[158] = 0.0;
   out_1102113424080247275[159] = 0.0;
   out_1102113424080247275[160] = 0.0;
   out_1102113424080247275[161] = 0.0;
   out_1102113424080247275[162] = 0.0;
   out_1102113424080247275[163] = 0.0;
   out_1102113424080247275[164] = 0.0;
   out_1102113424080247275[165] = 0.0;
   out_1102113424080247275[166] = 0.0;
   out_1102113424080247275[167] = 0.0;
   out_1102113424080247275[168] = 0.0;
   out_1102113424080247275[169] = 0.0;
   out_1102113424080247275[170] = 0.0;
   out_1102113424080247275[171] = 1.0;
   out_1102113424080247275[172] = 0.0;
   out_1102113424080247275[173] = 0.0;
   out_1102113424080247275[174] = 0.0;
   out_1102113424080247275[175] = 0.0;
   out_1102113424080247275[176] = 0.0;
   out_1102113424080247275[177] = 0.0;
   out_1102113424080247275[178] = 0.0;
   out_1102113424080247275[179] = 0.0;
   out_1102113424080247275[180] = 0.0;
   out_1102113424080247275[181] = 0.0;
   out_1102113424080247275[182] = 0.0;
   out_1102113424080247275[183] = 0.0;
   out_1102113424080247275[184] = 0.0;
   out_1102113424080247275[185] = 0.0;
   out_1102113424080247275[186] = 0.0;
   out_1102113424080247275[187] = 0.0;
   out_1102113424080247275[188] = 0.0;
   out_1102113424080247275[189] = 0.0;
   out_1102113424080247275[190] = 1.0;
   out_1102113424080247275[191] = 0.0;
   out_1102113424080247275[192] = 0.0;
   out_1102113424080247275[193] = 0.0;
   out_1102113424080247275[194] = 0.0;
   out_1102113424080247275[195] = 0.0;
   out_1102113424080247275[196] = 0.0;
   out_1102113424080247275[197] = 0.0;
   out_1102113424080247275[198] = 0.0;
   out_1102113424080247275[199] = 0.0;
   out_1102113424080247275[200] = 0.0;
   out_1102113424080247275[201] = 0.0;
   out_1102113424080247275[202] = 0.0;
   out_1102113424080247275[203] = 0.0;
   out_1102113424080247275[204] = 0.0;
   out_1102113424080247275[205] = 0.0;
   out_1102113424080247275[206] = 0.0;
   out_1102113424080247275[207] = 0.0;
   out_1102113424080247275[208] = 0.0;
   out_1102113424080247275[209] = 1.0;
   out_1102113424080247275[210] = 0.0;
   out_1102113424080247275[211] = 0.0;
   out_1102113424080247275[212] = 0.0;
   out_1102113424080247275[213] = 0.0;
   out_1102113424080247275[214] = 0.0;
   out_1102113424080247275[215] = 0.0;
   out_1102113424080247275[216] = 0.0;
   out_1102113424080247275[217] = 0.0;
   out_1102113424080247275[218] = 0.0;
   out_1102113424080247275[219] = 0.0;
   out_1102113424080247275[220] = 0.0;
   out_1102113424080247275[221] = 0.0;
   out_1102113424080247275[222] = 0.0;
   out_1102113424080247275[223] = 0.0;
   out_1102113424080247275[224] = 0.0;
   out_1102113424080247275[225] = 0.0;
   out_1102113424080247275[226] = 0.0;
   out_1102113424080247275[227] = 0.0;
   out_1102113424080247275[228] = 1.0;
   out_1102113424080247275[229] = 0.0;
   out_1102113424080247275[230] = 0.0;
   out_1102113424080247275[231] = 0.0;
   out_1102113424080247275[232] = 0.0;
   out_1102113424080247275[233] = 0.0;
   out_1102113424080247275[234] = 0.0;
   out_1102113424080247275[235] = 0.0;
   out_1102113424080247275[236] = 0.0;
   out_1102113424080247275[237] = 0.0;
   out_1102113424080247275[238] = 0.0;
   out_1102113424080247275[239] = 0.0;
   out_1102113424080247275[240] = 0.0;
   out_1102113424080247275[241] = 0.0;
   out_1102113424080247275[242] = 0.0;
   out_1102113424080247275[243] = 0.0;
   out_1102113424080247275[244] = 0.0;
   out_1102113424080247275[245] = 0.0;
   out_1102113424080247275[246] = 0.0;
   out_1102113424080247275[247] = 1.0;
   out_1102113424080247275[248] = 0.0;
   out_1102113424080247275[249] = 0.0;
   out_1102113424080247275[250] = 0.0;
   out_1102113424080247275[251] = 0.0;
   out_1102113424080247275[252] = 0.0;
   out_1102113424080247275[253] = 0.0;
   out_1102113424080247275[254] = 0.0;
   out_1102113424080247275[255] = 0.0;
   out_1102113424080247275[256] = 0.0;
   out_1102113424080247275[257] = 0.0;
   out_1102113424080247275[258] = 0.0;
   out_1102113424080247275[259] = 0.0;
   out_1102113424080247275[260] = 0.0;
   out_1102113424080247275[261] = 0.0;
   out_1102113424080247275[262] = 0.0;
   out_1102113424080247275[263] = 0.0;
   out_1102113424080247275[264] = 0.0;
   out_1102113424080247275[265] = 0.0;
   out_1102113424080247275[266] = 1.0;
   out_1102113424080247275[267] = 0.0;
   out_1102113424080247275[268] = 0.0;
   out_1102113424080247275[269] = 0.0;
   out_1102113424080247275[270] = 0.0;
   out_1102113424080247275[271] = 0.0;
   out_1102113424080247275[272] = 0.0;
   out_1102113424080247275[273] = 0.0;
   out_1102113424080247275[274] = 0.0;
   out_1102113424080247275[275] = 0.0;
   out_1102113424080247275[276] = 0.0;
   out_1102113424080247275[277] = 0.0;
   out_1102113424080247275[278] = 0.0;
   out_1102113424080247275[279] = 0.0;
   out_1102113424080247275[280] = 0.0;
   out_1102113424080247275[281] = 0.0;
   out_1102113424080247275[282] = 0.0;
   out_1102113424080247275[283] = 0.0;
   out_1102113424080247275[284] = 0.0;
   out_1102113424080247275[285] = 1.0;
   out_1102113424080247275[286] = 0.0;
   out_1102113424080247275[287] = 0.0;
   out_1102113424080247275[288] = 0.0;
   out_1102113424080247275[289] = 0.0;
   out_1102113424080247275[290] = 0.0;
   out_1102113424080247275[291] = 0.0;
   out_1102113424080247275[292] = 0.0;
   out_1102113424080247275[293] = 0.0;
   out_1102113424080247275[294] = 0.0;
   out_1102113424080247275[295] = 0.0;
   out_1102113424080247275[296] = 0.0;
   out_1102113424080247275[297] = 0.0;
   out_1102113424080247275[298] = 0.0;
   out_1102113424080247275[299] = 0.0;
   out_1102113424080247275[300] = 0.0;
   out_1102113424080247275[301] = 0.0;
   out_1102113424080247275[302] = 0.0;
   out_1102113424080247275[303] = 0.0;
   out_1102113424080247275[304] = 1.0;
   out_1102113424080247275[305] = 0.0;
   out_1102113424080247275[306] = 0.0;
   out_1102113424080247275[307] = 0.0;
   out_1102113424080247275[308] = 0.0;
   out_1102113424080247275[309] = 0.0;
   out_1102113424080247275[310] = 0.0;
   out_1102113424080247275[311] = 0.0;
   out_1102113424080247275[312] = 0.0;
   out_1102113424080247275[313] = 0.0;
   out_1102113424080247275[314] = 0.0;
   out_1102113424080247275[315] = 0.0;
   out_1102113424080247275[316] = 0.0;
   out_1102113424080247275[317] = 0.0;
   out_1102113424080247275[318] = 0.0;
   out_1102113424080247275[319] = 0.0;
   out_1102113424080247275[320] = 0.0;
   out_1102113424080247275[321] = 0.0;
   out_1102113424080247275[322] = 0.0;
   out_1102113424080247275[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_9095500303112350637) {
   out_9095500303112350637[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_9095500303112350637[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_9095500303112350637[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_9095500303112350637[3] = dt*state[12] + state[3];
   out_9095500303112350637[4] = dt*state[13] + state[4];
   out_9095500303112350637[5] = dt*state[14] + state[5];
   out_9095500303112350637[6] = state[6];
   out_9095500303112350637[7] = state[7];
   out_9095500303112350637[8] = state[8];
   out_9095500303112350637[9] = state[9];
   out_9095500303112350637[10] = state[10];
   out_9095500303112350637[11] = state[11];
   out_9095500303112350637[12] = state[12];
   out_9095500303112350637[13] = state[13];
   out_9095500303112350637[14] = state[14];
   out_9095500303112350637[15] = state[15];
   out_9095500303112350637[16] = state[16];
   out_9095500303112350637[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7258872404196239380) {
   out_7258872404196239380[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7258872404196239380[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7258872404196239380[2] = 0;
   out_7258872404196239380[3] = 0;
   out_7258872404196239380[4] = 0;
   out_7258872404196239380[5] = 0;
   out_7258872404196239380[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7258872404196239380[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7258872404196239380[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7258872404196239380[9] = 0;
   out_7258872404196239380[10] = 0;
   out_7258872404196239380[11] = 0;
   out_7258872404196239380[12] = 0;
   out_7258872404196239380[13] = 0;
   out_7258872404196239380[14] = 0;
   out_7258872404196239380[15] = 0;
   out_7258872404196239380[16] = 0;
   out_7258872404196239380[17] = 0;
   out_7258872404196239380[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7258872404196239380[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7258872404196239380[20] = 0;
   out_7258872404196239380[21] = 0;
   out_7258872404196239380[22] = 0;
   out_7258872404196239380[23] = 0;
   out_7258872404196239380[24] = 0;
   out_7258872404196239380[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7258872404196239380[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7258872404196239380[27] = 0;
   out_7258872404196239380[28] = 0;
   out_7258872404196239380[29] = 0;
   out_7258872404196239380[30] = 0;
   out_7258872404196239380[31] = 0;
   out_7258872404196239380[32] = 0;
   out_7258872404196239380[33] = 0;
   out_7258872404196239380[34] = 0;
   out_7258872404196239380[35] = 0;
   out_7258872404196239380[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7258872404196239380[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7258872404196239380[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7258872404196239380[39] = 0;
   out_7258872404196239380[40] = 0;
   out_7258872404196239380[41] = 0;
   out_7258872404196239380[42] = 0;
   out_7258872404196239380[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7258872404196239380[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7258872404196239380[45] = 0;
   out_7258872404196239380[46] = 0;
   out_7258872404196239380[47] = 0;
   out_7258872404196239380[48] = 0;
   out_7258872404196239380[49] = 0;
   out_7258872404196239380[50] = 0;
   out_7258872404196239380[51] = 0;
   out_7258872404196239380[52] = 0;
   out_7258872404196239380[53] = 0;
   out_7258872404196239380[54] = 0;
   out_7258872404196239380[55] = 0;
   out_7258872404196239380[56] = 0;
   out_7258872404196239380[57] = 1;
   out_7258872404196239380[58] = 0;
   out_7258872404196239380[59] = 0;
   out_7258872404196239380[60] = 0;
   out_7258872404196239380[61] = 0;
   out_7258872404196239380[62] = 0;
   out_7258872404196239380[63] = 0;
   out_7258872404196239380[64] = 0;
   out_7258872404196239380[65] = 0;
   out_7258872404196239380[66] = dt;
   out_7258872404196239380[67] = 0;
   out_7258872404196239380[68] = 0;
   out_7258872404196239380[69] = 0;
   out_7258872404196239380[70] = 0;
   out_7258872404196239380[71] = 0;
   out_7258872404196239380[72] = 0;
   out_7258872404196239380[73] = 0;
   out_7258872404196239380[74] = 0;
   out_7258872404196239380[75] = 0;
   out_7258872404196239380[76] = 1;
   out_7258872404196239380[77] = 0;
   out_7258872404196239380[78] = 0;
   out_7258872404196239380[79] = 0;
   out_7258872404196239380[80] = 0;
   out_7258872404196239380[81] = 0;
   out_7258872404196239380[82] = 0;
   out_7258872404196239380[83] = 0;
   out_7258872404196239380[84] = 0;
   out_7258872404196239380[85] = dt;
   out_7258872404196239380[86] = 0;
   out_7258872404196239380[87] = 0;
   out_7258872404196239380[88] = 0;
   out_7258872404196239380[89] = 0;
   out_7258872404196239380[90] = 0;
   out_7258872404196239380[91] = 0;
   out_7258872404196239380[92] = 0;
   out_7258872404196239380[93] = 0;
   out_7258872404196239380[94] = 0;
   out_7258872404196239380[95] = 1;
   out_7258872404196239380[96] = 0;
   out_7258872404196239380[97] = 0;
   out_7258872404196239380[98] = 0;
   out_7258872404196239380[99] = 0;
   out_7258872404196239380[100] = 0;
   out_7258872404196239380[101] = 0;
   out_7258872404196239380[102] = 0;
   out_7258872404196239380[103] = 0;
   out_7258872404196239380[104] = dt;
   out_7258872404196239380[105] = 0;
   out_7258872404196239380[106] = 0;
   out_7258872404196239380[107] = 0;
   out_7258872404196239380[108] = 0;
   out_7258872404196239380[109] = 0;
   out_7258872404196239380[110] = 0;
   out_7258872404196239380[111] = 0;
   out_7258872404196239380[112] = 0;
   out_7258872404196239380[113] = 0;
   out_7258872404196239380[114] = 1;
   out_7258872404196239380[115] = 0;
   out_7258872404196239380[116] = 0;
   out_7258872404196239380[117] = 0;
   out_7258872404196239380[118] = 0;
   out_7258872404196239380[119] = 0;
   out_7258872404196239380[120] = 0;
   out_7258872404196239380[121] = 0;
   out_7258872404196239380[122] = 0;
   out_7258872404196239380[123] = 0;
   out_7258872404196239380[124] = 0;
   out_7258872404196239380[125] = 0;
   out_7258872404196239380[126] = 0;
   out_7258872404196239380[127] = 0;
   out_7258872404196239380[128] = 0;
   out_7258872404196239380[129] = 0;
   out_7258872404196239380[130] = 0;
   out_7258872404196239380[131] = 0;
   out_7258872404196239380[132] = 0;
   out_7258872404196239380[133] = 1;
   out_7258872404196239380[134] = 0;
   out_7258872404196239380[135] = 0;
   out_7258872404196239380[136] = 0;
   out_7258872404196239380[137] = 0;
   out_7258872404196239380[138] = 0;
   out_7258872404196239380[139] = 0;
   out_7258872404196239380[140] = 0;
   out_7258872404196239380[141] = 0;
   out_7258872404196239380[142] = 0;
   out_7258872404196239380[143] = 0;
   out_7258872404196239380[144] = 0;
   out_7258872404196239380[145] = 0;
   out_7258872404196239380[146] = 0;
   out_7258872404196239380[147] = 0;
   out_7258872404196239380[148] = 0;
   out_7258872404196239380[149] = 0;
   out_7258872404196239380[150] = 0;
   out_7258872404196239380[151] = 0;
   out_7258872404196239380[152] = 1;
   out_7258872404196239380[153] = 0;
   out_7258872404196239380[154] = 0;
   out_7258872404196239380[155] = 0;
   out_7258872404196239380[156] = 0;
   out_7258872404196239380[157] = 0;
   out_7258872404196239380[158] = 0;
   out_7258872404196239380[159] = 0;
   out_7258872404196239380[160] = 0;
   out_7258872404196239380[161] = 0;
   out_7258872404196239380[162] = 0;
   out_7258872404196239380[163] = 0;
   out_7258872404196239380[164] = 0;
   out_7258872404196239380[165] = 0;
   out_7258872404196239380[166] = 0;
   out_7258872404196239380[167] = 0;
   out_7258872404196239380[168] = 0;
   out_7258872404196239380[169] = 0;
   out_7258872404196239380[170] = 0;
   out_7258872404196239380[171] = 1;
   out_7258872404196239380[172] = 0;
   out_7258872404196239380[173] = 0;
   out_7258872404196239380[174] = 0;
   out_7258872404196239380[175] = 0;
   out_7258872404196239380[176] = 0;
   out_7258872404196239380[177] = 0;
   out_7258872404196239380[178] = 0;
   out_7258872404196239380[179] = 0;
   out_7258872404196239380[180] = 0;
   out_7258872404196239380[181] = 0;
   out_7258872404196239380[182] = 0;
   out_7258872404196239380[183] = 0;
   out_7258872404196239380[184] = 0;
   out_7258872404196239380[185] = 0;
   out_7258872404196239380[186] = 0;
   out_7258872404196239380[187] = 0;
   out_7258872404196239380[188] = 0;
   out_7258872404196239380[189] = 0;
   out_7258872404196239380[190] = 1;
   out_7258872404196239380[191] = 0;
   out_7258872404196239380[192] = 0;
   out_7258872404196239380[193] = 0;
   out_7258872404196239380[194] = 0;
   out_7258872404196239380[195] = 0;
   out_7258872404196239380[196] = 0;
   out_7258872404196239380[197] = 0;
   out_7258872404196239380[198] = 0;
   out_7258872404196239380[199] = 0;
   out_7258872404196239380[200] = 0;
   out_7258872404196239380[201] = 0;
   out_7258872404196239380[202] = 0;
   out_7258872404196239380[203] = 0;
   out_7258872404196239380[204] = 0;
   out_7258872404196239380[205] = 0;
   out_7258872404196239380[206] = 0;
   out_7258872404196239380[207] = 0;
   out_7258872404196239380[208] = 0;
   out_7258872404196239380[209] = 1;
   out_7258872404196239380[210] = 0;
   out_7258872404196239380[211] = 0;
   out_7258872404196239380[212] = 0;
   out_7258872404196239380[213] = 0;
   out_7258872404196239380[214] = 0;
   out_7258872404196239380[215] = 0;
   out_7258872404196239380[216] = 0;
   out_7258872404196239380[217] = 0;
   out_7258872404196239380[218] = 0;
   out_7258872404196239380[219] = 0;
   out_7258872404196239380[220] = 0;
   out_7258872404196239380[221] = 0;
   out_7258872404196239380[222] = 0;
   out_7258872404196239380[223] = 0;
   out_7258872404196239380[224] = 0;
   out_7258872404196239380[225] = 0;
   out_7258872404196239380[226] = 0;
   out_7258872404196239380[227] = 0;
   out_7258872404196239380[228] = 1;
   out_7258872404196239380[229] = 0;
   out_7258872404196239380[230] = 0;
   out_7258872404196239380[231] = 0;
   out_7258872404196239380[232] = 0;
   out_7258872404196239380[233] = 0;
   out_7258872404196239380[234] = 0;
   out_7258872404196239380[235] = 0;
   out_7258872404196239380[236] = 0;
   out_7258872404196239380[237] = 0;
   out_7258872404196239380[238] = 0;
   out_7258872404196239380[239] = 0;
   out_7258872404196239380[240] = 0;
   out_7258872404196239380[241] = 0;
   out_7258872404196239380[242] = 0;
   out_7258872404196239380[243] = 0;
   out_7258872404196239380[244] = 0;
   out_7258872404196239380[245] = 0;
   out_7258872404196239380[246] = 0;
   out_7258872404196239380[247] = 1;
   out_7258872404196239380[248] = 0;
   out_7258872404196239380[249] = 0;
   out_7258872404196239380[250] = 0;
   out_7258872404196239380[251] = 0;
   out_7258872404196239380[252] = 0;
   out_7258872404196239380[253] = 0;
   out_7258872404196239380[254] = 0;
   out_7258872404196239380[255] = 0;
   out_7258872404196239380[256] = 0;
   out_7258872404196239380[257] = 0;
   out_7258872404196239380[258] = 0;
   out_7258872404196239380[259] = 0;
   out_7258872404196239380[260] = 0;
   out_7258872404196239380[261] = 0;
   out_7258872404196239380[262] = 0;
   out_7258872404196239380[263] = 0;
   out_7258872404196239380[264] = 0;
   out_7258872404196239380[265] = 0;
   out_7258872404196239380[266] = 1;
   out_7258872404196239380[267] = 0;
   out_7258872404196239380[268] = 0;
   out_7258872404196239380[269] = 0;
   out_7258872404196239380[270] = 0;
   out_7258872404196239380[271] = 0;
   out_7258872404196239380[272] = 0;
   out_7258872404196239380[273] = 0;
   out_7258872404196239380[274] = 0;
   out_7258872404196239380[275] = 0;
   out_7258872404196239380[276] = 0;
   out_7258872404196239380[277] = 0;
   out_7258872404196239380[278] = 0;
   out_7258872404196239380[279] = 0;
   out_7258872404196239380[280] = 0;
   out_7258872404196239380[281] = 0;
   out_7258872404196239380[282] = 0;
   out_7258872404196239380[283] = 0;
   out_7258872404196239380[284] = 0;
   out_7258872404196239380[285] = 1;
   out_7258872404196239380[286] = 0;
   out_7258872404196239380[287] = 0;
   out_7258872404196239380[288] = 0;
   out_7258872404196239380[289] = 0;
   out_7258872404196239380[290] = 0;
   out_7258872404196239380[291] = 0;
   out_7258872404196239380[292] = 0;
   out_7258872404196239380[293] = 0;
   out_7258872404196239380[294] = 0;
   out_7258872404196239380[295] = 0;
   out_7258872404196239380[296] = 0;
   out_7258872404196239380[297] = 0;
   out_7258872404196239380[298] = 0;
   out_7258872404196239380[299] = 0;
   out_7258872404196239380[300] = 0;
   out_7258872404196239380[301] = 0;
   out_7258872404196239380[302] = 0;
   out_7258872404196239380[303] = 0;
   out_7258872404196239380[304] = 1;
   out_7258872404196239380[305] = 0;
   out_7258872404196239380[306] = 0;
   out_7258872404196239380[307] = 0;
   out_7258872404196239380[308] = 0;
   out_7258872404196239380[309] = 0;
   out_7258872404196239380[310] = 0;
   out_7258872404196239380[311] = 0;
   out_7258872404196239380[312] = 0;
   out_7258872404196239380[313] = 0;
   out_7258872404196239380[314] = 0;
   out_7258872404196239380[315] = 0;
   out_7258872404196239380[316] = 0;
   out_7258872404196239380[317] = 0;
   out_7258872404196239380[318] = 0;
   out_7258872404196239380[319] = 0;
   out_7258872404196239380[320] = 0;
   out_7258872404196239380[321] = 0;
   out_7258872404196239380[322] = 0;
   out_7258872404196239380[323] = 1;
}
void h_4(double *state, double *unused, double *out_5030416025014026213) {
   out_5030416025014026213[0] = state[6] + state[9];
   out_5030416025014026213[1] = state[7] + state[10];
   out_5030416025014026213[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1856274426134959882) {
   out_1856274426134959882[0] = 0;
   out_1856274426134959882[1] = 0;
   out_1856274426134959882[2] = 0;
   out_1856274426134959882[3] = 0;
   out_1856274426134959882[4] = 0;
   out_1856274426134959882[5] = 0;
   out_1856274426134959882[6] = 1;
   out_1856274426134959882[7] = 0;
   out_1856274426134959882[8] = 0;
   out_1856274426134959882[9] = 1;
   out_1856274426134959882[10] = 0;
   out_1856274426134959882[11] = 0;
   out_1856274426134959882[12] = 0;
   out_1856274426134959882[13] = 0;
   out_1856274426134959882[14] = 0;
   out_1856274426134959882[15] = 0;
   out_1856274426134959882[16] = 0;
   out_1856274426134959882[17] = 0;
   out_1856274426134959882[18] = 0;
   out_1856274426134959882[19] = 0;
   out_1856274426134959882[20] = 0;
   out_1856274426134959882[21] = 0;
   out_1856274426134959882[22] = 0;
   out_1856274426134959882[23] = 0;
   out_1856274426134959882[24] = 0;
   out_1856274426134959882[25] = 1;
   out_1856274426134959882[26] = 0;
   out_1856274426134959882[27] = 0;
   out_1856274426134959882[28] = 1;
   out_1856274426134959882[29] = 0;
   out_1856274426134959882[30] = 0;
   out_1856274426134959882[31] = 0;
   out_1856274426134959882[32] = 0;
   out_1856274426134959882[33] = 0;
   out_1856274426134959882[34] = 0;
   out_1856274426134959882[35] = 0;
   out_1856274426134959882[36] = 0;
   out_1856274426134959882[37] = 0;
   out_1856274426134959882[38] = 0;
   out_1856274426134959882[39] = 0;
   out_1856274426134959882[40] = 0;
   out_1856274426134959882[41] = 0;
   out_1856274426134959882[42] = 0;
   out_1856274426134959882[43] = 0;
   out_1856274426134959882[44] = 1;
   out_1856274426134959882[45] = 0;
   out_1856274426134959882[46] = 0;
   out_1856274426134959882[47] = 1;
   out_1856274426134959882[48] = 0;
   out_1856274426134959882[49] = 0;
   out_1856274426134959882[50] = 0;
   out_1856274426134959882[51] = 0;
   out_1856274426134959882[52] = 0;
   out_1856274426134959882[53] = 0;
}
void h_10(double *state, double *unused, double *out_768070111558259754) {
   out_768070111558259754[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_768070111558259754[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_768070111558259754[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_995504346869590219) {
   out_995504346869590219[0] = 0;
   out_995504346869590219[1] = 9.8100000000000005*cos(state[1]);
   out_995504346869590219[2] = 0;
   out_995504346869590219[3] = 0;
   out_995504346869590219[4] = -state[8];
   out_995504346869590219[5] = state[7];
   out_995504346869590219[6] = 0;
   out_995504346869590219[7] = state[5];
   out_995504346869590219[8] = -state[4];
   out_995504346869590219[9] = 0;
   out_995504346869590219[10] = 0;
   out_995504346869590219[11] = 0;
   out_995504346869590219[12] = 1;
   out_995504346869590219[13] = 0;
   out_995504346869590219[14] = 0;
   out_995504346869590219[15] = 1;
   out_995504346869590219[16] = 0;
   out_995504346869590219[17] = 0;
   out_995504346869590219[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_995504346869590219[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_995504346869590219[20] = 0;
   out_995504346869590219[21] = state[8];
   out_995504346869590219[22] = 0;
   out_995504346869590219[23] = -state[6];
   out_995504346869590219[24] = -state[5];
   out_995504346869590219[25] = 0;
   out_995504346869590219[26] = state[3];
   out_995504346869590219[27] = 0;
   out_995504346869590219[28] = 0;
   out_995504346869590219[29] = 0;
   out_995504346869590219[30] = 0;
   out_995504346869590219[31] = 1;
   out_995504346869590219[32] = 0;
   out_995504346869590219[33] = 0;
   out_995504346869590219[34] = 1;
   out_995504346869590219[35] = 0;
   out_995504346869590219[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_995504346869590219[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_995504346869590219[38] = 0;
   out_995504346869590219[39] = -state[7];
   out_995504346869590219[40] = state[6];
   out_995504346869590219[41] = 0;
   out_995504346869590219[42] = state[4];
   out_995504346869590219[43] = -state[3];
   out_995504346869590219[44] = 0;
   out_995504346869590219[45] = 0;
   out_995504346869590219[46] = 0;
   out_995504346869590219[47] = 0;
   out_995504346869590219[48] = 0;
   out_995504346869590219[49] = 0;
   out_995504346869590219[50] = 1;
   out_995504346869590219[51] = 0;
   out_995504346869590219[52] = 0;
   out_995504346869590219[53] = 1;
}
void h_13(double *state, double *unused, double *out_1382076946436869049) {
   out_1382076946436869049[0] = state[3];
   out_1382076946436869049[1] = state[4];
   out_1382076946436869049[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8979838439257890805) {
   out_8979838439257890805[0] = 0;
   out_8979838439257890805[1] = 0;
   out_8979838439257890805[2] = 0;
   out_8979838439257890805[3] = 1;
   out_8979838439257890805[4] = 0;
   out_8979838439257890805[5] = 0;
   out_8979838439257890805[6] = 0;
   out_8979838439257890805[7] = 0;
   out_8979838439257890805[8] = 0;
   out_8979838439257890805[9] = 0;
   out_8979838439257890805[10] = 0;
   out_8979838439257890805[11] = 0;
   out_8979838439257890805[12] = 0;
   out_8979838439257890805[13] = 0;
   out_8979838439257890805[14] = 0;
   out_8979838439257890805[15] = 0;
   out_8979838439257890805[16] = 0;
   out_8979838439257890805[17] = 0;
   out_8979838439257890805[18] = 0;
   out_8979838439257890805[19] = 0;
   out_8979838439257890805[20] = 0;
   out_8979838439257890805[21] = 0;
   out_8979838439257890805[22] = 1;
   out_8979838439257890805[23] = 0;
   out_8979838439257890805[24] = 0;
   out_8979838439257890805[25] = 0;
   out_8979838439257890805[26] = 0;
   out_8979838439257890805[27] = 0;
   out_8979838439257890805[28] = 0;
   out_8979838439257890805[29] = 0;
   out_8979838439257890805[30] = 0;
   out_8979838439257890805[31] = 0;
   out_8979838439257890805[32] = 0;
   out_8979838439257890805[33] = 0;
   out_8979838439257890805[34] = 0;
   out_8979838439257890805[35] = 0;
   out_8979838439257890805[36] = 0;
   out_8979838439257890805[37] = 0;
   out_8979838439257890805[38] = 0;
   out_8979838439257890805[39] = 0;
   out_8979838439257890805[40] = 0;
   out_8979838439257890805[41] = 1;
   out_8979838439257890805[42] = 0;
   out_8979838439257890805[43] = 0;
   out_8979838439257890805[44] = 0;
   out_8979838439257890805[45] = 0;
   out_8979838439257890805[46] = 0;
   out_8979838439257890805[47] = 0;
   out_8979838439257890805[48] = 0;
   out_8979838439257890805[49] = 0;
   out_8979838439257890805[50] = 0;
   out_8979838439257890805[51] = 0;
   out_8979838439257890805[52] = 0;
   out_8979838439257890805[53] = 0;
}
void h_14(double *state, double *unused, double *out_9183257819797651244) {
   out_9183257819797651244[0] = state[6];
   out_9183257819797651244[1] = state[7];
   out_9183257819797651244[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5819515282474444411) {
   out_5819515282474444411[0] = 0;
   out_5819515282474444411[1] = 0;
   out_5819515282474444411[2] = 0;
   out_5819515282474444411[3] = 0;
   out_5819515282474444411[4] = 0;
   out_5819515282474444411[5] = 0;
   out_5819515282474444411[6] = 1;
   out_5819515282474444411[7] = 0;
   out_5819515282474444411[8] = 0;
   out_5819515282474444411[9] = 0;
   out_5819515282474444411[10] = 0;
   out_5819515282474444411[11] = 0;
   out_5819515282474444411[12] = 0;
   out_5819515282474444411[13] = 0;
   out_5819515282474444411[14] = 0;
   out_5819515282474444411[15] = 0;
   out_5819515282474444411[16] = 0;
   out_5819515282474444411[17] = 0;
   out_5819515282474444411[18] = 0;
   out_5819515282474444411[19] = 0;
   out_5819515282474444411[20] = 0;
   out_5819515282474444411[21] = 0;
   out_5819515282474444411[22] = 0;
   out_5819515282474444411[23] = 0;
   out_5819515282474444411[24] = 0;
   out_5819515282474444411[25] = 1;
   out_5819515282474444411[26] = 0;
   out_5819515282474444411[27] = 0;
   out_5819515282474444411[28] = 0;
   out_5819515282474444411[29] = 0;
   out_5819515282474444411[30] = 0;
   out_5819515282474444411[31] = 0;
   out_5819515282474444411[32] = 0;
   out_5819515282474444411[33] = 0;
   out_5819515282474444411[34] = 0;
   out_5819515282474444411[35] = 0;
   out_5819515282474444411[36] = 0;
   out_5819515282474444411[37] = 0;
   out_5819515282474444411[38] = 0;
   out_5819515282474444411[39] = 0;
   out_5819515282474444411[40] = 0;
   out_5819515282474444411[41] = 0;
   out_5819515282474444411[42] = 0;
   out_5819515282474444411[43] = 0;
   out_5819515282474444411[44] = 1;
   out_5819515282474444411[45] = 0;
   out_5819515282474444411[46] = 0;
   out_5819515282474444411[47] = 0;
   out_5819515282474444411[48] = 0;
   out_5819515282474444411[49] = 0;
   out_5819515282474444411[50] = 0;
   out_5819515282474444411[51] = 0;
   out_5819515282474444411[52] = 0;
   out_5819515282474444411[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6751738105388663101) {
  err_fun(nom_x, delta_x, out_6751738105388663101);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1387395741313330950) {
  inv_err_fun(nom_x, true_x, out_1387395741313330950);
}
void pose_H_mod_fun(double *state, double *out_1102113424080247275) {
  H_mod_fun(state, out_1102113424080247275);
}
void pose_f_fun(double *state, double dt, double *out_9095500303112350637) {
  f_fun(state,  dt, out_9095500303112350637);
}
void pose_F_fun(double *state, double dt, double *out_7258872404196239380) {
  F_fun(state,  dt, out_7258872404196239380);
}
void pose_h_4(double *state, double *unused, double *out_5030416025014026213) {
  h_4(state, unused, out_5030416025014026213);
}
void pose_H_4(double *state, double *unused, double *out_1856274426134959882) {
  H_4(state, unused, out_1856274426134959882);
}
void pose_h_10(double *state, double *unused, double *out_768070111558259754) {
  h_10(state, unused, out_768070111558259754);
}
void pose_H_10(double *state, double *unused, double *out_995504346869590219) {
  H_10(state, unused, out_995504346869590219);
}
void pose_h_13(double *state, double *unused, double *out_1382076946436869049) {
  h_13(state, unused, out_1382076946436869049);
}
void pose_H_13(double *state, double *unused, double *out_8979838439257890805) {
  H_13(state, unused, out_8979838439257890805);
}
void pose_h_14(double *state, double *unused, double *out_9183257819797651244) {
  h_14(state, unused, out_9183257819797651244);
}
void pose_H_14(double *state, double *unused, double *out_5819515282474444411) {
  H_14(state, unused, out_5819515282474444411);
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
