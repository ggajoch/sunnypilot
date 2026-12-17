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
void err_fun(double *nom_x, double *delta_x, double *out_5306988874939545175) {
   out_5306988874939545175[0] = delta_x[0] + nom_x[0];
   out_5306988874939545175[1] = delta_x[1] + nom_x[1];
   out_5306988874939545175[2] = delta_x[2] + nom_x[2];
   out_5306988874939545175[3] = delta_x[3] + nom_x[3];
   out_5306988874939545175[4] = delta_x[4] + nom_x[4];
   out_5306988874939545175[5] = delta_x[5] + nom_x[5];
   out_5306988874939545175[6] = delta_x[6] + nom_x[6];
   out_5306988874939545175[7] = delta_x[7] + nom_x[7];
   out_5306988874939545175[8] = delta_x[8] + nom_x[8];
   out_5306988874939545175[9] = delta_x[9] + nom_x[9];
   out_5306988874939545175[10] = delta_x[10] + nom_x[10];
   out_5306988874939545175[11] = delta_x[11] + nom_x[11];
   out_5306988874939545175[12] = delta_x[12] + nom_x[12];
   out_5306988874939545175[13] = delta_x[13] + nom_x[13];
   out_5306988874939545175[14] = delta_x[14] + nom_x[14];
   out_5306988874939545175[15] = delta_x[15] + nom_x[15];
   out_5306988874939545175[16] = delta_x[16] + nom_x[16];
   out_5306988874939545175[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_518578008553507047) {
   out_518578008553507047[0] = -nom_x[0] + true_x[0];
   out_518578008553507047[1] = -nom_x[1] + true_x[1];
   out_518578008553507047[2] = -nom_x[2] + true_x[2];
   out_518578008553507047[3] = -nom_x[3] + true_x[3];
   out_518578008553507047[4] = -nom_x[4] + true_x[4];
   out_518578008553507047[5] = -nom_x[5] + true_x[5];
   out_518578008553507047[6] = -nom_x[6] + true_x[6];
   out_518578008553507047[7] = -nom_x[7] + true_x[7];
   out_518578008553507047[8] = -nom_x[8] + true_x[8];
   out_518578008553507047[9] = -nom_x[9] + true_x[9];
   out_518578008553507047[10] = -nom_x[10] + true_x[10];
   out_518578008553507047[11] = -nom_x[11] + true_x[11];
   out_518578008553507047[12] = -nom_x[12] + true_x[12];
   out_518578008553507047[13] = -nom_x[13] + true_x[13];
   out_518578008553507047[14] = -nom_x[14] + true_x[14];
   out_518578008553507047[15] = -nom_x[15] + true_x[15];
   out_518578008553507047[16] = -nom_x[16] + true_x[16];
   out_518578008553507047[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3953119788749238013) {
   out_3953119788749238013[0] = 1.0;
   out_3953119788749238013[1] = 0.0;
   out_3953119788749238013[2] = 0.0;
   out_3953119788749238013[3] = 0.0;
   out_3953119788749238013[4] = 0.0;
   out_3953119788749238013[5] = 0.0;
   out_3953119788749238013[6] = 0.0;
   out_3953119788749238013[7] = 0.0;
   out_3953119788749238013[8] = 0.0;
   out_3953119788749238013[9] = 0.0;
   out_3953119788749238013[10] = 0.0;
   out_3953119788749238013[11] = 0.0;
   out_3953119788749238013[12] = 0.0;
   out_3953119788749238013[13] = 0.0;
   out_3953119788749238013[14] = 0.0;
   out_3953119788749238013[15] = 0.0;
   out_3953119788749238013[16] = 0.0;
   out_3953119788749238013[17] = 0.0;
   out_3953119788749238013[18] = 0.0;
   out_3953119788749238013[19] = 1.0;
   out_3953119788749238013[20] = 0.0;
   out_3953119788749238013[21] = 0.0;
   out_3953119788749238013[22] = 0.0;
   out_3953119788749238013[23] = 0.0;
   out_3953119788749238013[24] = 0.0;
   out_3953119788749238013[25] = 0.0;
   out_3953119788749238013[26] = 0.0;
   out_3953119788749238013[27] = 0.0;
   out_3953119788749238013[28] = 0.0;
   out_3953119788749238013[29] = 0.0;
   out_3953119788749238013[30] = 0.0;
   out_3953119788749238013[31] = 0.0;
   out_3953119788749238013[32] = 0.0;
   out_3953119788749238013[33] = 0.0;
   out_3953119788749238013[34] = 0.0;
   out_3953119788749238013[35] = 0.0;
   out_3953119788749238013[36] = 0.0;
   out_3953119788749238013[37] = 0.0;
   out_3953119788749238013[38] = 1.0;
   out_3953119788749238013[39] = 0.0;
   out_3953119788749238013[40] = 0.0;
   out_3953119788749238013[41] = 0.0;
   out_3953119788749238013[42] = 0.0;
   out_3953119788749238013[43] = 0.0;
   out_3953119788749238013[44] = 0.0;
   out_3953119788749238013[45] = 0.0;
   out_3953119788749238013[46] = 0.0;
   out_3953119788749238013[47] = 0.0;
   out_3953119788749238013[48] = 0.0;
   out_3953119788749238013[49] = 0.0;
   out_3953119788749238013[50] = 0.0;
   out_3953119788749238013[51] = 0.0;
   out_3953119788749238013[52] = 0.0;
   out_3953119788749238013[53] = 0.0;
   out_3953119788749238013[54] = 0.0;
   out_3953119788749238013[55] = 0.0;
   out_3953119788749238013[56] = 0.0;
   out_3953119788749238013[57] = 1.0;
   out_3953119788749238013[58] = 0.0;
   out_3953119788749238013[59] = 0.0;
   out_3953119788749238013[60] = 0.0;
   out_3953119788749238013[61] = 0.0;
   out_3953119788749238013[62] = 0.0;
   out_3953119788749238013[63] = 0.0;
   out_3953119788749238013[64] = 0.0;
   out_3953119788749238013[65] = 0.0;
   out_3953119788749238013[66] = 0.0;
   out_3953119788749238013[67] = 0.0;
   out_3953119788749238013[68] = 0.0;
   out_3953119788749238013[69] = 0.0;
   out_3953119788749238013[70] = 0.0;
   out_3953119788749238013[71] = 0.0;
   out_3953119788749238013[72] = 0.0;
   out_3953119788749238013[73] = 0.0;
   out_3953119788749238013[74] = 0.0;
   out_3953119788749238013[75] = 0.0;
   out_3953119788749238013[76] = 1.0;
   out_3953119788749238013[77] = 0.0;
   out_3953119788749238013[78] = 0.0;
   out_3953119788749238013[79] = 0.0;
   out_3953119788749238013[80] = 0.0;
   out_3953119788749238013[81] = 0.0;
   out_3953119788749238013[82] = 0.0;
   out_3953119788749238013[83] = 0.0;
   out_3953119788749238013[84] = 0.0;
   out_3953119788749238013[85] = 0.0;
   out_3953119788749238013[86] = 0.0;
   out_3953119788749238013[87] = 0.0;
   out_3953119788749238013[88] = 0.0;
   out_3953119788749238013[89] = 0.0;
   out_3953119788749238013[90] = 0.0;
   out_3953119788749238013[91] = 0.0;
   out_3953119788749238013[92] = 0.0;
   out_3953119788749238013[93] = 0.0;
   out_3953119788749238013[94] = 0.0;
   out_3953119788749238013[95] = 1.0;
   out_3953119788749238013[96] = 0.0;
   out_3953119788749238013[97] = 0.0;
   out_3953119788749238013[98] = 0.0;
   out_3953119788749238013[99] = 0.0;
   out_3953119788749238013[100] = 0.0;
   out_3953119788749238013[101] = 0.0;
   out_3953119788749238013[102] = 0.0;
   out_3953119788749238013[103] = 0.0;
   out_3953119788749238013[104] = 0.0;
   out_3953119788749238013[105] = 0.0;
   out_3953119788749238013[106] = 0.0;
   out_3953119788749238013[107] = 0.0;
   out_3953119788749238013[108] = 0.0;
   out_3953119788749238013[109] = 0.0;
   out_3953119788749238013[110] = 0.0;
   out_3953119788749238013[111] = 0.0;
   out_3953119788749238013[112] = 0.0;
   out_3953119788749238013[113] = 0.0;
   out_3953119788749238013[114] = 1.0;
   out_3953119788749238013[115] = 0.0;
   out_3953119788749238013[116] = 0.0;
   out_3953119788749238013[117] = 0.0;
   out_3953119788749238013[118] = 0.0;
   out_3953119788749238013[119] = 0.0;
   out_3953119788749238013[120] = 0.0;
   out_3953119788749238013[121] = 0.0;
   out_3953119788749238013[122] = 0.0;
   out_3953119788749238013[123] = 0.0;
   out_3953119788749238013[124] = 0.0;
   out_3953119788749238013[125] = 0.0;
   out_3953119788749238013[126] = 0.0;
   out_3953119788749238013[127] = 0.0;
   out_3953119788749238013[128] = 0.0;
   out_3953119788749238013[129] = 0.0;
   out_3953119788749238013[130] = 0.0;
   out_3953119788749238013[131] = 0.0;
   out_3953119788749238013[132] = 0.0;
   out_3953119788749238013[133] = 1.0;
   out_3953119788749238013[134] = 0.0;
   out_3953119788749238013[135] = 0.0;
   out_3953119788749238013[136] = 0.0;
   out_3953119788749238013[137] = 0.0;
   out_3953119788749238013[138] = 0.0;
   out_3953119788749238013[139] = 0.0;
   out_3953119788749238013[140] = 0.0;
   out_3953119788749238013[141] = 0.0;
   out_3953119788749238013[142] = 0.0;
   out_3953119788749238013[143] = 0.0;
   out_3953119788749238013[144] = 0.0;
   out_3953119788749238013[145] = 0.0;
   out_3953119788749238013[146] = 0.0;
   out_3953119788749238013[147] = 0.0;
   out_3953119788749238013[148] = 0.0;
   out_3953119788749238013[149] = 0.0;
   out_3953119788749238013[150] = 0.0;
   out_3953119788749238013[151] = 0.0;
   out_3953119788749238013[152] = 1.0;
   out_3953119788749238013[153] = 0.0;
   out_3953119788749238013[154] = 0.0;
   out_3953119788749238013[155] = 0.0;
   out_3953119788749238013[156] = 0.0;
   out_3953119788749238013[157] = 0.0;
   out_3953119788749238013[158] = 0.0;
   out_3953119788749238013[159] = 0.0;
   out_3953119788749238013[160] = 0.0;
   out_3953119788749238013[161] = 0.0;
   out_3953119788749238013[162] = 0.0;
   out_3953119788749238013[163] = 0.0;
   out_3953119788749238013[164] = 0.0;
   out_3953119788749238013[165] = 0.0;
   out_3953119788749238013[166] = 0.0;
   out_3953119788749238013[167] = 0.0;
   out_3953119788749238013[168] = 0.0;
   out_3953119788749238013[169] = 0.0;
   out_3953119788749238013[170] = 0.0;
   out_3953119788749238013[171] = 1.0;
   out_3953119788749238013[172] = 0.0;
   out_3953119788749238013[173] = 0.0;
   out_3953119788749238013[174] = 0.0;
   out_3953119788749238013[175] = 0.0;
   out_3953119788749238013[176] = 0.0;
   out_3953119788749238013[177] = 0.0;
   out_3953119788749238013[178] = 0.0;
   out_3953119788749238013[179] = 0.0;
   out_3953119788749238013[180] = 0.0;
   out_3953119788749238013[181] = 0.0;
   out_3953119788749238013[182] = 0.0;
   out_3953119788749238013[183] = 0.0;
   out_3953119788749238013[184] = 0.0;
   out_3953119788749238013[185] = 0.0;
   out_3953119788749238013[186] = 0.0;
   out_3953119788749238013[187] = 0.0;
   out_3953119788749238013[188] = 0.0;
   out_3953119788749238013[189] = 0.0;
   out_3953119788749238013[190] = 1.0;
   out_3953119788749238013[191] = 0.0;
   out_3953119788749238013[192] = 0.0;
   out_3953119788749238013[193] = 0.0;
   out_3953119788749238013[194] = 0.0;
   out_3953119788749238013[195] = 0.0;
   out_3953119788749238013[196] = 0.0;
   out_3953119788749238013[197] = 0.0;
   out_3953119788749238013[198] = 0.0;
   out_3953119788749238013[199] = 0.0;
   out_3953119788749238013[200] = 0.0;
   out_3953119788749238013[201] = 0.0;
   out_3953119788749238013[202] = 0.0;
   out_3953119788749238013[203] = 0.0;
   out_3953119788749238013[204] = 0.0;
   out_3953119788749238013[205] = 0.0;
   out_3953119788749238013[206] = 0.0;
   out_3953119788749238013[207] = 0.0;
   out_3953119788749238013[208] = 0.0;
   out_3953119788749238013[209] = 1.0;
   out_3953119788749238013[210] = 0.0;
   out_3953119788749238013[211] = 0.0;
   out_3953119788749238013[212] = 0.0;
   out_3953119788749238013[213] = 0.0;
   out_3953119788749238013[214] = 0.0;
   out_3953119788749238013[215] = 0.0;
   out_3953119788749238013[216] = 0.0;
   out_3953119788749238013[217] = 0.0;
   out_3953119788749238013[218] = 0.0;
   out_3953119788749238013[219] = 0.0;
   out_3953119788749238013[220] = 0.0;
   out_3953119788749238013[221] = 0.0;
   out_3953119788749238013[222] = 0.0;
   out_3953119788749238013[223] = 0.0;
   out_3953119788749238013[224] = 0.0;
   out_3953119788749238013[225] = 0.0;
   out_3953119788749238013[226] = 0.0;
   out_3953119788749238013[227] = 0.0;
   out_3953119788749238013[228] = 1.0;
   out_3953119788749238013[229] = 0.0;
   out_3953119788749238013[230] = 0.0;
   out_3953119788749238013[231] = 0.0;
   out_3953119788749238013[232] = 0.0;
   out_3953119788749238013[233] = 0.0;
   out_3953119788749238013[234] = 0.0;
   out_3953119788749238013[235] = 0.0;
   out_3953119788749238013[236] = 0.0;
   out_3953119788749238013[237] = 0.0;
   out_3953119788749238013[238] = 0.0;
   out_3953119788749238013[239] = 0.0;
   out_3953119788749238013[240] = 0.0;
   out_3953119788749238013[241] = 0.0;
   out_3953119788749238013[242] = 0.0;
   out_3953119788749238013[243] = 0.0;
   out_3953119788749238013[244] = 0.0;
   out_3953119788749238013[245] = 0.0;
   out_3953119788749238013[246] = 0.0;
   out_3953119788749238013[247] = 1.0;
   out_3953119788749238013[248] = 0.0;
   out_3953119788749238013[249] = 0.0;
   out_3953119788749238013[250] = 0.0;
   out_3953119788749238013[251] = 0.0;
   out_3953119788749238013[252] = 0.0;
   out_3953119788749238013[253] = 0.0;
   out_3953119788749238013[254] = 0.0;
   out_3953119788749238013[255] = 0.0;
   out_3953119788749238013[256] = 0.0;
   out_3953119788749238013[257] = 0.0;
   out_3953119788749238013[258] = 0.0;
   out_3953119788749238013[259] = 0.0;
   out_3953119788749238013[260] = 0.0;
   out_3953119788749238013[261] = 0.0;
   out_3953119788749238013[262] = 0.0;
   out_3953119788749238013[263] = 0.0;
   out_3953119788749238013[264] = 0.0;
   out_3953119788749238013[265] = 0.0;
   out_3953119788749238013[266] = 1.0;
   out_3953119788749238013[267] = 0.0;
   out_3953119788749238013[268] = 0.0;
   out_3953119788749238013[269] = 0.0;
   out_3953119788749238013[270] = 0.0;
   out_3953119788749238013[271] = 0.0;
   out_3953119788749238013[272] = 0.0;
   out_3953119788749238013[273] = 0.0;
   out_3953119788749238013[274] = 0.0;
   out_3953119788749238013[275] = 0.0;
   out_3953119788749238013[276] = 0.0;
   out_3953119788749238013[277] = 0.0;
   out_3953119788749238013[278] = 0.0;
   out_3953119788749238013[279] = 0.0;
   out_3953119788749238013[280] = 0.0;
   out_3953119788749238013[281] = 0.0;
   out_3953119788749238013[282] = 0.0;
   out_3953119788749238013[283] = 0.0;
   out_3953119788749238013[284] = 0.0;
   out_3953119788749238013[285] = 1.0;
   out_3953119788749238013[286] = 0.0;
   out_3953119788749238013[287] = 0.0;
   out_3953119788749238013[288] = 0.0;
   out_3953119788749238013[289] = 0.0;
   out_3953119788749238013[290] = 0.0;
   out_3953119788749238013[291] = 0.0;
   out_3953119788749238013[292] = 0.0;
   out_3953119788749238013[293] = 0.0;
   out_3953119788749238013[294] = 0.0;
   out_3953119788749238013[295] = 0.0;
   out_3953119788749238013[296] = 0.0;
   out_3953119788749238013[297] = 0.0;
   out_3953119788749238013[298] = 0.0;
   out_3953119788749238013[299] = 0.0;
   out_3953119788749238013[300] = 0.0;
   out_3953119788749238013[301] = 0.0;
   out_3953119788749238013[302] = 0.0;
   out_3953119788749238013[303] = 0.0;
   out_3953119788749238013[304] = 1.0;
   out_3953119788749238013[305] = 0.0;
   out_3953119788749238013[306] = 0.0;
   out_3953119788749238013[307] = 0.0;
   out_3953119788749238013[308] = 0.0;
   out_3953119788749238013[309] = 0.0;
   out_3953119788749238013[310] = 0.0;
   out_3953119788749238013[311] = 0.0;
   out_3953119788749238013[312] = 0.0;
   out_3953119788749238013[313] = 0.0;
   out_3953119788749238013[314] = 0.0;
   out_3953119788749238013[315] = 0.0;
   out_3953119788749238013[316] = 0.0;
   out_3953119788749238013[317] = 0.0;
   out_3953119788749238013[318] = 0.0;
   out_3953119788749238013[319] = 0.0;
   out_3953119788749238013[320] = 0.0;
   out_3953119788749238013[321] = 0.0;
   out_3953119788749238013[322] = 0.0;
   out_3953119788749238013[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6639223825556930224) {
   out_6639223825556930224[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6639223825556930224[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6639223825556930224[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6639223825556930224[3] = dt*state[12] + state[3];
   out_6639223825556930224[4] = dt*state[13] + state[4];
   out_6639223825556930224[5] = dt*state[14] + state[5];
   out_6639223825556930224[6] = state[6];
   out_6639223825556930224[7] = state[7];
   out_6639223825556930224[8] = state[8];
   out_6639223825556930224[9] = state[9];
   out_6639223825556930224[10] = state[10];
   out_6639223825556930224[11] = state[11];
   out_6639223825556930224[12] = state[12];
   out_6639223825556930224[13] = state[13];
   out_6639223825556930224[14] = state[14];
   out_6639223825556930224[15] = state[15];
   out_6639223825556930224[16] = state[16];
   out_6639223825556930224[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3550833905068371451) {
   out_3550833905068371451[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3550833905068371451[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3550833905068371451[2] = 0;
   out_3550833905068371451[3] = 0;
   out_3550833905068371451[4] = 0;
   out_3550833905068371451[5] = 0;
   out_3550833905068371451[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3550833905068371451[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3550833905068371451[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3550833905068371451[9] = 0;
   out_3550833905068371451[10] = 0;
   out_3550833905068371451[11] = 0;
   out_3550833905068371451[12] = 0;
   out_3550833905068371451[13] = 0;
   out_3550833905068371451[14] = 0;
   out_3550833905068371451[15] = 0;
   out_3550833905068371451[16] = 0;
   out_3550833905068371451[17] = 0;
   out_3550833905068371451[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3550833905068371451[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3550833905068371451[20] = 0;
   out_3550833905068371451[21] = 0;
   out_3550833905068371451[22] = 0;
   out_3550833905068371451[23] = 0;
   out_3550833905068371451[24] = 0;
   out_3550833905068371451[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3550833905068371451[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3550833905068371451[27] = 0;
   out_3550833905068371451[28] = 0;
   out_3550833905068371451[29] = 0;
   out_3550833905068371451[30] = 0;
   out_3550833905068371451[31] = 0;
   out_3550833905068371451[32] = 0;
   out_3550833905068371451[33] = 0;
   out_3550833905068371451[34] = 0;
   out_3550833905068371451[35] = 0;
   out_3550833905068371451[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3550833905068371451[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3550833905068371451[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3550833905068371451[39] = 0;
   out_3550833905068371451[40] = 0;
   out_3550833905068371451[41] = 0;
   out_3550833905068371451[42] = 0;
   out_3550833905068371451[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3550833905068371451[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3550833905068371451[45] = 0;
   out_3550833905068371451[46] = 0;
   out_3550833905068371451[47] = 0;
   out_3550833905068371451[48] = 0;
   out_3550833905068371451[49] = 0;
   out_3550833905068371451[50] = 0;
   out_3550833905068371451[51] = 0;
   out_3550833905068371451[52] = 0;
   out_3550833905068371451[53] = 0;
   out_3550833905068371451[54] = 0;
   out_3550833905068371451[55] = 0;
   out_3550833905068371451[56] = 0;
   out_3550833905068371451[57] = 1;
   out_3550833905068371451[58] = 0;
   out_3550833905068371451[59] = 0;
   out_3550833905068371451[60] = 0;
   out_3550833905068371451[61] = 0;
   out_3550833905068371451[62] = 0;
   out_3550833905068371451[63] = 0;
   out_3550833905068371451[64] = 0;
   out_3550833905068371451[65] = 0;
   out_3550833905068371451[66] = dt;
   out_3550833905068371451[67] = 0;
   out_3550833905068371451[68] = 0;
   out_3550833905068371451[69] = 0;
   out_3550833905068371451[70] = 0;
   out_3550833905068371451[71] = 0;
   out_3550833905068371451[72] = 0;
   out_3550833905068371451[73] = 0;
   out_3550833905068371451[74] = 0;
   out_3550833905068371451[75] = 0;
   out_3550833905068371451[76] = 1;
   out_3550833905068371451[77] = 0;
   out_3550833905068371451[78] = 0;
   out_3550833905068371451[79] = 0;
   out_3550833905068371451[80] = 0;
   out_3550833905068371451[81] = 0;
   out_3550833905068371451[82] = 0;
   out_3550833905068371451[83] = 0;
   out_3550833905068371451[84] = 0;
   out_3550833905068371451[85] = dt;
   out_3550833905068371451[86] = 0;
   out_3550833905068371451[87] = 0;
   out_3550833905068371451[88] = 0;
   out_3550833905068371451[89] = 0;
   out_3550833905068371451[90] = 0;
   out_3550833905068371451[91] = 0;
   out_3550833905068371451[92] = 0;
   out_3550833905068371451[93] = 0;
   out_3550833905068371451[94] = 0;
   out_3550833905068371451[95] = 1;
   out_3550833905068371451[96] = 0;
   out_3550833905068371451[97] = 0;
   out_3550833905068371451[98] = 0;
   out_3550833905068371451[99] = 0;
   out_3550833905068371451[100] = 0;
   out_3550833905068371451[101] = 0;
   out_3550833905068371451[102] = 0;
   out_3550833905068371451[103] = 0;
   out_3550833905068371451[104] = dt;
   out_3550833905068371451[105] = 0;
   out_3550833905068371451[106] = 0;
   out_3550833905068371451[107] = 0;
   out_3550833905068371451[108] = 0;
   out_3550833905068371451[109] = 0;
   out_3550833905068371451[110] = 0;
   out_3550833905068371451[111] = 0;
   out_3550833905068371451[112] = 0;
   out_3550833905068371451[113] = 0;
   out_3550833905068371451[114] = 1;
   out_3550833905068371451[115] = 0;
   out_3550833905068371451[116] = 0;
   out_3550833905068371451[117] = 0;
   out_3550833905068371451[118] = 0;
   out_3550833905068371451[119] = 0;
   out_3550833905068371451[120] = 0;
   out_3550833905068371451[121] = 0;
   out_3550833905068371451[122] = 0;
   out_3550833905068371451[123] = 0;
   out_3550833905068371451[124] = 0;
   out_3550833905068371451[125] = 0;
   out_3550833905068371451[126] = 0;
   out_3550833905068371451[127] = 0;
   out_3550833905068371451[128] = 0;
   out_3550833905068371451[129] = 0;
   out_3550833905068371451[130] = 0;
   out_3550833905068371451[131] = 0;
   out_3550833905068371451[132] = 0;
   out_3550833905068371451[133] = 1;
   out_3550833905068371451[134] = 0;
   out_3550833905068371451[135] = 0;
   out_3550833905068371451[136] = 0;
   out_3550833905068371451[137] = 0;
   out_3550833905068371451[138] = 0;
   out_3550833905068371451[139] = 0;
   out_3550833905068371451[140] = 0;
   out_3550833905068371451[141] = 0;
   out_3550833905068371451[142] = 0;
   out_3550833905068371451[143] = 0;
   out_3550833905068371451[144] = 0;
   out_3550833905068371451[145] = 0;
   out_3550833905068371451[146] = 0;
   out_3550833905068371451[147] = 0;
   out_3550833905068371451[148] = 0;
   out_3550833905068371451[149] = 0;
   out_3550833905068371451[150] = 0;
   out_3550833905068371451[151] = 0;
   out_3550833905068371451[152] = 1;
   out_3550833905068371451[153] = 0;
   out_3550833905068371451[154] = 0;
   out_3550833905068371451[155] = 0;
   out_3550833905068371451[156] = 0;
   out_3550833905068371451[157] = 0;
   out_3550833905068371451[158] = 0;
   out_3550833905068371451[159] = 0;
   out_3550833905068371451[160] = 0;
   out_3550833905068371451[161] = 0;
   out_3550833905068371451[162] = 0;
   out_3550833905068371451[163] = 0;
   out_3550833905068371451[164] = 0;
   out_3550833905068371451[165] = 0;
   out_3550833905068371451[166] = 0;
   out_3550833905068371451[167] = 0;
   out_3550833905068371451[168] = 0;
   out_3550833905068371451[169] = 0;
   out_3550833905068371451[170] = 0;
   out_3550833905068371451[171] = 1;
   out_3550833905068371451[172] = 0;
   out_3550833905068371451[173] = 0;
   out_3550833905068371451[174] = 0;
   out_3550833905068371451[175] = 0;
   out_3550833905068371451[176] = 0;
   out_3550833905068371451[177] = 0;
   out_3550833905068371451[178] = 0;
   out_3550833905068371451[179] = 0;
   out_3550833905068371451[180] = 0;
   out_3550833905068371451[181] = 0;
   out_3550833905068371451[182] = 0;
   out_3550833905068371451[183] = 0;
   out_3550833905068371451[184] = 0;
   out_3550833905068371451[185] = 0;
   out_3550833905068371451[186] = 0;
   out_3550833905068371451[187] = 0;
   out_3550833905068371451[188] = 0;
   out_3550833905068371451[189] = 0;
   out_3550833905068371451[190] = 1;
   out_3550833905068371451[191] = 0;
   out_3550833905068371451[192] = 0;
   out_3550833905068371451[193] = 0;
   out_3550833905068371451[194] = 0;
   out_3550833905068371451[195] = 0;
   out_3550833905068371451[196] = 0;
   out_3550833905068371451[197] = 0;
   out_3550833905068371451[198] = 0;
   out_3550833905068371451[199] = 0;
   out_3550833905068371451[200] = 0;
   out_3550833905068371451[201] = 0;
   out_3550833905068371451[202] = 0;
   out_3550833905068371451[203] = 0;
   out_3550833905068371451[204] = 0;
   out_3550833905068371451[205] = 0;
   out_3550833905068371451[206] = 0;
   out_3550833905068371451[207] = 0;
   out_3550833905068371451[208] = 0;
   out_3550833905068371451[209] = 1;
   out_3550833905068371451[210] = 0;
   out_3550833905068371451[211] = 0;
   out_3550833905068371451[212] = 0;
   out_3550833905068371451[213] = 0;
   out_3550833905068371451[214] = 0;
   out_3550833905068371451[215] = 0;
   out_3550833905068371451[216] = 0;
   out_3550833905068371451[217] = 0;
   out_3550833905068371451[218] = 0;
   out_3550833905068371451[219] = 0;
   out_3550833905068371451[220] = 0;
   out_3550833905068371451[221] = 0;
   out_3550833905068371451[222] = 0;
   out_3550833905068371451[223] = 0;
   out_3550833905068371451[224] = 0;
   out_3550833905068371451[225] = 0;
   out_3550833905068371451[226] = 0;
   out_3550833905068371451[227] = 0;
   out_3550833905068371451[228] = 1;
   out_3550833905068371451[229] = 0;
   out_3550833905068371451[230] = 0;
   out_3550833905068371451[231] = 0;
   out_3550833905068371451[232] = 0;
   out_3550833905068371451[233] = 0;
   out_3550833905068371451[234] = 0;
   out_3550833905068371451[235] = 0;
   out_3550833905068371451[236] = 0;
   out_3550833905068371451[237] = 0;
   out_3550833905068371451[238] = 0;
   out_3550833905068371451[239] = 0;
   out_3550833905068371451[240] = 0;
   out_3550833905068371451[241] = 0;
   out_3550833905068371451[242] = 0;
   out_3550833905068371451[243] = 0;
   out_3550833905068371451[244] = 0;
   out_3550833905068371451[245] = 0;
   out_3550833905068371451[246] = 0;
   out_3550833905068371451[247] = 1;
   out_3550833905068371451[248] = 0;
   out_3550833905068371451[249] = 0;
   out_3550833905068371451[250] = 0;
   out_3550833905068371451[251] = 0;
   out_3550833905068371451[252] = 0;
   out_3550833905068371451[253] = 0;
   out_3550833905068371451[254] = 0;
   out_3550833905068371451[255] = 0;
   out_3550833905068371451[256] = 0;
   out_3550833905068371451[257] = 0;
   out_3550833905068371451[258] = 0;
   out_3550833905068371451[259] = 0;
   out_3550833905068371451[260] = 0;
   out_3550833905068371451[261] = 0;
   out_3550833905068371451[262] = 0;
   out_3550833905068371451[263] = 0;
   out_3550833905068371451[264] = 0;
   out_3550833905068371451[265] = 0;
   out_3550833905068371451[266] = 1;
   out_3550833905068371451[267] = 0;
   out_3550833905068371451[268] = 0;
   out_3550833905068371451[269] = 0;
   out_3550833905068371451[270] = 0;
   out_3550833905068371451[271] = 0;
   out_3550833905068371451[272] = 0;
   out_3550833905068371451[273] = 0;
   out_3550833905068371451[274] = 0;
   out_3550833905068371451[275] = 0;
   out_3550833905068371451[276] = 0;
   out_3550833905068371451[277] = 0;
   out_3550833905068371451[278] = 0;
   out_3550833905068371451[279] = 0;
   out_3550833905068371451[280] = 0;
   out_3550833905068371451[281] = 0;
   out_3550833905068371451[282] = 0;
   out_3550833905068371451[283] = 0;
   out_3550833905068371451[284] = 0;
   out_3550833905068371451[285] = 1;
   out_3550833905068371451[286] = 0;
   out_3550833905068371451[287] = 0;
   out_3550833905068371451[288] = 0;
   out_3550833905068371451[289] = 0;
   out_3550833905068371451[290] = 0;
   out_3550833905068371451[291] = 0;
   out_3550833905068371451[292] = 0;
   out_3550833905068371451[293] = 0;
   out_3550833905068371451[294] = 0;
   out_3550833905068371451[295] = 0;
   out_3550833905068371451[296] = 0;
   out_3550833905068371451[297] = 0;
   out_3550833905068371451[298] = 0;
   out_3550833905068371451[299] = 0;
   out_3550833905068371451[300] = 0;
   out_3550833905068371451[301] = 0;
   out_3550833905068371451[302] = 0;
   out_3550833905068371451[303] = 0;
   out_3550833905068371451[304] = 1;
   out_3550833905068371451[305] = 0;
   out_3550833905068371451[306] = 0;
   out_3550833905068371451[307] = 0;
   out_3550833905068371451[308] = 0;
   out_3550833905068371451[309] = 0;
   out_3550833905068371451[310] = 0;
   out_3550833905068371451[311] = 0;
   out_3550833905068371451[312] = 0;
   out_3550833905068371451[313] = 0;
   out_3550833905068371451[314] = 0;
   out_3550833905068371451[315] = 0;
   out_3550833905068371451[316] = 0;
   out_3550833905068371451[317] = 0;
   out_3550833905068371451[318] = 0;
   out_3550833905068371451[319] = 0;
   out_3550833905068371451[320] = 0;
   out_3550833905068371451[321] = 0;
   out_3550833905068371451[322] = 0;
   out_3550833905068371451[323] = 1;
}
void h_4(double *state, double *unused, double *out_5118073776947995209) {
   out_5118073776947995209[0] = state[6] + state[9];
   out_5118073776947995209[1] = state[7] + state[10];
   out_5118073776947995209[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1422954492042885335) {
   out_1422954492042885335[0] = 0;
   out_1422954492042885335[1] = 0;
   out_1422954492042885335[2] = 0;
   out_1422954492042885335[3] = 0;
   out_1422954492042885335[4] = 0;
   out_1422954492042885335[5] = 0;
   out_1422954492042885335[6] = 1;
   out_1422954492042885335[7] = 0;
   out_1422954492042885335[8] = 0;
   out_1422954492042885335[9] = 1;
   out_1422954492042885335[10] = 0;
   out_1422954492042885335[11] = 0;
   out_1422954492042885335[12] = 0;
   out_1422954492042885335[13] = 0;
   out_1422954492042885335[14] = 0;
   out_1422954492042885335[15] = 0;
   out_1422954492042885335[16] = 0;
   out_1422954492042885335[17] = 0;
   out_1422954492042885335[18] = 0;
   out_1422954492042885335[19] = 0;
   out_1422954492042885335[20] = 0;
   out_1422954492042885335[21] = 0;
   out_1422954492042885335[22] = 0;
   out_1422954492042885335[23] = 0;
   out_1422954492042885335[24] = 0;
   out_1422954492042885335[25] = 1;
   out_1422954492042885335[26] = 0;
   out_1422954492042885335[27] = 0;
   out_1422954492042885335[28] = 1;
   out_1422954492042885335[29] = 0;
   out_1422954492042885335[30] = 0;
   out_1422954492042885335[31] = 0;
   out_1422954492042885335[32] = 0;
   out_1422954492042885335[33] = 0;
   out_1422954492042885335[34] = 0;
   out_1422954492042885335[35] = 0;
   out_1422954492042885335[36] = 0;
   out_1422954492042885335[37] = 0;
   out_1422954492042885335[38] = 0;
   out_1422954492042885335[39] = 0;
   out_1422954492042885335[40] = 0;
   out_1422954492042885335[41] = 0;
   out_1422954492042885335[42] = 0;
   out_1422954492042885335[43] = 0;
   out_1422954492042885335[44] = 1;
   out_1422954492042885335[45] = 0;
   out_1422954492042885335[46] = 0;
   out_1422954492042885335[47] = 1;
   out_1422954492042885335[48] = 0;
   out_1422954492042885335[49] = 0;
   out_1422954492042885335[50] = 0;
   out_1422954492042885335[51] = 0;
   out_1422954492042885335[52] = 0;
   out_1422954492042885335[53] = 0;
}
void h_10(double *state, double *unused, double *out_1599682732228613144) {
   out_1599682732228613144[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1599682732228613144[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1599682732228613144[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7908618971980184741) {
   out_7908618971980184741[0] = 0;
   out_7908618971980184741[1] = 9.8100000000000005*cos(state[1]);
   out_7908618971980184741[2] = 0;
   out_7908618971980184741[3] = 0;
   out_7908618971980184741[4] = -state[8];
   out_7908618971980184741[5] = state[7];
   out_7908618971980184741[6] = 0;
   out_7908618971980184741[7] = state[5];
   out_7908618971980184741[8] = -state[4];
   out_7908618971980184741[9] = 0;
   out_7908618971980184741[10] = 0;
   out_7908618971980184741[11] = 0;
   out_7908618971980184741[12] = 1;
   out_7908618971980184741[13] = 0;
   out_7908618971980184741[14] = 0;
   out_7908618971980184741[15] = 1;
   out_7908618971980184741[16] = 0;
   out_7908618971980184741[17] = 0;
   out_7908618971980184741[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7908618971980184741[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7908618971980184741[20] = 0;
   out_7908618971980184741[21] = state[8];
   out_7908618971980184741[22] = 0;
   out_7908618971980184741[23] = -state[6];
   out_7908618971980184741[24] = -state[5];
   out_7908618971980184741[25] = 0;
   out_7908618971980184741[26] = state[3];
   out_7908618971980184741[27] = 0;
   out_7908618971980184741[28] = 0;
   out_7908618971980184741[29] = 0;
   out_7908618971980184741[30] = 0;
   out_7908618971980184741[31] = 1;
   out_7908618971980184741[32] = 0;
   out_7908618971980184741[33] = 0;
   out_7908618971980184741[34] = 1;
   out_7908618971980184741[35] = 0;
   out_7908618971980184741[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7908618971980184741[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7908618971980184741[38] = 0;
   out_7908618971980184741[39] = -state[7];
   out_7908618971980184741[40] = state[6];
   out_7908618971980184741[41] = 0;
   out_7908618971980184741[42] = state[4];
   out_7908618971980184741[43] = -state[3];
   out_7908618971980184741[44] = 0;
   out_7908618971980184741[45] = 0;
   out_7908618971980184741[46] = 0;
   out_7908618971980184741[47] = 0;
   out_7908618971980184741[48] = 0;
   out_7908618971980184741[49] = 0;
   out_7908618971980184741[50] = 1;
   out_7908618971980184741[51] = 0;
   out_7908618971980184741[52] = 0;
   out_7908618971980184741[53] = 1;
}
void h_13(double *state, double *unused, double *out_6569570425351447870) {
   out_6569570425351447870[0] = state[3];
   out_6569570425351447870[1] = state[4];
   out_6569570425351447870[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6187676716273815594) {
   out_6187676716273815594[0] = 0;
   out_6187676716273815594[1] = 0;
   out_6187676716273815594[2] = 0;
   out_6187676716273815594[3] = 1;
   out_6187676716273815594[4] = 0;
   out_6187676716273815594[5] = 0;
   out_6187676716273815594[6] = 0;
   out_6187676716273815594[7] = 0;
   out_6187676716273815594[8] = 0;
   out_6187676716273815594[9] = 0;
   out_6187676716273815594[10] = 0;
   out_6187676716273815594[11] = 0;
   out_6187676716273815594[12] = 0;
   out_6187676716273815594[13] = 0;
   out_6187676716273815594[14] = 0;
   out_6187676716273815594[15] = 0;
   out_6187676716273815594[16] = 0;
   out_6187676716273815594[17] = 0;
   out_6187676716273815594[18] = 0;
   out_6187676716273815594[19] = 0;
   out_6187676716273815594[20] = 0;
   out_6187676716273815594[21] = 0;
   out_6187676716273815594[22] = 1;
   out_6187676716273815594[23] = 0;
   out_6187676716273815594[24] = 0;
   out_6187676716273815594[25] = 0;
   out_6187676716273815594[26] = 0;
   out_6187676716273815594[27] = 0;
   out_6187676716273815594[28] = 0;
   out_6187676716273815594[29] = 0;
   out_6187676716273815594[30] = 0;
   out_6187676716273815594[31] = 0;
   out_6187676716273815594[32] = 0;
   out_6187676716273815594[33] = 0;
   out_6187676716273815594[34] = 0;
   out_6187676716273815594[35] = 0;
   out_6187676716273815594[36] = 0;
   out_6187676716273815594[37] = 0;
   out_6187676716273815594[38] = 0;
   out_6187676716273815594[39] = 0;
   out_6187676716273815594[40] = 0;
   out_6187676716273815594[41] = 1;
   out_6187676716273815594[42] = 0;
   out_6187676716273815594[43] = 0;
   out_6187676716273815594[44] = 0;
   out_6187676716273815594[45] = 0;
   out_6187676716273815594[46] = 0;
   out_6187676716273815594[47] = 0;
   out_6187676716273815594[48] = 0;
   out_6187676716273815594[49] = 0;
   out_6187676716273815594[50] = 0;
   out_6187676716273815594[51] = 0;
   out_6187676716273815594[52] = 0;
   out_6187676716273815594[53] = 0;
}
void h_14(double *state, double *unused, double *out_4549836210867354340) {
   out_4549836210867354340[0] = state[6];
   out_4549836210867354340[1] = state[7];
   out_4549836210867354340[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2540286364296599194) {
   out_2540286364296599194[0] = 0;
   out_2540286364296599194[1] = 0;
   out_2540286364296599194[2] = 0;
   out_2540286364296599194[3] = 0;
   out_2540286364296599194[4] = 0;
   out_2540286364296599194[5] = 0;
   out_2540286364296599194[6] = 1;
   out_2540286364296599194[7] = 0;
   out_2540286364296599194[8] = 0;
   out_2540286364296599194[9] = 0;
   out_2540286364296599194[10] = 0;
   out_2540286364296599194[11] = 0;
   out_2540286364296599194[12] = 0;
   out_2540286364296599194[13] = 0;
   out_2540286364296599194[14] = 0;
   out_2540286364296599194[15] = 0;
   out_2540286364296599194[16] = 0;
   out_2540286364296599194[17] = 0;
   out_2540286364296599194[18] = 0;
   out_2540286364296599194[19] = 0;
   out_2540286364296599194[20] = 0;
   out_2540286364296599194[21] = 0;
   out_2540286364296599194[22] = 0;
   out_2540286364296599194[23] = 0;
   out_2540286364296599194[24] = 0;
   out_2540286364296599194[25] = 1;
   out_2540286364296599194[26] = 0;
   out_2540286364296599194[27] = 0;
   out_2540286364296599194[28] = 0;
   out_2540286364296599194[29] = 0;
   out_2540286364296599194[30] = 0;
   out_2540286364296599194[31] = 0;
   out_2540286364296599194[32] = 0;
   out_2540286364296599194[33] = 0;
   out_2540286364296599194[34] = 0;
   out_2540286364296599194[35] = 0;
   out_2540286364296599194[36] = 0;
   out_2540286364296599194[37] = 0;
   out_2540286364296599194[38] = 0;
   out_2540286364296599194[39] = 0;
   out_2540286364296599194[40] = 0;
   out_2540286364296599194[41] = 0;
   out_2540286364296599194[42] = 0;
   out_2540286364296599194[43] = 0;
   out_2540286364296599194[44] = 1;
   out_2540286364296599194[45] = 0;
   out_2540286364296599194[46] = 0;
   out_2540286364296599194[47] = 0;
   out_2540286364296599194[48] = 0;
   out_2540286364296599194[49] = 0;
   out_2540286364296599194[50] = 0;
   out_2540286364296599194[51] = 0;
   out_2540286364296599194[52] = 0;
   out_2540286364296599194[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5306988874939545175) {
  err_fun(nom_x, delta_x, out_5306988874939545175);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_518578008553507047) {
  inv_err_fun(nom_x, true_x, out_518578008553507047);
}
void pose_H_mod_fun(double *state, double *out_3953119788749238013) {
  H_mod_fun(state, out_3953119788749238013);
}
void pose_f_fun(double *state, double dt, double *out_6639223825556930224) {
  f_fun(state,  dt, out_6639223825556930224);
}
void pose_F_fun(double *state, double dt, double *out_3550833905068371451) {
  F_fun(state,  dt, out_3550833905068371451);
}
void pose_h_4(double *state, double *unused, double *out_5118073776947995209) {
  h_4(state, unused, out_5118073776947995209);
}
void pose_H_4(double *state, double *unused, double *out_1422954492042885335) {
  H_4(state, unused, out_1422954492042885335);
}
void pose_h_10(double *state, double *unused, double *out_1599682732228613144) {
  h_10(state, unused, out_1599682732228613144);
}
void pose_H_10(double *state, double *unused, double *out_7908618971980184741) {
  H_10(state, unused, out_7908618971980184741);
}
void pose_h_13(double *state, double *unused, double *out_6569570425351447870) {
  h_13(state, unused, out_6569570425351447870);
}
void pose_H_13(double *state, double *unused, double *out_6187676716273815594) {
  H_13(state, unused, out_6187676716273815594);
}
void pose_h_14(double *state, double *unused, double *out_4549836210867354340) {
  h_14(state, unused, out_4549836210867354340);
}
void pose_H_14(double *state, double *unused, double *out_2540286364296599194) {
  H_14(state, unused, out_2540286364296599194);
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
