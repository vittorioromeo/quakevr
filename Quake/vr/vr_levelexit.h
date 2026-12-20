// vr_levelexit.h -- the game's ways out of a level, told to this machine's own view (vr_gatetransition.hpp covers it).
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
    // An exit touched, its intermission next (changelevel_touch, AD's, Copper's): the s its camera waits while the view
    // is covered. 0: at once, as ever (multiplayer, splitscreen, a dedicated server, the transition off).
    float VR_LevelExitFade(void);
    void  VR_LevelExitGuard(void);  // a level change waits for the view: nothing hurts the player until it comes
    void  VR_LevelExitButton(void); // a button about to run its command (buttonEffect 3: the hub's)
#ifdef __cplusplus
}
#endif
