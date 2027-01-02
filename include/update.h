#ifndef __UPDATE_H
#define __UPDATE_H

/*
 * Type definitions
 */

typedef struct {
    unsigned char field_00;
    unsigned char field_01;
    unsigned char field_02;
    unsigned char field_03;
    unsigned char field_04;
    unsigned char field_05;
    unsigned char field_06;
    unsigned char field_07;
    unsigned char field_08[8];
    unsigned char *entryPointers[1];
} TextResourceHeader;

typedef struct {
    short field_00; // 0x00
    short field_02; // 0x02
    int field_04;   // 0x04
} SoundResourceEntry;

typedef struct {
    Vector3D field_00;          // 0x00
    unsigned char pad_0C[0x0C];
    Vector3D position;          // 0x18
    unsigned char pad_24[0x0C];
    Vector3D field_30;          // 0x30
    unsigned char pad_3C[6];
    unsigned char field_42;     // 0x42
    unsigned char pad_43;
} CameraRecord;                 // 0x44

typedef struct {
    Vector3D position;          // 0x00
    Vector3D offset;            // 0x0C
    short field_18;             // 0x18
    unsigned char pad_1A[2];    // 0x1A
    Vector3D cameraStart;       // 0x1C
    Vector3D cameraEnd;         // 0x28
    short cameraRotationZ;      // 0x34
    short angle;                // 0x36
    int angleDistance;          // 0x38
} CameraTransitionData;         // 0x3C

/*
 * Function declarations
 */

void func_8001271C();
void func_80012CBC();
void func_80013810(int, int, int, int);
void func_800159C8();
void func_80016328();
void func_80017164();
void func_8001722C();
void func_800176A4();
void func_80019230(int);
void func_80019364();
void func_80019C40();
void func_8001A2FC();
void func_8001A79C();
void func_8001A9B0();
void func_8001AC20();
void func_8001AF18();
void func_8001B3C8(void *, int, int); // Memset from stdutil.s
void func_8001D658();
void func_8001D87C(); // UpdateCamera() - to check

void func_800225F8(int); // Environment-related - to check
void func_80023778();    // Environment - to check
void func_80023994();    // Environment - to check
void func_80023A9C();    // Environment - to check
void func_8002A07C();    // UpdateSpyro() - to check

void func_8004D158(int);
void func_800504A8(); // UpdateParts() - to check
void func_80050AAC();
void func_80050D38();
void func_80051D94(); // UpdateHud() - to check
void func_800539A8(void);
void func_800543A8();

void func_credits_8006D96C();
void func_titlescreen_and_loading_800742F8();
void func_titlescreen_and_loading_80079DF0();


/*
 * Global variables
 */

/* 0x80011110 */

extern int D_80011110;


/* 0x8006xxxx - data globals, sorted by address */

extern unsigned char D_80060140[64];
extern int D_80061718;
extern int D_80061A8C;
extern int D_80061AB4[10];

extern char D_8006323C;
extern char D_80063250;
extern char D_80063264;
extern unsigned char D_80063278[20];
extern unsigned char D_800632AC[32];

extern unsigned char D_800636A5[255];

extern unsigned char D_80063EA0[32];

extern unsigned char D_8006418A;
extern unsigned char D_8006418B;

extern short D_80064670[];
extern short D_800646AE;
extern short D_800646B2;
extern short D_80064706;
extern char D_8006470C;

extern unsigned char D_80064B84[32];

extern int D_80064DE4;
extern unsigned short D_80064DE8;
extern unsigned short D_80064DEA;


/* 0x80066Dxx */

extern unsigned char *D_80066D44;
extern int D_80066D48;
extern int D_80066D4C;
extern int D_80066D50;


/* 0x80066Exx */

extern unsigned char D_80066E60[4];
extern unsigned char D_80066E64;
extern unsigned char D_80066E65;
extern unsigned char D_80066E66;
extern unsigned char D_80066E72[];

extern char D_80066EC0[4]; // "%d"

extern int D_80066EE4;
extern short D_80066EE8;
extern int D_80066EEC;
extern int D_80066EF0;
extern int D_80066EF4;


/* 0x80066Fxx */

extern CameraRecord *D_80066F00;
extern unsigned char D_80066F08;
extern short D_80066F0C;
extern short D_80066F10;
extern Moby *D_80066F14;
extern SoundResourceEntry *D_80066F20;

extern int D_80066F34;
extern short D_80066F48;
extern int D_80066F54;
extern int D_80066F5C;
extern int D_80066F60;
extern int D_80066F64;
extern int D_80066F68;
extern int D_80066F6C[3];

extern Moby *D_80066F78;
extern unsigned char D_80066F7C;
extern void (*D_80066F84)();
extern void (*D_80066F8C)(void);
extern int D_80066F90;
extern int D_80066F94;
extern int D_80066FBC;
extern int D_80066FCC;

extern int D_80066FD0;
extern int D_80066FE4;
extern int D_80066FE8;
extern unsigned char D_80066FF0;
extern unsigned char D_80066FF4;


/* 0x800670xx */

extern int D_80067008;
extern int D_80067018; // Frame timer countdown.
extern int D_8006701C;
extern int D_8006703C;
extern int D_80067044;
extern unsigned char D_8006704C;
extern int D_80067050[2];
extern unsigned char *D_80067058[2];

extern int D_80067060;
extern int D_80067064;
extern int D_8006706C;
extern short D_8006707C;
extern int D_80067080;

extern int D_80067094;
extern int D_80067098;
extern int D_800670A0;

extern Moby *(*D_800670B4)(int, Moby *);
extern int D_800670B8;

extern int D_800670C4;
extern int D_800670C8;
extern int D_800670CC;

extern int D_800670DC;
extern int D_800670E4;
extern short D_800670E8;
extern short D_800670EC;

extern void (*D_800670F0)(void);
extern void (*D_800670F8)(int); // ovlHeader
extern void (*D_800670FC)(int, int, Moby *, int);


/* 0x800671xx */

extern int D_80067100;
extern int D_80067104;
extern int D_80067108;
extern int D_80067118;
extern int D_8006711C;
extern int D_80067120;
extern short D_80067128;
extern int D_8006712C;
extern int D_80067130;
extern int D_80067134;
extern int D_80067138;
extern unsigned char D_8006713C;
extern int D_80067140;
extern int D_80067144;
extern int D_8006714C;
extern int D_8006715C;
extern int D_80067164;
extern int D_8006716C;
extern int D_80067170;
extern int D_80067178;
extern int D_80067184;


/* 0x800674xx */

extern int D_80067414;


/* 0x800676xx */

extern int D_8006765C[2];
extern int D_8006766C;
extern char D_8006766D;
extern int D_8006768C;
extern int D_80067690;
extern int D_800676A0;
extern int D_800676D4;


/* 0x80067Exx */

extern int D_80067E00;
extern int D_80067E04;
extern int D_80067E08;
extern int D_80067E0C;
extern unsigned char *D_80067E70;


/* 0x800681xx */

extern int D_800681C8;


/* 0x800682xx */

extern int D_800682D8;
extern int D_800682F4;


/* 0x800683xx */

extern int D_80068300;
extern int D_80068304;
extern int D_80068314;
extern int D_8006831C;
extern int D_800683A4;


/* 0x800698xx */

extern int D_80069894;
extern unsigned char D_800698BB;
extern unsigned char D_800698BC;
extern int D_800698D0[3];


/* 0x800699xx */

extern char D_80069941;
extern char D_80069942;
extern char D_80069943;
extern int D_80069998;
extern char D_800699B5;
extern char D_800699B6;
extern char D_800699B7;


/* 0x80069Axx */

extern int D_80069A0C;


/* 0x8006A8xx */

extern unsigned char *D_8006A8B4[6];
extern unsigned char *D_8006A8CC[20];


/* 0x8006AAxx */

extern int D_8006AA1C[3];


/* 0x8006ABxx */

extern short D_8006ABA8[];
extern short D_8006ABAA[];
extern short D_8006ABB2;


/* 0x8006B0xx */

extern unsigned char D_8006B084[8];
extern unsigned char D_8006B08C;
extern unsigned char D_8006B08D;
extern unsigned char D_8006B098;
extern unsigned char D_8006B099;
extern int D_8006B0A4;
extern int D_8006B0A8;


/* 0x8006B2xx */

extern unsigned char D_8006B264[9];

extern int D_8006B28C;
extern int D_8006B290;
extern void *D_8006B294;

extern int D_8006B2A0;
//extern unsigned char *D_8006B2A8; // TODO: This type needs fixing across update.c, init.h, loaders.h

extern int D_8006B2B4;
extern CameraTransitionData D_8006B2B8;
extern int D_8006B2F8;
extern int D_8006B2FC;

/*
 * Other globals
 */

extern int unsavedData;

#endif