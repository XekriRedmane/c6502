SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_memcmp__s2_0	EQU	$80
__zpabi_memcmp__s2_1	EQU	$81
__zpabi_memcmp__n_0	EQU	$82
__zpabi_memcmp__n_1	EQU	$83
__zpabi_memcmp__n_2	EQU	$84
__zpabi_memcmp__n_3	EQU	$85
__local_main__0	EQU	$0200
__local_main__s1	EQU	$0202
__local_main__s2	EQU	$0203
__local_main__s3	EQU	$0205
__local_main__addr_%21	EQU	$0208
__local_main__s4	EQU	$020C
__local_main__addr_%29	EQU	$0210
__local_main__s5	EQU	$0215
__local_main__addr_%37	EQU	$021A
__local_main__s6	EQU	$0220
__local_main__addr_%45	EQU	$0226
__local_main__s7	EQU	$022D
__local_main__addr_%53	EQU	$0234
__local_main__s8	EQU	$023C
__local_main__addr_%61	EQU	$0244
__local_main__s9	EQU	$024D
__local_main__addr_%69	EQU	$0256
__local_main__s10	EQU	$0260
__local_main__addr_%77	EQU	$026A
__local_main__s11	EQU	$0275
__local_main__addr_%85	EQU	$0280
__local_main__s12	EQU	$028C
__local_main__addr_%93	EQU	$0298
__local_main__s13	EQU	$02A5
__local_main__addr_%101	EQU	$02B2
__local_main__s14	EQU	$02C0
__local_main__addr_%109	EQU	$02CE
__local_main__s15	EQU	$02DD
__local_main__addr_%117	EQU	$02EC
__local_main__s16	EQU	$02FC
__local_main__addr_%125	EQU	$030C
__local_main__s17	EQU	$031D
__local_main__addr_%133	EQU	$032E
__local_main__s18	EQU	$0340
__local_main__addr_%141	EQU	$0352
__local_main__s19	EQU	$0365
__local_main__addr_%149	EQU	$0378
__local_main__s20	EQU	$038C
__local_main__addr_%157	EQU	$03A0
__local_main__s21	EQU	$03B5
__local_main__addr_%165	EQU	$03CA
__local_main__s22	EQU	$03E0
__local_main__addr_%173	EQU	$03F6
__local_main__s23	EQU	$040D
__local_main__addr_%181	EQU	$0424
__local_main__s24	EQU	$043C

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__s1,__local_main__s2,__local_main__4,__local_main__s3,__local_main__6,__local_main__7,__local_main__addr_%21,__local_main__9,__local_main__10,__local_main__11,__local_main__s4,__local_main__13,__local_main__14,__local_main__15,__local_main__addr_%29,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__s5,__local_main__22,__local_main__23,__local_main__24,__local_main__25,__local_main__addr_%37,__local_main__27,__local_main__28,__local_main__29,__local_main__30,__local_main__31,__local_main__s6,__local_main__33,__local_main__34,__local_main__35,__local_main__36,__local_main__37,__local_main__addr_%45,__local_main__39,__local_main__40,__local_main__41,__local_main__42,__local_main__43,__local_main__44,__local_main__s7,__local_main__46,__local_main__47,__local_main__48,__local_main__49,__local_main__50,__local_main__51,__local_main__addr_%53,__local_main__53,__local_main__54,__local_main__55,__local_main__56,__local_main__57,__local_main__58,__local_main__59,__local_main__s8,__local_main__61,__local_main__62,__local_main__63,__local_main__64,__local_main__65,__local_main__66,__local_main__67,__local_main__addr_%61,__local_main__69,__local_main__70,__local_main__71,__local_main__72,__local_main__73,__local_main__74,__local_main__75,__local_main__76,__local_main__s9,__local_main__78,__local_main__79,__local_main__80,__local_main__81,__local_main__82,__local_main__83,__local_main__84,__local_main__85,__local_main__addr_%69,__local_main__87,__local_main__88,__local_main__89,__local_main__90,__local_main__91,__local_main__92,__local_main__93,__local_main__94,__local_main__95,__local_main__s10,__local_main__97,__local_main__98,__local_main__99,__local_main__100,__local_main__101,__local_main__102,__local_main__103,__local_main__104,__local_main__105,__local_main__addr_%77,__local_main__107,__local_main__108,__local_main__109,__local_main__110,__local_main__111,__local_main__112,__local_main__113,__local_main__114,__local_main__115,__local_main__116,__local_main__s11,__local_main__118,__local_main__119,__local_main__120,__local_main__121,__local_main__122,__local_main__123,__local_main__124,__local_main__125,__local_main__126,__local_main__127,__local_main__addr_%85,__local_main__129,__local_main__130,__local_main__131,__local_main__132,__local_main__133,__local_main__134,__local_main__135,__local_main__136,__local_main__137,__local_main__138,__local_main__139,__local_main__s12,__local_main__141,__local_main__142,__local_main__143,__local_main__144,__local_main__145,__local_main__146,__local_main__147,__local_main__148,__local_main__149,__local_main__150,__local_main__151,__local_main__addr_%93,__local_main__153,__local_main__154,__local_main__155,__local_main__156,__local_main__157,__local_main__158,__local_main__159,__local_main__160,__local_main__161,__local_main__162,__local_main__163,__local_main__164,__local_main__s13,__local_main__166,__local_main__167,__local_main__168,__local_main__169,__local_main__170,__local_main__171,__local_main__172,__local_main__173,__local_main__174,__local_main__175,__local_main__176,__local_main__177,__local_main__addr_%101,__local_main__179,__local_main__180,__local_main__181,__local_main__182,__local_main__183,__local_main__184,__local_main__185,__local_main__186,__local_main__187,__local_main__188,__local_main__189,__local_main__190,__local_main__191,__local_main__s14,__local_main__193,__local_main__194,__local_main__195,__local_main__196,__local_main__197,__local_main__198,__local_main__199,__local_main__200,__local_main__201,__local_main__202,__local_main__203,__local_main__204,__local_main__205,__local_main__addr_%109,__local_main__207,__local_main__208,__local_main__209,__local_main__210,__local_main__211,__local_main__212,__local_main__213,__local_main__214,__local_main__215,__local_main__216,__local_main__217,__local_main__218,__local_main__219,__local_main__220,__local_main__s15,__local_main__222,__local_main__223,__local_main__224,__local_main__225,__local_main__226,__local_main__227,__local_main__228,__local_main__229,__local_main__230,__local_main__231,__local_main__232,__local_main__233,__local_main__234,__local_main__235,__local_main__addr_%117,__local_main__237,__local_main__238,__local_main__239,__local_main__240,__local_main__241,__local_main__242,__local_main__243,__local_main__244,__local_main__245,__local_main__246,__local_main__247,__local_main__248,__local_main__249,__local_main__250,__local_main__251,__local_main__s16,__local_main__253,__local_main__254,__local_main__255,__local_main__256,__local_main__257,__local_main__258,__local_main__259,__local_main__260,__local_main__261,__local_main__262,__local_main__263,__local_main__264,__local_main__265,__local_main__266,__local_main__267,__local_main__addr_%125,__local_main__269,__local_main__270,__local_main__271,__local_main__272,__local_main__273,__local_main__274,__local_main__275,__local_main__276,__local_main__277,__local_main__278,__local_main__279,__local_main__280,__local_main__281,__local_main__282,__local_main__283,__local_main__284,__local_main__s17,__local_main__286,__local_main__287,__local_main__288,__local_main__289,__local_main__290,__local_main__291,__local_main__292,__local_main__293,__local_main__294,__local_main__295,__local_main__296,__local_main__297,__local_main__298,__local_main__299,__local_main__300,__local_main__301,__local_main__addr_%133,__local_main__303,__local_main__304,__local_main__305,__local_main__306,__local_main__307,__local_main__308,__local_main__309,__local_main__310,__local_main__311,__local_main__312,__local_main__313,__local_main__314,__local_main__315,__local_main__316,__local_main__317,__local_main__318,__local_main__319,__local_main__s18,__local_main__321,__local_main__322,__local_main__323,__local_main__324,__local_main__325,__local_main__326,__local_main__327,__local_main__328,__local_main__329,__local_main__330,__local_main__331,__local_main__332,__local_main__333,__local_main__334,__local_main__335,__local_main__336,__local_main__337,__local_main__addr_%141,__local_main__339,__local_main__340,__local_main__341,__local_main__342,__local_main__343,__local_main__344,__local_main__345,__local_main__346,__local_main__347,__local_main__348,__local_main__349,__local_main__350,__local_main__351,__local_main__352,__local_main__353,__local_main__354,__local_main__355,__local_main__356,__local_main__s19,__local_main__358,__local_main__359,__local_main__360,__local_main__361,__local_main__362,__local_main__363,__local_main__364,__local_main__365,__local_main__366,__local_main__367,__local_main__368,__local_main__369,__local_main__370,__local_main__371,__local_main__372,__local_main__373,__local_main__374,__local_main__375,__local_main__addr_%149,__local_main__377,__local_main__378,__local_main__379,__local_main__380,__local_main__381,__local_main__382,__local_main__383,__local_main__384,__local_main__385,__local_main__386,__local_main__387,__local_main__388,__local_main__389,__local_main__390,__local_main__391,__local_main__392,__local_main__393,__local_main__394,__local_main__395,__local_main__s20,__local_main__397,__local_main__398,__local_main__399,__local_main__400,__local_main__401,__local_main__402,__local_main__403,__local_main__404,__local_main__405,__local_main__406,__local_main__407,__local_main__408,__local_main__409,__local_main__410,__local_main__411,__local_main__412,__local_main__413,__local_main__414,__local_main__415,__local_main__addr_%157,__local_main__417,__local_main__418,__local_main__419,__local_main__420,__local_main__421,__local_main__422,__local_main__423,__local_main__424,__local_main__425,__local_main__426,__local_main__427,__local_main__428,__local_main__429,__local_main__430,__local_main__431,__local_main__432,__local_main__433,__local_main__434,__local_main__435,__local_main__436,__local_main__s21,__local_main__438,__local_main__439,__local_main__440,__local_main__441,__local_main__442,__local_main__443,__local_main__444,__local_main__445,__local_main__446,__local_main__447,__local_main__448,__local_main__449,__local_main__450,__local_main__451,__local_main__452,__local_main__453,__local_main__454,__local_main__455,__local_main__456,__local_main__457,__local_main__addr_%165,__local_main__459,__local_main__460,__local_main__461,__local_main__462,__local_main__463,__local_main__464,__local_main__465,__local_main__466,__local_main__467,__local_main__468,__local_main__469,__local_main__470,__local_main__471,__local_main__472,__local_main__473,__local_main__474,__local_main__475,__local_main__476,__local_main__477,__local_main__478,__local_main__479,__local_main__s22,__local_main__481,__local_main__482,__local_main__483,__local_main__484,__local_main__485,__local_main__486,__local_main__487,__local_main__488,__local_main__489,__local_main__490,__local_main__491,__local_main__492,__local_main__493,__local_main__494,__local_main__495,__local_main__496,__local_main__497,__local_main__498,__local_main__499,__local_main__500,__local_main__501,__local_main__addr_%173,__local_main__503,__local_main__504,__local_main__505,__local_main__506,__local_main__507,__local_main__508,__local_main__509,__local_main__510,__local_main__511,__local_main__512,__local_main__513,__local_main__514,__local_main__515,__local_main__516,__local_main__517,__local_main__518,__local_main__519,__local_main__520,__local_main__521,__local_main__522,__local_main__523,__local_main__524,__local_main__s23,__local_main__526,__local_main__527,__local_main__528,__local_main__529,__local_main__530,__local_main__531,__local_main__532,__local_main__533,__local_main__534,__local_main__535,__local_main__536,__local_main__537,__local_main__538,__local_main__539,__local_main__540,__local_main__541,__local_main__542,__local_main__543,__local_main__544,__local_main__545,__local_main__546,__local_main__547,__local_main__addr_%181,__local_main__549,__local_main__550,__local_main__551,__local_main__552,__local_main__553,__local_main__554,__local_main__555,__local_main__556,__local_main__557,__local_main__558,__local_main__559,__local_main__560,__local_main__561,__local_main__562,__local_main__563,__local_main__564,__local_main__565,__local_main__566,__local_main__567,__local_main__568,__local_main__569,__local_main__570,__local_main__571,__local_main__s24,__local_main__573,__local_main__574,__local_main__575,__local_main__576,__local_main__577,__local_main__578,__local_main__579,__local_main__580,__local_main__581,__local_main__582,__local_main__583,__local_main__584,__local_main__585,__local_main__586,__local_main__587,__local_main__588,__local_main__589,__local_main__590,__local_main__591,__local_main__592,__local_main__593,__local_main__594,__local_main__595 indirect=false in_cycle=false
; ext fun1 params=
; ext fun10 params=__zpabi_fun10__0_0,__zpabi_fun10__0_1 param_regs=A,X
; ext fun11 params=__zpabi_fun11__0_0,__zpabi_fun11__0_1 param_regs=A,X
; ext fun12 params=__zpabi_fun12__0_0,__zpabi_fun12__0_1 param_regs=A,X
; ext fun13 params=__zpabi_fun13__0_0,__zpabi_fun13__0_1 param_regs=A,X
; ext fun14 params=__zpabi_fun14__0_0,__zpabi_fun14__0_1 param_regs=A,X
; ext fun15 params=__zpabi_fun15__0_0,__zpabi_fun15__0_1 param_regs=A,X
; ext fun16 params=__zpabi_fun16__0_0,__zpabi_fun16__0_1 param_regs=A,X
; ext fun17 params=__zpabi_fun17__0_0,__zpabi_fun17__0_1 param_regs=A,X
; ext fun18 params=__zpabi_fun18__0_0,__zpabi_fun18__0_1 param_regs=A,X
; ext fun19 params=__zpabi_fun19__0_0,__zpabi_fun19__0_1 param_regs=A,X
; ext fun2 params=
; ext fun20 params=__zpabi_fun20__0_0,__zpabi_fun20__0_1 param_regs=A,X
; ext fun21 params=__zpabi_fun21__0_0,__zpabi_fun21__0_1 param_regs=A,X
; ext fun22 params=__zpabi_fun22__0_0,__zpabi_fun22__0_1 param_regs=A,X
; ext fun23 params=__zpabi_fun23__0_0,__zpabi_fun23__0_1 param_regs=A,X
; ext fun24 params=__zpabi_fun24__0_0,__zpabi_fun24__0_1 param_regs=A,X
; ext fun3 params=
; ext fun4 params=__zpabi_fun4__0_0,__zpabi_fun4__0_1 param_regs=A,X
; ext fun5 params=__zpabi_fun5__0_0,__zpabi_fun5__0_1 param_regs=A,X
; ext fun6 params=__zpabi_fun6__0_0,__zpabi_fun6__0_1 param_regs=A,X
; ext fun7 params=__zpabi_fun7__0_0,__zpabi_fun7__0_1 param_regs=A,X
; ext fun8 params=__zpabi_fun8__0_0,__zpabi_fun8__0_1 param_regs=A,X
; ext fun9 params=__zpabi_fun9__0_0,__zpabi_fun9__0_1 param_regs=A,X
; ext memcmp params=__zpabi_memcmp__s1_0,__zpabi_memcmp__s1_1,__zpabi_memcmp__s2_0,__zpabi_memcmp__s2_1,__zpabi_memcmp__n_0,__zpabi_memcmp__n_1,__zpabi_memcmp__n_2,__zpabi_memcmp__n_3 param_regs=A,X,,,,,,
; call main -> fun1
; call main -> fun10
; call main -> fun11
; call main -> fun12
; call main -> fun13
; call main -> fun14
; call main -> fun15
; call main -> fun16
; call main -> fun17
; call main -> fun18
; call main -> fun19
; call main -> fun2
; call main -> fun20
; call main -> fun21
; call main -> fun22
; call main -> fun23
; call main -> fun24
; call main -> fun3
; call main -> fun4
; call main -> fun5
; call main -> fun6
; call main -> fun7
; call main -> fun8
; call main -> fun9
; call main -> memcmp
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item globvar_1 section=.bss local=false zero=true
; item globvar_2 section=.data local=false zero=false
; item globvar_3 section=.data local=false zero=false
; item globvar_4 section=.data local=false zero=false
; item globvar_5 section=.data local=false zero=false
; item globvar_6 section=.data local=false zero=false
; item globvar_7 section=.data local=false zero=false
; item globvar_8 section=.data local=false zero=false
; item globvar_9 section=.data local=false zero=false
; item globvar_10 section=.data local=false zero=false
; item globvar_11 section=.data local=false zero=false
; item globvar_12 section=.data local=false zero=false
; item globvar_13 section=.data local=false zero=false
; item globvar_14 section=.data local=false zero=false
; item globvar_15 section=.data local=false zero=false
; item globvar_16 section=.data local=false zero=false
; item globvar_17 section=.data local=false zero=false
; item globvar_18 section=.data local=false zero=false
; item globvar_19 section=.data local=false zero=false
; item globvar_20 section=.data local=false zero=false
; item globvar_21 section=.data local=false zero=false
; item globvar_22 section=.data local=false zero=false
; item globvar_23 section=.data local=false zero=false
; item globvar_24 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   JSR   fun1
   STA   __local_main__s1
   LDA   #<globvar_1
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_1
   STA   __zpabi_memcmp__s2_1
   LDA   #$01
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s1
   LDA   #<__local_main__s1
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@0
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   JSR   fun2
   STA   __local_main__s2
   STX   __local_main__s2+1
   LDA   #<globvar_2
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_2
   STA   __zpabi_memcmp__s2_1
   LDA   #$02
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s2
   LDA   #<__local_main__s2
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@1
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   JSR   fun3
   STY   __local_main__s3+2
   STX   __local_main__s3+1
   STA   __local_main__s3
   LDA   #<globvar_3
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_3
   STA   __zpabi_memcmp__s2_1
   LDA   #$03
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s3
   LDA   #<__local_main__s3
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@2
   LDX   #$00
   LDA   #$03
   RTS
.if_end@2:
   LDX   #>__local_main__addr_%21
   LDA   #<__local_main__addr_%21
   JSR   fun4
   LDA   __local_main__addr_%21
   STA   __local_main__s4
   LDA   __local_main__addr_%21+1
   STA   __local_main__s4+1
   LDA   __local_main__addr_%21+2
   STA   __local_main__s4+2
   LDA   __local_main__addr_%21+3
   STA   __local_main__s4+3
   LDA   #<globvar_4
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_4
   STA   __zpabi_memcmp__s2_1
   LDA   #$04
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s4
   LDA   #<__local_main__s4
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@3
   LDX   #$00
   LDA   #$04
   RTS
.if_end@3:
   LDX   #>__local_main__addr_%29
   LDA   #<__local_main__addr_%29
   JSR   fun5
   LDA   __local_main__addr_%29
   STA   __local_main__s5
   LDA   __local_main__addr_%29+1
   STA   __local_main__s5+1
   LDA   __local_main__addr_%29+2
   STA   __local_main__s5+2
   LDA   __local_main__addr_%29+3
   STA   __local_main__s5+3
   LDA   __local_main__addr_%29+4
   STA   __local_main__s5+4
   LDA   #<globvar_5
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_5
   STA   __zpabi_memcmp__s2_1
   LDA   #$05
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s5
   LDA   #<__local_main__s5
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@4
   LDX   #$00
   LDA   #$05
   RTS
.if_end@4:
   LDX   #>__local_main__addr_%37
   LDA   #<__local_main__addr_%37
   JSR   fun6
   LDA   __local_main__addr_%37
   STA   __local_main__s6
   LDA   __local_main__addr_%37+1
   STA   __local_main__s6+1
   LDA   __local_main__addr_%37+2
   STA   __local_main__s6+2
   LDA   __local_main__addr_%37+3
   STA   __local_main__s6+3
   LDA   __local_main__addr_%37+4
   STA   __local_main__s6+4
   LDA   __local_main__addr_%37+5
   STA   __local_main__s6+5
   LDA   #<globvar_6
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_6
   STA   __zpabi_memcmp__s2_1
   LDA   #$06
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s6
   LDA   #<__local_main__s6
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@5
   LDX   #$00
   LDA   #$06
   RTS
.if_end@5:
   LDX   #>__local_main__addr_%45
   LDA   #<__local_main__addr_%45
   JSR   fun7
   LDA   __local_main__addr_%45
   STA   __local_main__s7
   LDA   __local_main__addr_%45+1
   STA   __local_main__s7+1
   LDA   __local_main__addr_%45+2
   STA   __local_main__s7+2
   LDA   __local_main__addr_%45+3
   STA   __local_main__s7+3
   LDA   __local_main__addr_%45+4
   STA   __local_main__s7+4
   LDA   __local_main__addr_%45+5
   STA   __local_main__s7+5
   LDA   __local_main__addr_%45+6
   STA   __local_main__s7+6
   LDA   #<globvar_7
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_7
   STA   __zpabi_memcmp__s2_1
   LDA   #$07
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s7
   LDA   #<__local_main__s7
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@6
   LDX   #$00
   LDA   #$07
   RTS
.if_end@6:
   LDX   #>__local_main__addr_%53
   LDA   #<__local_main__addr_%53
   JSR   fun8
   LDA   __local_main__addr_%53
   STA   __local_main__s8
   LDA   __local_main__addr_%53+1
   STA   __local_main__s8+1
   LDA   __local_main__addr_%53+2
   STA   __local_main__s8+2
   LDA   __local_main__addr_%53+3
   STA   __local_main__s8+3
   LDA   __local_main__addr_%53+4
   STA   __local_main__s8+4
   LDA   __local_main__addr_%53+5
   STA   __local_main__s8+5
   LDA   __local_main__addr_%53+6
   STA   __local_main__s8+6
   LDA   __local_main__addr_%53+7
   STA   __local_main__s8+7
   LDA   #<globvar_8
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_8
   STA   __zpabi_memcmp__s2_1
   LDA   #$08
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s8
   LDA   #<__local_main__s8
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@7
   LDX   #$00
   LDA   #$08
   RTS
.if_end@7:
   LDX   #>__local_main__addr_%61
   LDA   #<__local_main__addr_%61
   JSR   fun9
   LDA   __local_main__addr_%61
   STA   __local_main__s9
   LDA   __local_main__addr_%61+1
   STA   __local_main__s9+1
   LDA   __local_main__addr_%61+2
   STA   __local_main__s9+2
   LDA   __local_main__addr_%61+3
   STA   __local_main__s9+3
   LDA   __local_main__addr_%61+4
   STA   __local_main__s9+4
   LDA   __local_main__addr_%61+5
   STA   __local_main__s9+5
   LDA   __local_main__addr_%61+6
   STA   __local_main__s9+6
   LDA   __local_main__addr_%61+7
   STA   __local_main__s9+7
   LDA   __local_main__addr_%61+8
   STA   __local_main__s9+8
   LDA   #<globvar_9
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_9
   STA   __zpabi_memcmp__s2_1
   LDA   #$09
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s9
   LDA   #<__local_main__s9
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@8
   LDX   #$00
   LDA   #$09
   RTS
.if_end@8:
   LDX   #>__local_main__addr_%69
   LDA   #<__local_main__addr_%69
   JSR   fun10
   LDA   __local_main__addr_%69
   STA   __local_main__s10
   LDA   __local_main__addr_%69+1
   STA   __local_main__s10+1
   LDA   __local_main__addr_%69+2
   STA   __local_main__s10+2
   LDA   __local_main__addr_%69+3
   STA   __local_main__s10+3
   LDA   __local_main__addr_%69+4
   STA   __local_main__s10+4
   LDA   __local_main__addr_%69+5
   STA   __local_main__s10+5
   LDA   __local_main__addr_%69+6
   STA   __local_main__s10+6
   LDA   __local_main__addr_%69+7
   STA   __local_main__s10+7
   LDA   __local_main__addr_%69+8
   STA   __local_main__s10+8
   LDA   __local_main__addr_%69+9
   STA   __local_main__s10+9
   LDA   #<globvar_10
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_10
   STA   __zpabi_memcmp__s2_1
   LDA   #$0A
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s10
   LDA   #<__local_main__s10
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@9
   LDX   #$00
   LDA   #$0A
   RTS
.if_end@9:
   LDX   #>__local_main__addr_%77
   LDA   #<__local_main__addr_%77
   JSR   fun11
   LDA   __local_main__addr_%77
   STA   __local_main__s11
   LDA   __local_main__addr_%77+1
   STA   __local_main__s11+1
   LDA   __local_main__addr_%77+2
   STA   __local_main__s11+2
   LDA   __local_main__addr_%77+3
   STA   __local_main__s11+3
   LDA   __local_main__addr_%77+4
   STA   __local_main__s11+4
   LDA   __local_main__addr_%77+5
   STA   __local_main__s11+5
   LDA   __local_main__addr_%77+6
   STA   __local_main__s11+6
   LDA   __local_main__addr_%77+7
   STA   __local_main__s11+7
   LDA   __local_main__addr_%77+8
   STA   __local_main__s11+8
   LDA   __local_main__addr_%77+9
   STA   __local_main__s11+9
   LDA   __local_main__addr_%77+10
   STA   __local_main__s11+10
   LDA   #<globvar_11
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_11
   STA   __zpabi_memcmp__s2_1
   LDA   #$0B
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s11
   LDA   #<__local_main__s11
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@10
   LDX   #$00
   LDA   #$0B
   RTS
.if_end@10:
   LDX   #>__local_main__addr_%85
   LDA   #<__local_main__addr_%85
   JSR   fun12
   LDA   __local_main__addr_%85
   STA   __local_main__s12
   LDA   __local_main__addr_%85+1
   STA   __local_main__s12+1
   LDA   __local_main__addr_%85+2
   STA   __local_main__s12+2
   LDA   __local_main__addr_%85+3
   STA   __local_main__s12+3
   LDA   __local_main__addr_%85+4
   STA   __local_main__s12+4
   LDA   __local_main__addr_%85+5
   STA   __local_main__s12+5
   LDA   __local_main__addr_%85+6
   STA   __local_main__s12+6
   LDA   __local_main__addr_%85+7
   STA   __local_main__s12+7
   LDA   __local_main__addr_%85+8
   STA   __local_main__s12+8
   LDA   __local_main__addr_%85+9
   STA   __local_main__s12+9
   LDA   __local_main__addr_%85+10
   STA   __local_main__s12+10
   LDA   __local_main__addr_%85+11
   STA   __local_main__s12+11
   LDA   #<globvar_12
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_12
   STA   __zpabi_memcmp__s2_1
   LDA   #$0C
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s12
   LDA   #<__local_main__s12
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@11
   LDX   #$00
   LDA   #$0C
   RTS
.if_end@11:
   LDX   #>__local_main__addr_%93
   LDA   #<__local_main__addr_%93
   JSR   fun13
   LDA   __local_main__addr_%93
   STA   __local_main__s13
   LDA   __local_main__addr_%93+1
   STA   __local_main__s13+1
   LDA   __local_main__addr_%93+2
   STA   __local_main__s13+2
   LDA   __local_main__addr_%93+3
   STA   __local_main__s13+3
   LDA   __local_main__addr_%93+4
   STA   __local_main__s13+4
   LDA   __local_main__addr_%93+5
   STA   __local_main__s13+5
   LDA   __local_main__addr_%93+6
   STA   __local_main__s13+6
   LDA   __local_main__addr_%93+7
   STA   __local_main__s13+7
   LDA   __local_main__addr_%93+8
   STA   __local_main__s13+8
   LDA   __local_main__addr_%93+9
   STA   __local_main__s13+9
   LDA   __local_main__addr_%93+10
   STA   __local_main__s13+10
   LDA   __local_main__addr_%93+11
   STA   __local_main__s13+11
   LDA   __local_main__addr_%93+12
   STA   __local_main__s13+12
   LDA   #<globvar_13
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_13
   STA   __zpabi_memcmp__s2_1
   LDA   #$0D
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s13
   LDA   #<__local_main__s13
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@12
   LDX   #$00
   LDA   #$0D
   RTS
.if_end@12:
   LDX   #>__local_main__addr_%101
   LDA   #<__local_main__addr_%101
   JSR   fun14
   LDA   __local_main__addr_%101
   STA   __local_main__s14
   LDA   __local_main__addr_%101+1
   STA   __local_main__s14+1
   LDA   __local_main__addr_%101+2
   STA   __local_main__s14+2
   LDA   __local_main__addr_%101+3
   STA   __local_main__s14+3
   LDA   __local_main__addr_%101+4
   STA   __local_main__s14+4
   LDA   __local_main__addr_%101+5
   STA   __local_main__s14+5
   LDA   __local_main__addr_%101+6
   STA   __local_main__s14+6
   LDA   __local_main__addr_%101+7
   STA   __local_main__s14+7
   LDA   __local_main__addr_%101+8
   STA   __local_main__s14+8
   LDA   __local_main__addr_%101+9
   STA   __local_main__s14+9
   LDA   __local_main__addr_%101+10
   STA   __local_main__s14+10
   LDA   __local_main__addr_%101+11
   STA   __local_main__s14+11
   LDA   __local_main__addr_%101+12
   STA   __local_main__s14+12
   LDA   __local_main__addr_%101+13
   STA   __local_main__s14+13
   LDA   #<globvar_14
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_14
   STA   __zpabi_memcmp__s2_1
   LDA   #$0E
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s14
   LDA   #<__local_main__s14
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@13
   LDX   #$00
   LDA   #$0E
   RTS
.if_end@13:
   LDX   #>__local_main__addr_%109
   LDA   #<__local_main__addr_%109
   JSR   fun15
   LDA   __local_main__addr_%109
   STA   __local_main__s15
   LDA   __local_main__addr_%109+1
   STA   __local_main__s15+1
   LDA   __local_main__addr_%109+2
   STA   __local_main__s15+2
   LDA   __local_main__addr_%109+3
   STA   __local_main__s15+3
   LDA   __local_main__addr_%109+4
   STA   __local_main__s15+4
   LDA   __local_main__addr_%109+5
   STA   __local_main__s15+5
   LDA   __local_main__addr_%109+6
   STA   __local_main__s15+6
   LDA   __local_main__addr_%109+7
   STA   __local_main__s15+7
   LDA   __local_main__addr_%109+8
   STA   __local_main__s15+8
   LDA   __local_main__addr_%109+9
   STA   __local_main__s15+9
   LDA   __local_main__addr_%109+10
   STA   __local_main__s15+10
   LDA   __local_main__addr_%109+11
   STA   __local_main__s15+11
   LDA   __local_main__addr_%109+12
   STA   __local_main__s15+12
   LDA   __local_main__addr_%109+13
   STA   __local_main__s15+13
   LDA   __local_main__addr_%109+14
   STA   __local_main__s15+14
   LDA   #<globvar_15
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_15
   STA   __zpabi_memcmp__s2_1
   LDA   #$0F
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s15
   LDA   #<__local_main__s15
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@14
   LDX   #$00
   LDA   #$0F
   RTS
.if_end@14:
   LDX   #>__local_main__addr_%117
   LDA   #<__local_main__addr_%117
   JSR   fun16
   LDA   __local_main__addr_%117
   STA   __local_main__s16
   LDA   __local_main__addr_%117+1
   STA   __local_main__s16+1
   LDA   __local_main__addr_%117+2
   STA   __local_main__s16+2
   LDA   __local_main__addr_%117+3
   STA   __local_main__s16+3
   LDA   __local_main__addr_%117+4
   STA   __local_main__s16+4
   LDA   __local_main__addr_%117+5
   STA   __local_main__s16+5
   LDA   __local_main__addr_%117+6
   STA   __local_main__s16+6
   LDA   __local_main__addr_%117+7
   STA   __local_main__s16+7
   LDA   __local_main__addr_%117+8
   STA   __local_main__s16+8
   LDA   __local_main__addr_%117+9
   STA   __local_main__s16+9
   LDA   __local_main__addr_%117+10
   STA   __local_main__s16+10
   LDA   __local_main__addr_%117+11
   STA   __local_main__s16+11
   LDA   __local_main__addr_%117+12
   STA   __local_main__s16+12
   LDA   __local_main__addr_%117+13
   STA   __local_main__s16+13
   LDA   __local_main__addr_%117+14
   STA   __local_main__s16+14
   LDA   __local_main__addr_%117+15
   STA   __local_main__s16+15
   LDA   #<globvar_16
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_16
   STA   __zpabi_memcmp__s2_1
   LDA   #$10
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s16
   LDA   #<__local_main__s16
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@15
   LDX   #$00
   LDA   #$10
   RTS
.if_end@15:
   LDX   #>__local_main__addr_%125
   LDA   #<__local_main__addr_%125
   JSR   fun17
   LDA   __local_main__addr_%125
   STA   __local_main__s17
   LDA   __local_main__addr_%125+1
   STA   __local_main__s17+1
   LDA   __local_main__addr_%125+2
   STA   __local_main__s17+2
   LDA   __local_main__addr_%125+3
   STA   __local_main__s17+3
   LDA   __local_main__addr_%125+4
   STA   __local_main__s17+4
   LDA   __local_main__addr_%125+5
   STA   __local_main__s17+5
   LDA   __local_main__addr_%125+6
   STA   __local_main__s17+6
   LDA   __local_main__addr_%125+7
   STA   __local_main__s17+7
   LDA   __local_main__addr_%125+8
   STA   __local_main__s17+8
   LDA   __local_main__addr_%125+9
   STA   __local_main__s17+9
   LDA   __local_main__addr_%125+10
   STA   __local_main__s17+10
   LDA   __local_main__addr_%125+11
   STA   __local_main__s17+11
   LDA   __local_main__addr_%125+12
   STA   __local_main__s17+12
   LDA   __local_main__addr_%125+13
   STA   __local_main__s17+13
   LDA   __local_main__addr_%125+14
   STA   __local_main__s17+14
   LDA   __local_main__addr_%125+15
   STA   __local_main__s17+15
   LDA   __local_main__addr_%125+16
   STA   __local_main__s17+16
   LDA   #<globvar_17
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_17
   STA   __zpabi_memcmp__s2_1
   LDA   #$11
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s17
   LDA   #<__local_main__s17
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@16
   LDX   #$00
   LDA   #$11
   RTS
.if_end@16:
   LDX   #>__local_main__addr_%133
   LDA   #<__local_main__addr_%133
   JSR   fun18
   LDA   __local_main__addr_%133
   STA   __local_main__s18
   LDA   __local_main__addr_%133+1
   STA   __local_main__s18+1
   LDA   __local_main__addr_%133+2
   STA   __local_main__s18+2
   LDA   __local_main__addr_%133+3
   STA   __local_main__s18+3
   LDA   __local_main__addr_%133+4
   STA   __local_main__s18+4
   LDA   __local_main__addr_%133+5
   STA   __local_main__s18+5
   LDA   __local_main__addr_%133+6
   STA   __local_main__s18+6
   LDA   __local_main__addr_%133+7
   STA   __local_main__s18+7
   LDA   __local_main__addr_%133+8
   STA   __local_main__s18+8
   LDA   __local_main__addr_%133+9
   STA   __local_main__s18+9
   LDA   __local_main__addr_%133+10
   STA   __local_main__s18+10
   LDA   __local_main__addr_%133+11
   STA   __local_main__s18+11
   LDA   __local_main__addr_%133+12
   STA   __local_main__s18+12
   LDA   __local_main__addr_%133+13
   STA   __local_main__s18+13
   LDA   __local_main__addr_%133+14
   STA   __local_main__s18+14
   LDA   __local_main__addr_%133+15
   STA   __local_main__s18+15
   LDA   __local_main__addr_%133+16
   STA   __local_main__s18+16
   LDA   __local_main__addr_%133+17
   STA   __local_main__s18+17
   LDA   #<globvar_18
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_18
   STA   __zpabi_memcmp__s2_1
   LDA   #$12
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s18
   LDA   #<__local_main__s18
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@17
   LDX   #$00
   LDA   #$12
   RTS
.if_end@17:
   LDX   #>__local_main__addr_%141
   LDA   #<__local_main__addr_%141
   JSR   fun19
   LDA   __local_main__addr_%141
   STA   __local_main__s19
   LDA   __local_main__addr_%141+1
   STA   __local_main__s19+1
   LDA   __local_main__addr_%141+2
   STA   __local_main__s19+2
   LDA   __local_main__addr_%141+3
   STA   __local_main__s19+3
   LDA   __local_main__addr_%141+4
   STA   __local_main__s19+4
   LDA   __local_main__addr_%141+5
   STA   __local_main__s19+5
   LDA   __local_main__addr_%141+6
   STA   __local_main__s19+6
   LDA   __local_main__addr_%141+7
   STA   __local_main__s19+7
   LDA   __local_main__addr_%141+8
   STA   __local_main__s19+8
   LDA   __local_main__addr_%141+9
   STA   __local_main__s19+9
   LDA   __local_main__addr_%141+10
   STA   __local_main__s19+10
   LDA   __local_main__addr_%141+11
   STA   __local_main__s19+11
   LDA   __local_main__addr_%141+12
   STA   __local_main__s19+12
   LDA   __local_main__addr_%141+13
   STA   __local_main__s19+13
   LDA   __local_main__addr_%141+14
   STA   __local_main__s19+14
   LDA   __local_main__addr_%141+15
   STA   __local_main__s19+15
   LDA   __local_main__addr_%141+16
   STA   __local_main__s19+16
   LDA   __local_main__addr_%141+17
   STA   __local_main__s19+17
   LDA   __local_main__addr_%141+18
   STA   __local_main__s19+18
   LDA   #<globvar_19
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_19
   STA   __zpabi_memcmp__s2_1
   LDA   #$13
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s19
   LDA   #<__local_main__s19
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@18
   LDX   #$00
   LDA   #$13
   RTS
.if_end@18:
   LDX   #>__local_main__addr_%149
   LDA   #<__local_main__addr_%149
   JSR   fun20
   LDA   __local_main__addr_%149
   STA   __local_main__s20
   LDA   __local_main__addr_%149+1
   STA   __local_main__s20+1
   LDA   __local_main__addr_%149+2
   STA   __local_main__s20+2
   LDA   __local_main__addr_%149+3
   STA   __local_main__s20+3
   LDA   __local_main__addr_%149+4
   STA   __local_main__s20+4
   LDA   __local_main__addr_%149+5
   STA   __local_main__s20+5
   LDA   __local_main__addr_%149+6
   STA   __local_main__s20+6
   LDA   __local_main__addr_%149+7
   STA   __local_main__s20+7
   LDA   __local_main__addr_%149+8
   STA   __local_main__s20+8
   LDA   __local_main__addr_%149+9
   STA   __local_main__s20+9
   LDA   __local_main__addr_%149+10
   STA   __local_main__s20+10
   LDA   __local_main__addr_%149+11
   STA   __local_main__s20+11
   LDA   __local_main__addr_%149+12
   STA   __local_main__s20+12
   LDA   __local_main__addr_%149+13
   STA   __local_main__s20+13
   LDA   __local_main__addr_%149+14
   STA   __local_main__s20+14
   LDA   __local_main__addr_%149+15
   STA   __local_main__s20+15
   LDA   __local_main__addr_%149+16
   STA   __local_main__s20+16
   LDA   __local_main__addr_%149+17
   STA   __local_main__s20+17
   LDA   __local_main__addr_%149+18
   STA   __local_main__s20+18
   LDA   __local_main__addr_%149+19
   STA   __local_main__s20+19
   LDA   #<globvar_20
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_20
   STA   __zpabi_memcmp__s2_1
   LDA   #$14
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s20
   LDA   #<__local_main__s20
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@19
   LDX   #$00
   LDA   #$14
   RTS
.if_end@19:
   LDX   #>__local_main__addr_%157
   LDA   #<__local_main__addr_%157
   JSR   fun21
   LDA   __local_main__addr_%157
   STA   __local_main__s21
   LDA   __local_main__addr_%157+1
   STA   __local_main__s21+1
   LDA   __local_main__addr_%157+2
   STA   __local_main__s21+2
   LDA   __local_main__addr_%157+3
   STA   __local_main__s21+3
   LDA   __local_main__addr_%157+4
   STA   __local_main__s21+4
   LDA   __local_main__addr_%157+5
   STA   __local_main__s21+5
   LDA   __local_main__addr_%157+6
   STA   __local_main__s21+6
   LDA   __local_main__addr_%157+7
   STA   __local_main__s21+7
   LDA   __local_main__addr_%157+8
   STA   __local_main__s21+8
   LDA   __local_main__addr_%157+9
   STA   __local_main__s21+9
   LDA   __local_main__addr_%157+10
   STA   __local_main__s21+10
   LDA   __local_main__addr_%157+11
   STA   __local_main__s21+11
   LDA   __local_main__addr_%157+12
   STA   __local_main__s21+12
   LDA   __local_main__addr_%157+13
   STA   __local_main__s21+13
   LDA   __local_main__addr_%157+14
   STA   __local_main__s21+14
   LDA   __local_main__addr_%157+15
   STA   __local_main__s21+15
   LDA   __local_main__addr_%157+16
   STA   __local_main__s21+16
   LDA   __local_main__addr_%157+17
   STA   __local_main__s21+17
   LDA   __local_main__addr_%157+18
   STA   __local_main__s21+18
   LDA   __local_main__addr_%157+19
   STA   __local_main__s21+19
   LDA   __local_main__addr_%157+20
   STA   __local_main__s21+20
   LDA   #<globvar_21
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_21
   STA   __zpabi_memcmp__s2_1
   LDA   #$15
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s21
   LDA   #<__local_main__s21
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@20
   LDX   #$00
   LDA   #$15
   RTS
.if_end@20:
   LDX   #>__local_main__addr_%165
   LDA   #<__local_main__addr_%165
   JSR   fun22
   LDA   __local_main__addr_%165
   STA   __local_main__s22
   LDA   __local_main__addr_%165+1
   STA   __local_main__s22+1
   LDA   __local_main__addr_%165+2
   STA   __local_main__s22+2
   LDA   __local_main__addr_%165+3
   STA   __local_main__s22+3
   LDA   __local_main__addr_%165+4
   STA   __local_main__s22+4
   LDA   __local_main__addr_%165+5
   STA   __local_main__s22+5
   LDA   __local_main__addr_%165+6
   STA   __local_main__s22+6
   LDA   __local_main__addr_%165+7
   STA   __local_main__s22+7
   LDA   __local_main__addr_%165+8
   STA   __local_main__s22+8
   LDA   __local_main__addr_%165+9
   STA   __local_main__s22+9
   LDA   __local_main__addr_%165+10
   STA   __local_main__s22+10
   LDA   __local_main__addr_%165+11
   STA   __local_main__s22+11
   LDA   __local_main__addr_%165+12
   STA   __local_main__s22+12
   LDA   __local_main__addr_%165+13
   STA   __local_main__s22+13
   LDA   __local_main__addr_%165+14
   STA   __local_main__s22+14
   LDA   __local_main__addr_%165+15
   STA   __local_main__s22+15
   LDA   __local_main__addr_%165+16
   STA   __local_main__s22+16
   LDA   __local_main__addr_%165+17
   STA   __local_main__s22+17
   LDA   __local_main__addr_%165+18
   STA   __local_main__s22+18
   LDA   __local_main__addr_%165+19
   STA   __local_main__s22+19
   LDA   __local_main__addr_%165+20
   STA   __local_main__s22+20
   LDA   __local_main__addr_%165+21
   STA   __local_main__s22+21
   LDA   #<globvar_22
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_22
   STA   __zpabi_memcmp__s2_1
   LDA   #$16
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s22
   LDA   #<__local_main__s22
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@21
   LDX   #$00
   LDA   #$16
   RTS
.if_end@21:
   LDX   #>__local_main__addr_%173
   LDA   #<__local_main__addr_%173
   JSR   fun23
   LDA   __local_main__addr_%173
   STA   __local_main__s23
   LDA   __local_main__addr_%173+1
   STA   __local_main__s23+1
   LDA   __local_main__addr_%173+2
   STA   __local_main__s23+2
   LDA   __local_main__addr_%173+3
   STA   __local_main__s23+3
   LDA   __local_main__addr_%173+4
   STA   __local_main__s23+4
   LDA   __local_main__addr_%173+5
   STA   __local_main__s23+5
   LDA   __local_main__addr_%173+6
   STA   __local_main__s23+6
   LDA   __local_main__addr_%173+7
   STA   __local_main__s23+7
   LDA   __local_main__addr_%173+8
   STA   __local_main__s23+8
   LDA   __local_main__addr_%173+9
   STA   __local_main__s23+9
   LDA   __local_main__addr_%173+10
   STA   __local_main__s23+10
   LDA   __local_main__addr_%173+11
   STA   __local_main__s23+11
   LDA   __local_main__addr_%173+12
   STA   __local_main__s23+12
   LDA   __local_main__addr_%173+13
   STA   __local_main__s23+13
   LDA   __local_main__addr_%173+14
   STA   __local_main__s23+14
   LDA   __local_main__addr_%173+15
   STA   __local_main__s23+15
   LDA   __local_main__addr_%173+16
   STA   __local_main__s23+16
   LDA   __local_main__addr_%173+17
   STA   __local_main__s23+17
   LDA   __local_main__addr_%173+18
   STA   __local_main__s23+18
   LDA   __local_main__addr_%173+19
   STA   __local_main__s23+19
   LDA   __local_main__addr_%173+20
   STA   __local_main__s23+20
   LDA   __local_main__addr_%173+21
   STA   __local_main__s23+21
   LDA   __local_main__addr_%173+22
   STA   __local_main__s23+22
   LDA   #<globvar_23
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_23
   STA   __zpabi_memcmp__s2_1
   LDA   #$17
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s23
   LDA   #<__local_main__s23
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@22
   LDX   #$00
   LDA   #$17
   RTS
.if_end@22:
   LDX   #>__local_main__addr_%181
   LDA   #<__local_main__addr_%181
   JSR   fun24
   LDA   __local_main__addr_%181
   STA   __local_main__s24
   LDA   __local_main__addr_%181+1
   STA   __local_main__s24+1
   LDA   __local_main__addr_%181+2
   STA   __local_main__s24+2
   LDA   __local_main__addr_%181+3
   STA   __local_main__s24+3
   LDA   __local_main__addr_%181+4
   STA   __local_main__s24+4
   LDA   __local_main__addr_%181+5
   STA   __local_main__s24+5
   LDA   __local_main__addr_%181+6
   STA   __local_main__s24+6
   LDA   __local_main__addr_%181+7
   STA   __local_main__s24+7
   LDA   __local_main__addr_%181+8
   STA   __local_main__s24+8
   LDA   __local_main__addr_%181+9
   STA   __local_main__s24+9
   LDA   __local_main__addr_%181+10
   STA   __local_main__s24+10
   LDA   __local_main__addr_%181+11
   STA   __local_main__s24+11
   LDA   __local_main__addr_%181+12
   STA   __local_main__s24+12
   LDA   __local_main__addr_%181+13
   STA   __local_main__s24+13
   LDA   __local_main__addr_%181+14
   STA   __local_main__s24+14
   LDA   __local_main__addr_%181+15
   STA   __local_main__s24+15
   LDA   __local_main__addr_%181+16
   STA   __local_main__s24+16
   LDA   __local_main__addr_%181+17
   STA   __local_main__s24+17
   LDA   __local_main__addr_%181+18
   STA   __local_main__s24+18
   LDA   __local_main__addr_%181+19
   STA   __local_main__s24+19
   LDA   __local_main__addr_%181+20
   STA   __local_main__s24+20
   LDA   __local_main__addr_%181+21
   STA   __local_main__s24+21
   LDA   __local_main__addr_%181+22
   STA   __local_main__s24+22
   LDA   __local_main__addr_%181+23
   STA   __local_main__s24+23
   LDA   #<globvar_24
   STA   __zpabi_memcmp__s2_0
   LDA   #>globvar_24
   STA   __zpabi_memcmp__s2_1
   LDA   #$18
   STA   __zpabi_memcmp__n_0
   JSR   main@run0
   LDX   #>__local_main__s24
   LDA   #<__local_main__s24
   JSR   memcmp
   STX   __local_main__0
   ORA   __local_main__0
   BEQ   .if_end@23
   LDX   #$00
   LDA   #$18
   RTS
.if_end@23:
   TAX
   TXA
   RTS

main@run0:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_memcmp__n_1
   STA   __zpabi_memcmp__n_2
   STA   __zpabi_memcmp__n_3
   RTS

globvar_1:
   DS.B  1

globvar_2:
   DC.B  $01, $02

globvar_3:
   DC.B  $03, $04, $05

globvar_4:
   DC.B  $06, $07, $08, $09

globvar_5:
   DC.B  $0A, $0B, $0C, $0D, $0E

globvar_6:
   DC.B  $0F, $10, $11, $12, $13, $14

globvar_7:
   DC.B  $15, $16, $17, $18, $19, $1A, $1B

globvar_8:
   DC.B  $1C, $1D, $1E, $1F, $20, $21, $22, $23

globvar_9:
   DC.B  $24, $25, $26, $27, $28, $29, $2A, $2B, $2C

globvar_10:
   DC.B  $2D, $2E, $2F, $30, $31, $32, $33, $34, $35, $36

globvar_11:
   DC.B  $37, $38, $39, $3A, $3B, $3C, $3D, $3E, $3F, $40, $41

globvar_12:
   DC.B  $42, $43, $44, $45, $46, $47, $48, $49, $4A, $4B, $4C, $4D

globvar_13:
   DC.B  $4E, $4F, $50, $51, $52, $53, $54, $55, $56, $57, $58, $59, $5A

globvar_14:
   DC.B  $5B, $5C, $5D, $5E, $5F, $60, $61, $62, $63, $64, $65, $66, $67, $68

globvar_15:
   DC.B  $69, $6A, $6B, $6C, $6D, $6E, $6F, $70, $71, $72, $73, $74, $75, $76, $77

globvar_16:
   DC.B  $78, $79, $7A, $7B, $7C, $7D, $7E, $7F, $80, $81, $82, $83, $84, $85, $86, $87

globvar_17:
   DC.B  $88, $89, $8A, $8B, $8C, $8D, $8E, $8F, $90, $91, $92, $93, $94, $95, $96, $97
   DC.B  $98

globvar_18:
   DC.B  $99, $9A, $9B, $9C, $9D, $9E, $9F, $A0, $A1, $A2, $A3, $A4, $A5, $A6, $A7, $A8
   DC.B  $A9, $AA

globvar_19:
   DC.B  $AB, $AC, $AD, $AE, $AF, $B0, $B1, $B2, $B3, $B4, $B5, $B6, $B7, $B8, $B9, $BA
   DC.B  $BB, $BC, $BD

globvar_20:
   DC.B  $BE, $BF, $C0, $C1, $C2, $C3, $C4, $C5, $C6, $C7, $C8, $C9, $CA, $CB, $CC, $CD
   DC.B  $CE, $CF, $D0, $D1

globvar_21:
   DC.B  $D2, $D3, $D4, $D5, $D6, $D7, $D8, $D9, $DA, $DB, $DC, $DD, $DE, $DF, $E0, $E1
   DC.B  $E2, $E3, $E4, $E5, $E6

globvar_22:
   DC.B  $E7, $E8, $E9, $EA, $EB, $EC, $ED, $EE, $EF, $F0, $F1, $F2, $F3, $F4, $F5, $F6
   DC.B  $F7, $F8, $F9, $FA, $FB, $FC

globvar_23:
   DC.B  $FD, $FE, $FF, $00, $01, $02, $03, $04, $05, $06, $07, $08, $09, $0A, $0B, $0C
   DC.B  $0D, $0E, $0F, $10, $11, $12, $13

globvar_24:
   DC.B  $14, $15, $16, $17, $18, $19, $1A, $1B, $1C, $1D, $1E, $1F, $20, $21, $22, $23
   DC.B  $24, $25, $26, $27, $28, $29, $2A, $2B
