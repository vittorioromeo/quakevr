// Each eye's matrix and place: the prelude's block's, by the view a pass draws (one or two at once). No block of a text has fields of these names, so that no
// shader that draws into the scene forgets the second eye.
#define ViewProj QvrViewProj[QVR_VIEW]
#define EyePos QvrEyePos[QVR_VIEW].xyz
