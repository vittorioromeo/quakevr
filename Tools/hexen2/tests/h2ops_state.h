/* h2ops_state.h -- the memory both sides of the test run on: the globals and the edicts, with Hexen II's offsets for
 * what the opcodes name (self 28, time 31, cycle_wrapped 86; frame 30, think 48, nextthink 50, weaponframe 56:
 * Hexen II's progdefs.h, the same as the qc_globals.h / qc_fields.h -cppout writes from the Hexen II progs). */
#ifndef H2OPS_STATE_H
#define H2OPS_STATE_H

#define NGLOBALS 512
#define NEDICTS 4
#define ENTFIELDS 96

typedef struct
{
	float f0_29[30];
	float frame; /* 30 */
	float f31_47[17];
	int think; /* 48 */
	float f49;
	float nextthink; /* 50 */
	float f51_55[5];
	float weaponframe; /* 56 */
	float rest[ENTFIELDS - 57];
} h2_fields_t;

typedef struct
{
	int header[6]; /* (the engine's edict_t members before v) */
	h2_fields_t v;
} test_edict_t;

typedef struct
{
	int pad[28];
	int self;	 /* 28 */
	int f29_30[2];
	float time;	 /* 31 */
	float f32_85[54];
	float cycle_wrapped; /* 86 */
	float rest[NGLOBALS - 87];
} h2_globals_t;

#endif
