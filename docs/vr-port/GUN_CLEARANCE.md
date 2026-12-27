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
- **Solid**: lying and aiming, the gun meets every part of its holder's body but the arm that holds it. Alone it jammed on the thigh.
- **Planned**: each frame some arm poses (way, reach, elbow) are posed as the joints allow, the wrist turned at you; the gun (rows of
  balls), the shot's first way and the arm are measured against the body as it lies. The best is kept until a clearly better one
  comes; a critically damped spring leads the arm there, round its own body when the gun catches on it.
- **The body helps**: with no good pose for 0.1 s, the whole body swivels on the floor and rolls to where one is (planned too).
- **Measured** (`vr_agrunt_test 284`, 9 guns, 4 ways to fall, 3 seeds): over 1 cm in its body in 0.3% of the frames once it aims, 3.2 cm at
  most (its chest, counted apart, 4.1); before 70% and 11 (13). On target 78% of the time (69%). About 0.2 ms a frame for each.
- **Left**: guns over 48 units (the grunt's rifle, launchers, AD's plasma gun and defender) reach past the elbow into the chest from many
  places: there they stay clear but aim or fire less than when they went through the body.

## A little overlap allowed (groundshots, 2026-12-26)

Kept wholly out of its body, the gun came round to you later, and the shots it fired meanwhile went wide: the revolver's hits fell from
60% of its shots to 44%. `vr_agrunt_ragfire_overlap` (units, 1; Debug > Tunables "Ragfire: Own Body Overlap"; 0 as before):

- The gun's shape on its hand is made that much smaller each way (`gunSolid`, vr_box3d_gunbody.cpp), its mass kept. Its middle line
  stays solid, so it never goes through a limb whatever the setting: over 2 to 3 units nothing more changes.
- The planner's balls shrink by as much. Its shot may graze its own body `vr_agrunt_ragfire_graze` (3) times as deep.
- Only while it lies and aims, with a gun off the level (`gunClears`); falling dead, held or getting up it is strict.

`vr_agrunt_test 312` (you standing still at 16 places, 3 and 6 m, natural time down; hits a fall, all else as before the task; 96 falls a gun,
144 for "before gunclear"; a difference under 0.15 is chance):

| overlap | revolver | shotgun | super shotgun | over 0.25 u of the time (revolver / super shotgun) | deepest |
| --- | --- | --- | --- | --- | --- |
| before gunclear | 0.86 | 0.83 | 0.90 | 57% / 83% | 2.9 u |
| 0 | 0.58 | 0.79 | 0.74 | 0% / 1% | 1.1 u |
| 0.5 | 0.71 | 0.82 | 0.69 | 5% / 18% | 1.7 u |
| 1 | 0.66 | 0.66 | 0.69 | 10% / 25% | 1.8 u |
| 1.5 | 0.61 | 0.71 | 0.71 | 16% / 37% | 2.4 u |
| 2 | 0.64 | 0.67 | 0.67 | 18% / 37% | 2.7 u |
| 3 | 0.82 | 0.90 | 0.92 | 18% / 66% | 2.8 u |

(Those with a graze as deep as the overlap; the default grazes 3 deep.) Overlap alone gives little back below 3; turning faster does more:
RAGFIRE.md 4j.
