QVR_BLOCK
{
	int FirstCall; // the first command's record: a command each. -1 (WORLD_ARRAYS): a draw of many calls, each vertex's by its own (world.vert)
};
#define DRAW_ID (FirstCall + gl_DrawID)
