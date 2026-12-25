# Keeping a downed gunner's gun out of its own body

Question (author, on the revolver grunt on its back): can it aim and shoot without its gun going through its thigh or pelvis,
perhaps by turning its body a little? How others do it, and what we took. No code was copied.

| What | What it does about its own body | Licence | For us |
| --- | --- | --- | --- |
| [Euphoria "pointGun"](https://docs.ragecoop.com/SHVDN/GTA.NaturalMotion.PointGunHelper.html) (GTA IV/V; parameters only) | Limits the aim's angles from the chest's middle for each weapon, twists the spine and turns the body to the target to stay inside them; can switch the arms' and rifle's collisions off | closed, no longer sold | The body's turn as part of the aim: yes. Angle limits: no, they know nothing of a raised knee |
| [Euphoria "shotConfigureArms"](https://nitanmarcel.github.io/scripthookvdotnet/scripting_v2/GTA.NaturalMotion.ShotConfigureArmsHelper.html) | Lifts the elbows "this much extra" to keep the upper arm out of the chest | closed | Same idea as our old `aim.lift`: a fixed push, not a choice |
| [Kallmann, analytical IK with body posture](https://typeset.io/pdf/analytical-inverse-kinematics-with-body-posture-control-4kaachvh7c.pdf) | A two-bone arm solved exactly, its elbow swung round the shoulder-hand line till joint limits and collisions are met; the torso helps when it can't | paper | Best fit: our arm is two bones and a wrist |
| [cuRobo](https://nvlabs.github.io/curobo/latest/reference/self_collision.html) ([code](https://github.com/NVlabs/curobo)) | The robot as balls; the deepest self-overlap, with about 2 cm of padding, is a cost beside the goal's; many samples, then refined | Apache 2.0 | GPU library, not usable; its balls, padding and "sample, then refine": yes |
| [RelaxedIK](https://pages.graphics.cs.wisc.edu/relaxed_ik_core/) / [CollisionIK](https://arxiv.org/abs/2102.13187) | Aim, smooth motion and self-collision as weighted costs, solved each frame from the last answer | MIT by its listing (file not checked) | Start from the last answer, trade costs: yes. The Rust solver: no need for 7 numbers |
| [Optimisation with analytic IK (2026)](https://arxiv.org/html/2602.05092v1) | Searches only the free numbers an exact arm solution leaves | paper | Confirms searching way, reach and elbow only |
| [Active ragdolls for Unity](https://github.com/sergioabreu-g/active-ragdolls) ([another](https://github.com/corle-bell/active-ragdolls)) | Follow an animation; nothing about their own body | see repositories | Nothing |
| [glTF physics tutorial (Khronos)](https://docs.vulkan.org/tutorial/latest/Advanced_glTF/Physics_Integration/01_introduction.html) and most engines' ragdolls | Filter a body's own collisions out | - | The problem, not a solution |
| [Weapon blocking in first-person kits](https://vinipistudios.gitbook.io/procedural-first-person-toolkit/procedural/blocking-motion-component) | A trace ahead of the gun; blocked, the gun is raised or pulled in | commercial | For walls while standing; it can't fire then |

## What we built (`Quake/vr/vr_ragclear.cpp`)
- **Solid**: lying and aiming, the gun meets its own hips, legs, belly, head and other arm. Alone this stopped most of the
  overlap but the gun jammed against the thigh, pointing elsewhere.
- **Planned**: each frame some arm poses (way, reach, elbow) are posed as the joints allow, the wrist turned at you, and the gun
  (rows of balls), the shot's first way and the arm itself measured against the body where it is now. The best is kept until a
  clearly better one comes; the arm is led there by a critically damped spring.
- **The body helps**: with no good pose for half a second (mostly: it lies on its gun arm) it rolls onto its back, gun shoulder up.
