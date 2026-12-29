QVR_BLOCK
{
	int FirstCall; // the first command's record: a command each. -1 (WORLD_ARRAYS): a draw of many calls, each vertex's by its own (world.vert)
};
#define DRAW_ID (FirstCall + gl_DrawID)
// A wave mesh batch has one texture across all its ranges. Ordinary brush
// draws use the consecutive records in the same buffer.
#define WATER_DRAW_ID (FirstCall < 0 ? ~FirstCall : DRAW_ID)
