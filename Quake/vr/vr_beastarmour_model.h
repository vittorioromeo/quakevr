#pragma once

struct qmodel_s;
#ifdef __cplusplus
extern "C"
{
#endif
    // Armour debris is precached by the game. Only rendering needs padded texture dimensions.
    int VR_BeastArmourModel(struct qmodel_s* mod, int (*pad)(int));
#ifdef __cplusplus
}
#endif
