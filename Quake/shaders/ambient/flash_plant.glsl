// A plant's light (the grass's and the moss's vertex shaders) under the open sky at `where`.
#ifndef QVR_QUEST
	if (Flash[0].w > 0.0)
		light += Flash[0].rgb * (1.5 * QvrFlashOpen(QVR_FLASH_PLANT_WHERE));
#endif
