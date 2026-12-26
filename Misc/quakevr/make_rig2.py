#!/usr/bin/env python3
# make_rig2.py -- the authored grunt rig ("rig2": docs/vr-port/archive/ROUND22.md, "Grunt rig rebuild, stage 1"): a humanoid
# skeleton with anatomical joints, joint limits and blended skin weights (up to 4 bones a vertex), written as
# quakevr/rigs/<model>.rig2.txt for the engine (vr_rig2.cpp: the game's grunt and enforcer, the Rig Studio's Range of Motion window).
#
# Usage: python Misc/quakevr/make_rig2.py [grunt|enforcer|all] [--preview out.png] [--quiet]
#        (default all; each rig in RIGS below is built on its armed model's mesh and written for its models, which
#        share the body vertex for vertex: grunt -> quakevr/rigs/vrgrunt.rig2.txt and soldier.rig2.txt, soldier.mdl's
#        gun its `weapon` bone on the right hand; enforcer -> vrenforcer.rig2.txt and enforcer.rig2.txt, the laser
#        rifle's; knight -> vrknight.rig2.txt only, the armed knight's (vr_agknight): knight.mdl keeps its derived
#        rig, so the knights are unchanged with the setting off)
#
# The method (all from the rest frame, frame 0, and the choices in each rig's skeleton below):
# 1. Joints. Each bone's pivot and end are authored (model units, x forward, y left, z up, read off the mesh's
#    cross-sections), then each limb joint (`refine`) is moved to the middle of the mesh's cross-section through it,
#    the plane across the limb there (the bisector of its two bones), the loop of that section nearest the authored
#    point: the joint sits in the middle of the limb, wherever the authored point was.
# 2. Regions. Each vertex goes to the nearest bone segment (pivot..end) it can see from inside the mesh (the line from
#    the vertex to the segment's nearest point crosses no triangle): the arm's inside does not go to the chest beside it.
#    Then each vertex whose neighbours mostly lie in another region follows them (stray vertices), twice.
# 3. Blends. At each joint, the vertices of the parent's and the child's regions within its radius are blended by
#    where they lie along the limb (the bisector): the child's weight a smoothstep from 0 at `blend` units on the
#    parent's side to 1 at `blend` units on the child's; outside the band, rigid. The width is the joint's choice
#    (wide at the spine and the shoulders, narrow at the wrists).
# 4. Smoothing. Two passes of averaging with the neighbours (inverse edge length), each vertex half its own: the seams
#    between regions that are not parent and child (the chest beside the upper arm) blend over a ring.
# 5. Welds. The vertices at the same place in every frame (the skin's seam copies) take one set of weights (their
#    average): the surface cannot open along a seam.
# (`paint`: a part's weights set by hand after all that, the vertices round it as the steps left them: the ogre's head.)
# 6. At most 4 bones a vertex, none under 0.03, summing to 1 (3 decimals).
#
# Limits (degrees): a ball joint's swing is an elliptical cone in (swing x: toward `fwd`, swing y: toward `side`), each
# quadrant its own radius, measured from its neutral direction (`neutral`: the shoulders' and hips' arm or leg hanging
# straight down; the others' the rest pose's own direction); twist about the bone, from the rest pose's. A hinge's angle
# is its bend from straight (0) about `axis`, the rest pose's own bend measured.
# Mirroring a side's limits to the other: swing x and y as they are (each side's fwd and side are mirror images), twist
# (min, max) -> (-max, -min) (a turn about the bone, right-handed: mirrored, it turns the other way); a hinge's range
# as it is. The grunt's: Vittorio's Range of Motion tuning of the right side (2026-10-27), the left mirrored from it.

import ast
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check_mdl_holes as cmh  # noqa: E402
import ogre_stand  # noqa: E402
from rig2_necks import NECKS  # noqa: E402
from rig2png import Canvas  # noqa: E402

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

# name, parent, joint, pivot, end, refine, blend (units), radius (units), limits
#   ball:  neutral (None: the rest direction), fwd, side, swing x (min, max), swing y (min, max), twist (min, max)
#   hinge: axis (None: the rest's own bend's, the two bones' cross product), range (min, max)
GRUNT_SKELETON = [
    dict(name='pelvis', parent=None, joint='root', pivot=(-4.8, 0.0, -2.0), end=(-4.0, 0.0, 2.5)),
    dict(name='spine', parent='pelvis', joint='ball', pivot=(-4.0, 0.0, 2.5), end=(-2.6, 0.0, 9.0), blend=3.0,
         radius=12.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-35, 45), sy=(-25, 25), tw=(-35, 36)),
    dict(name='chest', parent='spine', joint='ball', pivot=(-2.6, 0.0, 9.0), end=(0.4, 0.2, 16.6), blend=3.0,
         radius=12.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 36), sy=(-20, 20), tw=(-40, 40)),
    dict(name='neck', parent='chest', joint='ball', pivot=(0.4, 0.2, 16.6), end=(3.0, 0.3, 19.2), blend=1.2,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 35), sy=(-25, 25), tw=(-35, 35)),
    dict(name='head', parent='neck', joint='ball', pivot=(3.0, 0.3, 19.2), end=(4.7, 0.4, 26.0), blend=1.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 15), sy=(-20, 20), tw=(-20, 20)),
    dict(name='clavicle_l', parent='chest', joint='ball', pivot=(0.5, 2.0, 15.0), end=(0.9, 9.0, 15.2), blend=2.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 20), sy=(-10, 20), tw=(-35, 35)),
    dict(name='upperarm_l', parent='clavicle_l', joint='ball', pivot=(0.9, 9.0, 15.2), end=(2.2, 10.0, 6.0),
         blend=3.5, radius=7.5, neutral=(0, 0.17, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-35, 46),
         sy=(-15, 50), tw=(-40, 20)),
    dict(name='forearm_l', parent='upperarm_l', joint='hinge', pivot=(2.2, 10.0, 6.0), end=(9.6, 6.6, 2.7),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_l', parent='forearm_l', joint='ball', pivot=(9.6, 6.6, 2.7), end=(13.4, 6.0, 1.8), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='clavicle_r', parent='chest', joint='ball', pivot=(0.5, -2.0, 15.0), end=(-0.3, -9.4, 15.2),
         blend=2.0, radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 20), sy=(-10, 20), tw=(-35, 35)),
    dict(name='upperarm_r', parent='clavicle_r', joint='ball', pivot=(-0.3, -9.4, 15.2), end=(-0.2, -10.4, 6.4),
         blend=3.5, radius=7.5, neutral=(0, -0.17, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-35, 46),
         sy=(-15, 50), tw=(-20, 40)),
    dict(name='forearm_r', parent='upperarm_r', joint='hinge', pivot=(-0.2, -10.4, 6.4), end=(5.6, -6.0, 4.4),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_r', parent='forearm_r', joint='ball', pivot=(5.6, -6.0, 4.4), end=(8.6, -4.3, 4.2), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='thigh_l', parent='pelvis', joint='ball', pivot=(-5.6, 4.5, -3.0), end=(-4.8, 7.0, -13.0), blend=2.6,
         radius=8.0, neutral=(0, 0.08, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-30, 65), sy=(-20, 45), tw=(-30, 30)),
    dict(name='shin_l', parent='thigh_l', joint='hinge', pivot=(-4.8, 7.0, -13.0), end=(-11.5, 6.8, -20.6),
         refine=True, blend=2.6, radius=6.0, nudge=(-0.8, 0.0, 0.0), range=(0, 130)),
    dict(name='foot_l', parent='shin_l', joint='ball', pivot=(-11.5, 6.8, -20.6), end=(-4.6, 7.6, -23.4),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='thigh_r', parent='pelvis', joint='ball', pivot=(-4.2, -4.6, -3.0), end=(2.6, -6.6, -11.0), blend=2.6,
         radius=8.0, neutral=(0, -0.08, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-30, 65), sy=(-20, 45),
         tw=(-30, 30)),
    dict(name='shin_r', parent='thigh_r', joint='hinge', pivot=(2.6, -6.6, -11.0), end=(0.0, -6.8, -20.6),
         refine=True, blend=2.6, radius=6.0, range=(0, 130)),
    dict(name='foot_r', parent='shin_r', joint='ball', pivot=(0.0, -6.8, -20.6), end=(7.4, -7.3, -23.4),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='weapon', parent='hand_r', joint='fixed', pivot=(8.6, -4.3, 4.2), end=(16.0, -2.0, 4.0)),
]

# A rig's choices besides its skeleton (each rig's dict in RIGS overrides these):
DEFAULTS = dict(
    smooth_alpha=0.6,  # the smoothing's pull to the joints' blends (smaller: wider seams)
    smooth_iters=40,
    region_alpha=dict(hand=4.0, foot=2.0, head=2.0),  # ... per region
    shoulder_alpha=0.05,  # ... round the shoulders (the web between the arm and the torso)
    shoulder_web=11.0,  # units from the shoulder joint
    region_rules=[],  # (bone, rule(rest place, region's bone) -> bool): the body's vertices a rule gives a bone (the helmet's)
    region_fix={},  # vertex -> bone: a vertex the rules put on the wrong side of a seam (vr_rig2_check's details)
    islands=[],  # bones whose region's detached pieces (no edge to the piece nearest the bone) go to the region round them
    regions_from=None,  # (rig2 base, n): the first n vertices' regions read from that rig (the same body, vertex for vertex)
    regions_keep=[],  # ... except where both rigs say one of these bones (this rig's own seams among them kept)
    rigid_fix={},  # vertex -> bone: rigid on it, no blend (a shoulder pad: armour turns whole with its arm)
    weights_fix={},  # vertex -> {bone: weight}: painted, kept (a hip's side above the joint: half the thigh's)
    paint={},  # vertex -> {bone: weight}: set last of all, so nothing round it changes (weights_fix is smoothed onto its ring)
    ties=[],  # groups of vertices given their average weights (the back of a knee: its triangle turns as one)
    hold={},  # vertex -> the smoothing's pull to its blend there (as region_alpha, per vertex)
    pieces={},  # a vertex of a separate piece (welded mesh) -> the bone the whole piece rides, rigid (a backpack)
    weld_gun=True,  # False: the gun's vertices welded to the body's (the knight's sword) give them none of its weights
    reach=None,  # units past a bone's capsule (its thickness) beyond which its weight is dropped (None: anywhere)
    no_skip=[],  # (end, middle, end) bone chains: an end's vertex keeps none of the other end's weight (the middle's)
    max_hops=9,  # bones further than this many joints from a vertex's own dropped (none: the fused arm's web needs the
                 # forearm's too)
    # each bone's thickness (units: about its limb's radius there), for the regions: a vertex goes to the nearest capsule
    thick=dict(pelvis=7.0, spine=7.0, chest=6.5, neck=3.5, head=5.0, clavicle=3.0, upperarm=3.0, forearm=2.3, hand=1.8,
               thigh=3.6, shin=2.8, foot=2.4),
)

# Quake VR's enforcer (quakevr/progs/vrenforcer.mdl, the enforcer.mdl without its laser rifle's triangles: 479
# vertices, 866 triangles; frame 0, $stand1): upright, taller than the grunt (soles z -24.3, helmet top 32.8), the rifle
# held across his chest pointing to his left (the right fist at its grip, y -11, the left fist on its barrel, y +12),
# big shoulder pads (the right x -11..0, y -9..-16, z 19..27; the left y 7..16), a power pack on his back (a piece of
# its own, x -23..-10, z 7..35: the chest's, rigid, as an antenna block beside it and a small block inside the belt),
# his helmet sunk between the pads (the neck hidden, z 23..25). His arms hang from inside the pads: the right upper arm
# out and down to an elbow out at his side (y -18.5, z 14), its forearm in across him to the fist; the left straight
# down to a low elbow (z 10.5) and the forearm forward. His legs nearly straight (the knees 13 degrees): a thigh's
# vertices are its hip's and its knee's ring (z -9..-12.5; long triangles below it), a shin's its boot (z -19.5 down).
ENFORCER_SKELETON = [
    dict(name='pelvis', parent=None, joint='root', pivot=(-4.5, -0.5, -1.0), end=(-5.0, -0.5, 6.5)),
    dict(name='spine', parent='pelvis', joint='ball', pivot=(-5.0, -0.5, 6.5), end=(-5.0, -0.5, 14.0), blend=3.0,
         radius=13.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 40), sy=(-25, 25), tw=(-25, 25)),
    dict(name='chest', parent='spine', joint='ball', pivot=(-5.0, -0.5, 14.0), end=(-5.0, -1.0, 22.5), blend=3.0,
         radius=13.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-15, 25), sy=(-15, 15), tw=(-20, 20)),
    dict(name='neck', parent='chest', joint='ball', pivot=(-5.0, -1.0, 22.5), end=(-4.5, -1.2, 25.5), blend=1.2,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 35), sy=(-25, 25), tw=(-35, 35)),
    dict(name='head', parent='neck', joint='ball', pivot=(-4.5, -1.2, 25.5), end=(-3.5, -1.2, 32.5), blend=1.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 15), sy=(-20, 20), tw=(-20, 20)),
    dict(name='clavicle_l', parent='chest', joint='ball', pivot=(-5.0, 2.5, 21.5), end=(-5.5, 11.5, 21.0), blend=2.0,
         radius=7.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-10, 15), sy=(-5, 15), tw=(-8, 8)),
    dict(name='upperarm_l', parent='clavicle_l', joint='ball', pivot=(-5.5, 11.5, 21.0), end=(-4.0, 13.5, 10.5),
         blend=3.5, radius=9.0, neutral=(0, 0.17, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 60),
         sy=(-20, 50), tw=(-25, 25)),  # (enfrig: see upperarm_r)
    dict(name='forearm_l', parent='upperarm_l', joint='hinge', pivot=(-4.0, 13.5, 10.5), end=(5.3, 13.3, 13.0),
         refine=True, blend=1.6, radius=5.5, range=(0, 125)),  # (the inner crease's armour: clean to 135, squeezed
                                                               # under 0.3 of its length past 120)
    dict(name='hand_l', parent='forearm_l', joint='ball', pivot=(5.3, 13.3, 13.0), end=(10.5, 11.5, 13.5), refine=True,
         blend=0.6, radius=4.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 25), sy=(-10, 10), tw=(-10, 10)),
    dict(name='clavicle_r', parent='chest', joint='ball', pivot=(-5.0, -3.5, 21.5), end=(-5.5, -12.5, 21.0),
         blend=2.0, radius=7.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-10, 15), sy=(-5, 15), tw=(-8, 8)),
    dict(name='upperarm_r', parent='clavicle_r', joint='ball', pivot=(-5.5, -12.5, 21.0), end=(-1.5, -18.5, 14.0),
         blend=3.5, radius=9.0, neutral=(0, -0.17, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-20, 60),
         sy=(-20, 50), tw=(-25, 25)),
    # (enfrig, 2026-12-04, his "Yes, change it": the upper arms' swing forward 40 -> 60, in -10 -> -20 and twist 20 -> 25,
    # so its two hands meet on a two-handed gun: its shoulders are 0.76 m apart on 0.51 m arms, and the ragdoll's upper
    # arms sat at their old cone (30 degrees round its middle), the off hand 11-13 units off the gun's second grip; now
    # ~2. The joints' places and the weights unchanged; the game's animated arms don't clamp to these (the ragdoll and
    # the Rig Studio's posing do). The rig files' limit fields changed alike, by hand.)
    # (the right wrist at the gauntlet's cuff, 2 units further than the fist's back edge: a forearm of 4.7 and a hand of
    # 5.9 to its grip, against the left's 7.5 and 3.6, left the armed solve's reach short and its elbow unable to fold
    # the grip to the shoulder; stage 2b)
    dict(name='forearm_r', parent='upperarm_r', joint='hinge', pivot=(-1.5, -18.5, 14.0), end=(3.6, -11.9, 12.8),
         refine=True, blend=1.6, radius=5.5, range=(0, 140)),
    dict(name='hand_r', parent='forearm_r', joint='ball', pivot=(3.6, -11.9, 12.8), end=(5.5, -9.5, 12.5), refine=True,
         blend=0.6, radius=4.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 25), sy=(-10, 10), tw=(-10, 10)),
    dict(name='thigh_l', parent='pelvis', joint='ball', pivot=(-5.0, 5.2, -3.0), end=(-4.0, 6.5, -10.8), blend=2.6,
         radius=8.0, neutral=(0, 0.08, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 65), sy=(-20, 45), tw=(-30, 30)),
    dict(name='shin_l', parent='thigh_l', joint='hinge', pivot=(-4.0, 6.5, -10.8), end=(-6.5, 7.6, -21.5),
         refine=True, blend=4.5, radius=6.5, axis=(0, 1, 0), range=(0, 115)),
    dict(name='foot_l', parent='shin_l', joint='ball', pivot=(-6.5, 7.6, -21.5), end=(2.5, 8.0, -23.5),
         refine=True, blend=1.0, radius=4.5, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='thigh_r', parent='pelvis', joint='ball', pivot=(-6.0, -6.8, -4.5), end=(-4.5, -7.5, -10.8), blend=2.6,
         radius=8.0, neutral=(0, -0.08, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-25, 65), sy=(-20, 45),
         tw=(-30, 30)),
    dict(name='shin_r', parent='thigh_r', joint='hinge', pivot=(-4.5, -7.5, -10.8), end=(-7.1, -9.0, -21.5),
         refine=True, blend=4.5, radius=6.5, axis=(0, 1, 0), range=(0, 115)),
    dict(name='foot_r', parent='shin_r', joint='ball', pivot=(-7.1, -9.0, -21.5), end=(1.5, -9.5, -23.5),
         refine=True, blend=1.0, radius=4.5, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='weapon', parent='hand_r', joint='fixed', pivot=(5.5, -9.5, 12.5), end=(5.5, 20.0, 15.0)),
]

# Quake VR's knight (quakevr/progs/vrknight.mdl, the knight.mdl without its sword's triangles: 655 vertices; frame 0,
# stand1): soles z -24.2, helmet top 25; his body's middle y 1.8. Mid-stride: the right leg forward (knee x 11, foot
# x 11..17), the left back (knee x 0.5, ankle x -3.5). The right arm out to an elbow at his side (y -13, z 6) and the
# forearm forward and in to the fist on the sword's grip (its middle 12.0 -6.7 1.1: vertices 106, 110, 114; the blade
# up and forward from it); the left arm hanging a little back, the hand at his hip (z -2). Big shoulder pads; a skirt
# of mail from the belt (z -2) to the thighs. The limits are the grunt's (Vittorio's tuning) until his own.
KNIGHT_SKELETON = [
    dict(name='pelvis', parent=None, joint='root', pivot=(3.0, 1.8, -2.0), end=(3.0, 1.8, 3.0)),
    dict(name='spine', parent='pelvis', joint='ball', pivot=(3.0, 1.8, 3.0), end=(3.5, 1.8, 9.5), blend=3.0,
         radius=12.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-35, 45), sy=(-25, 25), tw=(-35, 36)),
    dict(name='chest', parent='spine', joint='ball', pivot=(3.5, 1.8, 9.5), end=(4.5, 1.8, 16.5), blend=3.0,
         radius=12.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 36), sy=(-20, 20), tw=(-40, 40)),
    dict(name='neck', parent='chest', joint='ball', pivot=(4.5, 1.8, 16.5), end=(5.0, 1.8, 19.0), blend=1.2,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 35), sy=(-25, 25), tw=(-35, 35)),
    dict(name='head', parent='neck', joint='ball', pivot=(5.0, 1.8, 19.0), end=(6.0, 1.8, 25.0), blend=1.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-25, 15), sy=(-20, 20), tw=(-20, 20)),
    # (the clavicles' range his, set in the Rig Studio's Range of Motion 2026-10-31: wider swings, a longer twist)
    dict(name='clavicle_l', parent='chest', joint='ball', pivot=(4.0, 4.0, 15.5), end=(3.0, 11.0, 13.0), blend=2.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 35), sy=(-15, 35), tw=(-65, 45)),
    # (his left arm hangs 51 degrees back at rest: its swing back to 60)
    dict(name='upperarm_l', parent='clavicle_l', joint='ball', pivot=(3.0, 11.0, 13.0), end=(-2.5, 13.5, 7.0),
         blend=3.5, radius=7.5, neutral=(0, 0.17, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-60, 46),
         sy=(-15, 50), tw=(-40, 20)),
    dict(name='forearm_l', parent='upperarm_l', joint='hinge', pivot=(-2.5, 13.5, 7.0), end=(-3.2, 14.3, 1.0),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_l', parent='forearm_l', joint='ball', pivot=(-3.2, 14.3, 1.0), end=(-2.6, 14.6, -2.0), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='clavicle_r', parent='chest', joint='ball', pivot=(4.0, -0.5, 15.5), end=(4.0, -8.5, 13.0),
         blend=2.0, radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 35), sy=(-15, 35), tw=(-65, 45)),
    dict(name='upperarm_r', parent='clavicle_r', joint='ball', pivot=(4.0, -8.5, 13.0), end=(5.0, -13.0, 6.0),
         blend=3.5, radius=7.5, neutral=(0, -0.17, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-35, 46),
         sy=(-15, 50), tw=(-20, 40)),
    dict(name='forearm_r', parent='upperarm_r', joint='hinge', pivot=(5.0, -13.0, 6.0), end=(10.4, -8.2, 2.2),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_r', parent='forearm_r', joint='ball', pivot=(10.4, -8.2, 2.2), end=(13.5, -5.4, 0.0), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='thigh_l', parent='pelvis', joint='ball', pivot=(2.5, 6.0, -4.0), end=(0.5, 6.0, -14.0), blend=2.6,
         radius=8.0, neutral=(0, 0.08, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-30, 65), sy=(-20, 45), tw=(-30, 30)),
    dict(name='shin_l', parent='thigh_l', joint='hinge', pivot=(0.5, 6.0, -14.0), end=(-3.5, 6.0, -20.5),
         refine=True, blend=2.6, radius=6.0, axis=(0, 1, 0), range=(0, 130)),
    dict(name='foot_l', parent='shin_l', joint='ball', pivot=(-3.5, 6.0, -20.5), end=(2.5, 6.0, -23.5),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='thigh_r', parent='pelvis', joint='ball', pivot=(3.0, -2.5, -4.0), end=(11.0, -2.5, -12.5), blend=2.6,
         radius=8.0, neutral=(0, -0.08, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-30, 65), sy=(-20, 45),
         tw=(-30, 30)),
    dict(name='shin_r', parent='thigh_r', joint='hinge', pivot=(11.0, -2.5, -12.5), end=(11.5, -2.5, -21.0),
         refine=True, blend=2.6, radius=6.0, axis=(0, 1, 0), range=(0, 130)),
    dict(name='foot_r', parent='shin_r', joint='ball', pivot=(11.5, -2.5, -21.0), end=(16.5, -2.5, -23.5),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    # (the sword's grip, the blade's way: its pommel 568 to its tip 561 at rest)
    dict(name='weapon', parent='hand_r', joint='fixed', pivot=(12.0, -6.7, 1.1), end=(21.0, -1.7, 15.9)),
]

# Quake VR's hell knight, the death knight (quakevr/progs/vrhknight.mdl, the hknight.mdl without its sword's triangles:
# 538 vertices; frame 0, stand1): upright and big (soles z -23.8, helmet top 36, its horns 39: the enforcer's height
# and more, the grunt's 50 well short). Two meshes: the legs and the mail skirt (z -24..15) and the body with the arms
# and the head (z 6..36); the face juts forward (x 12). Pauldrons (pieces 366, 367: shoulder tops y +-8..16, z 20..33)
# and spikes (three on each pauldron, one on each elbow, two horns) are separate pieces. Both arms hang a little back
# to elbows behind him (x -5, z 15..19), the forearms forward and down to gauntlets at his hips (z 6..14); the right
# fist on the sword's grip (its middle 5.0 -20.3 9.2: the pommel 2 -19 6.8, the guard 8 -21.6 11.7; the blade up,
# forward and out to his right, the tip 31 -34 31.5). His legs nearly straight, feet apart (ankles y +-11).
HKNIGHT_SKELETON = [
    # (the waist joint at the belt, where the body's mesh overlaps the skirt's top: the skirt is the pelvis's)
    dict(name='pelvis', parent=None, joint='root', pivot=(1.5, 0.0, 0.0), end=(1.5, 0.0, 11.0)),
    dict(name='spine', parent='pelvis', joint='ball', pivot=(1.5, 0.0, 11.0), end=(2.0, 0.0, 17.0), blend=3.0,
         radius=13.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-35, 45), sy=(-25, 25), tw=(-35, 36)),
    dict(name='chest', parent='spine', joint='ball', pivot=(2.0, 0.0, 17.0), end=(2.5, 0.0, 22.5), blend=3.0,
         radius=13.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 36), sy=(-20, 20), tw=(-40, 40)),
    # (his helmet sits on his shoulders, no neck between: the neck's nod 25 forward and 15 back, the head's 20 back;
    # the grunt's 35 and 25 with the head's 25 put his chin into his chest (squeezed to 0.23, folded 173) and the
    # helmet's back rim onto his right pauldron (0.24); the neck's tilt to a side 15 (the grunt's 25: twice the random
    # poses' faults, the helmet's rim into the shoulders)
    dict(name='neck', parent='chest', joint='ball', pivot=(2.5, 0.0, 22.5), end=(3.0, 0.0, 25.0), blend=1.2,
         radius=6.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-15, 25), sy=(-15, 15), tw=(-35, 35)),
    dict(name='head', parent='neck', joint='ball', pivot=(3.0, 0.0, 25.0), end=(6.0, 0.0, 35.0), blend=1.0,
         radius=7.0, fwd=(1, 0, 0), side=(0, 1, 0), sx=(-20, 15), sy=(-20, 20), tw=(-20, 20)),
    dict(name='clavicle_l', parent='chest', joint='ball', pivot=(2.0, 3.0, 21.5), end=(0.5, 13.0, 24.0), blend=2.0,
         radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 20), sy=(-10, 20), tw=(-35, 35)),
    dict(name='upperarm_l', parent='clavicle_l', joint='ball', pivot=(0.5, 13.0, 24.0), end=(-1.5, 13.5, 17.0),
         blend=3.5, radius=7.5, neutral=(0, 0.17, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-35, 46),
         sy=(-15, 50), tw=(-40, 20)),
    dict(name='forearm_l', parent='upperarm_l', joint='hinge', pivot=(-1.5, 13.5, 17.0), end=(4.0, 14.5, 10.5),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_l', parent='forearm_l', joint='ball', pivot=(4.0, 14.5, 10.5), end=(7.5, 15.0, 7.0), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='clavicle_r', parent='chest', joint='ball', pivot=(2.0, -3.0, 21.5), end=(0.5, -13.5, 24.0),
         blend=2.0, radius=6.0, fwd=(1, 0, 0), side=(0, 0, 1), sx=(-15, 20), sy=(-10, 20), tw=(-35, 35)),
    dict(name='upperarm_r', parent='clavicle_r', joint='ball', pivot=(0.5, -13.5, 24.0), end=(-2.5, -15.0, 15.5),
         blend=3.5, radius=7.5, neutral=(0, -0.17, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-35, 46),
         sy=(-15, 50), tw=(-20, 40)),
    dict(name='forearm_r', parent='upperarm_r', joint='hinge', pivot=(-2.5, -15.0, 15.5), end=(4.5, -18.5, 11.0),
         refine=True, blend=1.6, radius=4.5, range=(0, 125)),
    dict(name='hand_r', parent='forearm_r', joint='ball', pivot=(4.5, -18.5, 11.0), end=(8.5, -21.5, 8.0), refine=True,
         blend=0.6, radius=3.5, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-30, 30), sy=(-30, 30), tw=(-30, 30)),
    dict(name='thigh_l', parent='pelvis', joint='ball', pivot=(1.5, 5.5, -3.0), end=(3.5, 8.0, -10.0), blend=2.6,
         radius=8.0, neutral=(0, 0.08, -1), fwd=(1, 0, 0), side=(0, 1, 0), sx=(-30, 65), sy=(-20, 45), tw=(-30, 30)),
    # (the knees to 125, the grunt's 130: the back of the knee rose into the hem's back past 125; the left knee half a
    # unit toward its back, the back of the knee's edge stretched 2.8 times at its section's middle)
    dict(name='shin_l', parent='thigh_l', joint='hinge', pivot=(3.5, 8.0, -10.0), end=(0.5, 11.0, -20.0),
         refine=True, blend=4.5, radius=6.0, axis=(0, 1, 0), nudge=(-0.5, 0.0, 0.0), range=(0, 125)),
    dict(name='foot_l', parent='shin_l', joint='ball', pivot=(0.5, 11.0, -20.0), end=(9.0, 12.0, -23.5),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, 1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    dict(name='thigh_r', parent='pelvis', joint='ball', pivot=(1.5, -5.5, -3.0), end=(3.5, -8.0, -10.0), blend=2.6,
         radius=8.0, neutral=(0, -0.08, -1), fwd=(1, 0, 0), side=(0, -1, 0), sx=(-30, 65), sy=(-20, 45),
         tw=(-30, 30)),
    dict(name='shin_r', parent='thigh_r', joint='hinge', pivot=(3.5, -8.0, -10.0), end=(1.0, -10.5, -20.0),
         refine=True, blend=4.5, radius=6.0, axis=(0, 1, 0), range=(0, 125)),
    dict(name='foot_r', parent='shin_r', joint='ball', pivot=(1.0, -10.5, -20.0), end=(9.5, -11.0, -23.5),
         refine=True, blend=1.0, radius=4.0, fwd=(0, 0, 1), side=(0, -1, 0), sx=(-25, 30), sy=(-10, 10),
         tw=(-12, 12)),
    # (the sword's grip, the blade's way: its pommel to its tip at rest)
    dict(name='weapon', parent='hand_r', joint='fixed', pivot=(5.0, -20.3, 9.2), end=(31.0, -34.0, 31.5)),
]

# AD's death guard and crossbow knight as armed knights (QC vr_armedmon.qc rows 4 and 5): progs/vrdguard.mdl and
# progs/vrdcrossbow.mdl, made by the engine as they load from AD's mon_dguard.mdl / mon_dcrossbow.mdl (vr_monstermods.cpp
# VR_AdArmedModelFile: no weapon triangles, the knight's frame order, the living frames turned square: the crossbow knight's
# rest 40 degrees). Never shipped (AD's mesh): dump it first (vr_campaign_native ad; map e1m1; vr_adarmed_dump
# progs/vrdguard.mdl <file>) and pass --mesh <file>. Joints from AD's ragdoll seeds (vr_ad_rigs.inc, turned as the
# made frame 0 is), the crossbow knight's shoulders the death guard's moved with its chest (one body, its arms posed
# otherwise: vertex 51, the chest's front, 1 back, 1.6 left); joints, limits and blends
# the knight's (his build: the death guard 51.4 tall, 25 wide; the knight 49.2, 24.4).
# (adrigs2: the crossbow knight's elbows, wrists, hands' ends and left shoulder at its mesh's own joints, not the seeds'
# (its right elbow was mid-forearm): each the death guard's joint carried by the rigid fit of the seam ring between the
# two bones' regions on their shared body (scratch adrigs2_seams.py, ROUND26 "adrigs2"); its right shoulder kept (the
# ring's place 0.8 in and up flipped more of the armpit); its right elbow's blend 3.0 (1.6 flipped the squashed elbow's
# inside as it straightened): upper arm/forearm right 5.6/7.9 (AD's mesh squashed that forearm), left 6.9/11.4)
# (adrigreview: the squash is a telescope, not a short forearm: the death guard's right forearm vertices fit his rigidly
# (median 0.56 off), 11 long, its elbow 3.6 from the upper arm's fit's (scratch/adrigreview_fit.py). The rig file's right
# elbow is set by hand half way between the two, 0.24 -12.87 14.53: upper arm 6.49 (the death guard's 6.52), forearm
# 9.23, rest bend 116; his shove keys' right hands reach their grips (test 231). The forearm's end and axis as written
# there; a rebuild here refines the elbow elsewhere: put it back by hand.)
# (adclavicle: the crossbow knight's left clavicle's neutral level, (0 1 0), the death guard's and his own right's
# mirrored, not its drooped rest (0.18 0.92 -0.34, 20 degrees down): the same Rig Studio swing values turn it as on the
# death guard. Its bone, the shoulder joint and the weights unchanged (the mesh's shoulder); its rest reads swing x 10.8,
# y -20.0, so its swing y's least is -25 (the death guard's -15 would leave the rest outside its limits). Written here,
# so a rebuild keeps it; the rig file's line the same by hand.)
# (adikrelax, 2026-12-03, his words: "relax them a little bit for both AD humanoids without going overboards":
# the elbows' range 125 -> 140 (the enforcer's right elbow's), the upper arms' swing in -15 -> -30 and forward 46
# -> 60, so a weapon comes in to the chest; the rig files' limit fields changed alike, by hand)
# (xbowneutral, 2026-12-03, his words: "make it neutral like the other armed humanoids": the crossbow knight's made frames
# are squared by his waist (vertices 319, 209), not his shoulders, and his stand (the rest) has its head turned 22.5
# degrees forward and its arms kept as his shoulders had them (vr_monstermods.cpp). His skeleton below and his rig file's
# bones carried alike: every point turned -16.93 degrees about the vertical through the origin, then each arm (clavicle
# down, the weapon too) +16.93 about its clavicle's pivot, the head's end -22.5 about its pivot; ball axes made again
# (frame_of), hinge axes kept, weights unchanged (scratch xbn_rigxf.py). Dump the mesh again before a rebuild.)
DGUARD_SKELETON = [
    {'name': 'pelvis', 'parent': None, 'joint': 'root', 'pivot': (2.1, -0.5, -2.2), 'end': (2.0, -0.4, 3.0)},
    {'name': 'spine', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (2.0, -0.4, 3.0), 'end': (1.6, -0.2, 9.5), 'blend': 3.0, 'radius': 12.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-35, 45), 'sy': (-25, 25), 'tw': (-35, 36)},
    {'name': 'chest', 'parent': 'spine', 'joint': 'ball', 'pivot': (1.6, -0.2, 9.5), 'end': (4.5, -0.1, 18.5), 'blend': 3.0, 'radius': 12.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-20, 36), 'sy': (-20, 20), 'tw': (-40, 40)},
    {'name': 'neck', 'parent': 'chest', 'joint': 'ball', 'pivot': (4.5, -0.1, 18.5), 'end': (5.5, -0.1, 21.0), 'blend': 1.2, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-25, 35), 'sy': (-25, 25), 'tw': (-35, 35)},
    {'name': 'head', 'parent': 'neck', 'joint': 'ball', 'pivot': (5.5, -0.1, 21.0), 'end': (7.5, -0.1, 27.0), 'blend': 1.0, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-25, 15), 'sy': (-20, 20), 'tw': (-20, 20)},
    {'name': 'clavicle_l', 'parent': 'chest', 'joint': 'ball', 'pivot': (3.5, 2.0, 17.0), 'end': (3.5, 8.5, 17.0), 'blend': 2.0, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 0, 1), 'sx': (-15, 35), 'sy': (-15, 35), 'tw': (-65, 45)},
    {'name': 'upperarm_l', 'parent': 'clavicle_l', 'joint': 'ball', 'pivot': (3.5, 8.5, 17.0), 'end': (1.6, 9.0, 10.8), 'blend': 3.5, 'radius': 7.5, 'neutral': (0, 0.17, -1), 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-60, 60), 'sy': (-30, 50), 'tw': (-40, 20)},
    {'name': 'forearm_l', 'parent': 'upperarm_l', 'joint': 'hinge', 'pivot': (1.6, 9.0, 10.8), 'end': (6.0, 13.5, 1.5), 'refine': True, 'blend': 1.6, 'radius': 4.5, 'range': (0, 140)},
    {'name': 'hand_l', 'parent': 'forearm_l', 'joint': 'ball', 'pivot': (6.0, 13.5, 1.5), 'end': (8.0, 15.5, -1.5), 'refine': True, 'blend': 0.6, 'radius': 3.5, 'fwd': (0, 0, 1), 'side': (0, -1, 0), 'sx': (-30, 30), 'sy': (-30, 30), 'tw': (-30, 30)},
    {'name': 'clavicle_r', 'parent': 'chest', 'joint': 'ball', 'pivot': (3.5, -2.5, 17.0), 'end': (3.5, -9.0, 17.5), 'blend': 2.0, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 0, 1), 'sx': (-15, 35), 'sy': (-15, 35), 'tw': (-65, 45)},
    {'name': 'upperarm_r', 'parent': 'clavicle_r', 'joint': 'ball', 'pivot': (3.5, -9.0, 17.5), 'end': (1.9, -11.0, 11.5), 'blend': 3.5, 'radius': 7.5, 'neutral': (0, -0.17, -1), 'fwd': (1, 0, 0), 'side': (0, -1, 0), 'sx': (-35, 60), 'sy': (-30, 50), 'tw': (-20, 40)},
    {'name': 'forearm_r', 'parent': 'upperarm_r', 'joint': 'hinge', 'pivot': (1.9, -11.0, 11.5), 'end': (8.3, -12.0, 2.5), 'refine': True, 'blend': 1.6, 'radius': 4.5, 'range': (0, 140)},
    {'name': 'hand_r', 'parent': 'forearm_r', 'joint': 'ball', 'pivot': (8.3, -12.0, 2.5), 'end': (11.0, -13.0, -1.0), 'refine': True, 'blend': 0.6, 'radius': 3.5, 'fwd': (0, 0, 1), 'side': (0, 1, 0), 'sx': (-30, 30), 'sy': (-30, 30), 'tw': (-30, 30)},
    {'name': 'thigh_l', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (0.8, 4.5, -2.0), 'end': (-0.3, 5.9, -13.5), 'blend': 2.6, 'radius': 8.0, 'neutral': (0, 0.08, -1), 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-30, 65), 'sy': (-20, 45), 'tw': (-30, 30)},
    {'name': 'shin_l', 'parent': 'thigh_l', 'joint': 'hinge', 'pivot': (-0.3, 5.9, -13.5), 'end': (1.2, 7.4, -21.0), 'refine': True, 'blend': 2.6, 'radius': 6.0, 'axis': (0, 1, 0), 'range': (0, 130)},
    {'name': 'foot_l', 'parent': 'shin_l', 'joint': 'ball', 'pivot': (1.2, 7.4, -21.0), 'end': (6.5, 7.6, -23.5), 'refine': True, 'blend': 1.0, 'radius': 4.0, 'fwd': (0, 0, 1), 'side': (0, 1, 0), 'sx': (-25, 30), 'sy': (-10, 10), 'tw': (-12, 12)},
    {'name': 'thigh_r', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (2.5, -4.0, -2.0), 'end': (3.5, -7.5, -13.5), 'blend': 2.6, 'radius': 8.0, 'neutral': (0, -0.08, -1), 'fwd': (1, 0, 0), 'side': (0, -1, 0), 'sx': (-30, 65), 'sy': (-20, 45), 'tw': (-30, 30)},
    {'name': 'shin_r', 'parent': 'thigh_r', 'joint': 'hinge', 'pivot': (3.5, -7.5, -13.5), 'end': (5.1, -8.5, -21.0), 'refine': True, 'blend': 2.6, 'radius': 6.0, 'axis': (0, 1, 0), 'range': (0, 130)},
    {'name': 'foot_r', 'parent': 'shin_r', 'joint': 'ball', 'pivot': (5.1, -8.5, -21.0), 'end': (10.5, -8.7, -23.5), 'refine': True, 'blend': 1.0, 'radius': 4.0, 'fwd': (0, 0, 1), 'side': (0, -1, 0), 'sx': (-25, 30), 'sy': (-10, 10), 'tw': (-12, 12)},
    {'name': 'weapon', 'parent': 'hand_r', 'joint': 'fixed', 'pivot': (9.5, -12.7, 0.0), 'end': (32.4, -19.9, 23.8)},
]
DCROSSBOW_SKELETON = [
    {'name': 'pelvis', 'parent': None, 'joint': 'root', 'pivot': (1.73, 0.2, -2), 'end': (1.69, 0.74, 3)},
    {'name': 'spine', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (1.69, 0.74, 3), 'end': (1.64, 1.28, 9.4), 'blend': 3.0, 'radius': 12.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-35, 45), 'sy': (-25, 25), 'tw': (-35, 36)},
    {'name': 'chest', 'parent': 'spine', 'joint': 'ball', 'pivot': (1.64, 1.28, 9.4), 'end': (5, 0.99, 18.8), 'blend': 3.0, 'radius': 12.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-20, 36), 'sy': (-20, 20), 'tw': (-40, 40)},
    {'name': 'neck', 'parent': 'chest', 'joint': 'ball', 'pivot': (5, 0.99, 18.8), 'end': (6.01, 1.2, 21), 'blend': 1.2, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-25, 35), 'sy': (-25, 25), 'tw': (-35, 35)},
    {'name': 'head', 'parent': 'neck', 'joint': 'ball', 'pivot': (6.01, 1.2, 21), 'end': (7.74, 0.94, 26), 'blend': 1.0, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-25, 15), 'sy': (-20, 20), 'tw': (-20, 20)},
    {'name': 'clavicle_l', 'parent': 'chest', 'joint': 'ball', 'pivot': (3.44, 2.72, 16.7), 'end': (4.74, 9.22, 14.3), 'blend': 2.0, 'radius': 6.0, 'neutral': (0, 1, 0), 'fwd': (1, 0, 0), 'side': (0, 0, 1), 'sx': (-15, 35), 'sy': (-25, 35), 'tw': (-65, 45)},
    {'name': 'upperarm_l', 'parent': 'clavicle_l', 'joint': 'ball', 'pivot': (4.74, 9.22, 14.3), 'end': (6.24, 9.42, 7.6), 'blend': 3.5, 'radius': 7.5, 'neutral': (0, 0.17, -1), 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-60, 60), 'sy': (-30, 50), 'tw': (-40, 20)},
    {'name': 'forearm_l', 'parent': 'upperarm_l', 'joint': 'hinge', 'pivot': (6.24, 9.42, 7.6), 'end': (10.44, 2.32, -0.1), 'refine': True, 'blend': 1.6, 'radius': 4.5, 'range': (0, 140)},
    {'name': 'hand_l', 'parent': 'forearm_l', 'joint': 'ball', 'pivot': (10.44, 2.32, -0.1), 'end': (11.54, 1.62, -4.1), 'refine': True, 'blend': 0.6, 'radius': 3.5, 'fwd': (0, 0, 1), 'side': (0, -1, 0), 'sx': (-30, 30), 'sy': (-30, 30), 'tw': (-30, 30)},
    {'name': 'clavicle_r', 'parent': 'chest', 'joint': 'ball', 'pivot': (2.13, -1.59, 16.7), 'end': (2.13, -8.09, 17.2), 'blend': 2.0, 'radius': 6.0, 'fwd': (1, 0, 0), 'side': (0, 0, 1), 'sx': (-15, 35), 'sy': (-15, 35), 'tw': (-65, 45)},
    {'name': 'upperarm_r', 'parent': 'clavicle_r', 'joint': 'ball', 'pivot': (2.13, -8.09, 17.2), 'end': (0.53, -12.89, 14.1), 'blend': 3.5, 'radius': 7.5, 'neutral': (0, -0.17, -1), 'fwd': (1, 0, 0), 'side': (0, -1, 0), 'sx': (-35, 60), 'sy': (-30, 50), 'tw': (-20, 40)},
    {'name': 'forearm_r', 'parent': 'upperarm_r', 'joint': 'hinge', 'pivot': (0.53, -12.89, 14.1), 'end': (4.73, -8.09, 8.9), 'refine': True, 'blend': 3.0, 'radius': 4.5, 'range': (0, 140)},
    {'name': 'hand_r', 'parent': 'forearm_r', 'joint': 'ball', 'pivot': (4.73, -8.09, 8.9), 'end': (6.33, -5.69, 5.6), 'refine': True, 'blend': 0.6, 'radius': 3.5, 'fwd': (0, 0, 1), 'side': (0, 1, 0), 'sx': (-30, 30), 'sy': (-30, 30), 'tw': (-30, 30)},
    {'name': 'thigh_l', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (0.04, 4.63, -3), 'end': (1.93, 4.74, -14), 'blend': 2.6, 'radius': 8.0, 'neutral': (0, 0.08, -1), 'fwd': (1, 0, 0), 'side': (0, 1, 0), 'sx': (-30, 65), 'sy': (-20, 45), 'tw': (-30, 30)},
    {'name': 'shin_l', 'parent': 'thigh_l', 'joint': 'hinge', 'pivot': (1.93, 4.74, -14), 'end': (3.26, 6.79, -21), 'refine': True, 'blend': 2.6, 'radius': 6.0, 'axis': (0, 1, 0), 'range': (0, 130)},
    {'name': 'foot_l', 'parent': 'shin_l', 'joint': 'ball', 'pivot': (3.26, 6.79, -21), 'end': (7.52, 9.04, -23.5), 'refine': True, 'blend': 1.0, 'radius': 4.0, 'fwd': (0, 0, 1), 'side': (0, 1, 0), 'sx': (-25, 30), 'sy': (-10, 10), 'tw': (-12, 12)},
    {'name': 'thigh_r', 'parent': 'pelvis', 'joint': 'ball', 'pivot': (1.91, -4.39, -3), 'end': (3.02, -4.43, -14), 'blend': 2.6, 'radius': 8.0, 'neutral': (0, -0.08, -1), 'fwd': (1, 0, 0), 'side': (0, -1, 0), 'sx': (-30, 65), 'sy': (-20, 45), 'tw': (-30, 30)},
    {'name': 'shin_r', 'parent': 'thigh_r', 'joint': 'hinge', 'pivot': (3.02, -4.43, -14), 'end': (3.93, -7.95, -21), 'refine': True, 'blend': 2.6, 'radius': 6.0, 'axis': (0, 1, 0), 'range': (0, 130)},
    {'name': 'foot_r', 'parent': 'shin_r', 'joint': 'ball', 'pivot': (3.93, -7.95, -21), 'end': (8.31, -5.56, -23.5), 'refine': True, 'blend': 1.0, 'radius': 4.0, 'fwd': (0, 0, 1), 'side': (0, -1, 0), 'sx': (-25, 30), 'sy': (-10, 10), 'tw': (-12, 12)},
    {'name': 'weapon', 'parent': 'hand_r', 'joint': 'fixed', 'pivot': (6.73, -8.49, 6.3), 'end': (20.33, 13.11, -10.7)},
]

AD_ARMS = ['%s_%s' % (b, s) for s in 'lr' for b in ('clavicle', 'upperarm', 'forearm', 'hand')]

# The death guard's and the crossbow knight's (one body) helmet and face whole on the head: the chest had half of the jaw and
# the helmet's sides, which stayed behind as the head turned (ogrehead). Their necks: rig2_necks.py.
AD_HEAD = {v: {'head': 1.0} for v in (11, 13, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 54, 64, 82, 91, 104, 105, 106, 107,
                                      112, 195, 197, 198, 199, 200, 202, 207, 216, 248, 262, 263, 264, 269)}


RIGS = {
    'hknight': dict(build='vrhknight', models=['vrhknight'], skeleton=HKNIGHT_SKELETON,
                    gun=list(range(42, 59)) + list(range(332, 366)) + list(range(525, 533)),
                    thick=dict(pelvis=8.0, spine=8.5, chest=8.5, neck=4.0, head=5.5, clavicle=3.5, upperarm=3.5,
                               forearm=3.0, hand=2.3, thigh=4.2, shin=3.5, foot=2.8),
                    # the helmet and the face the head's (the chest's thick capsule reaches up into them)
                    # (the jaw's front, z 24, too: on the chest it turned over as the head bowed; the back of the neck below
                    # the helmet, z 26, stays the neck's or the chest's: as the head's it pulled the shoulders' backs); the skirt's top, above
                    # the hips, the pelvis's (as the enforcer's: on the thigh or the spine it turned back as either moved)
                    region_rules=[('head', lambda p, r: (p[2] >= 27.5 or (p[2] >= 24.0 and p[0] >= 3.0) or (p[2] >= 23.0 and p[0] >= 7.0))
                                   and -7.5 <= p[1] <= 7.5 and r in ('chest', 'neck')),
                                  ('pelvis', lambda p, r: -1.0 <= p[2] <= 12.0 and (r.startswith('thigh') or
                                                                                   r in ('spine', 'chest')))],
                    # the gauntlets' back corners (by the pommel) the hands' (they took the upper arm's weight)
                    region_fix=dict([(v, 'hand_r') for v in (494, 484, 479, 495, 301, 293)] +
                                    [(v, 'hand_l') for v in (473, 464, 465, 466, 308, 310)]),
                    no_skip=[('upperarm_r', 'forearm_r', 'hand_r'), ('upperarm_l', 'forearm_l', 'hand_l')],
                    # (the left shoulder's back by the neck: the head's weight smoothed onto it turned it over as the head bowed)
                    # (the back of the right knee's ring a third the shin's: half, it rose into the hem's back at the knee's
                    # deepest bends, the edge squeezed to 0.19 and the hem's triangle turned over; a quarter, the ring below)
                    # (each gauntlet's cuff back, its four corners by the pommel, the hand's armour: half of it the
                    # forearm's, the cuff's edge squeezed to 0.29 as the wrist turned and folded 173)
                    weights_fix={314: {'clavicle_l': 0.5, 'upperarm_l': 0.5},
                                 **{v: {'thigh_r': 0.64, 'shin_r': 0.36} for v in (387, 389, 390)},
                                 **{v: {'hand_l': 0.9, 'forearm_l': 0.1} for v in (464, 465, 466, 473)},
                                 **{v: {'hand_r': 0.9, 'forearm_r': 0.1} for v in (478, 484, 492, 494)},
                                 # (the throat under the jaw more the head's: at 0.39 the chin met it as he nodded)
                                 74: {'head': 0.55, 'chest': 0.45},
                                 # (the right shoulder's top beside the helmet, under the pauldron, less the head's: at
                                 # 0.27 and 0.35 it turned over as the head and the arm moved together)
                                 421: {'upperarm_r': 0.45, 'clavicle_r': 0.25, 'chest': 0.15, 'head': 0.15},
                                 419: {'head': 0.25, 'upperarm_r': 0.4, 'clavicle_r': 0.25, 'chest': 0.1}},
                    # (the shoulders under the pauldrons, the head's share the chest's: they swung out as he looked aside)
                    paint=NECKS['hknight'],
                    # each hip's hem ring (the skirt's bottom, the thigh's top) turns as one: its triangles turned over as
                    # the leg rose; the backs of the knees and the left cuff's top (folded at the knees' and elbow's most)
                    ties=[[117, 135, 136, 138, 139, 173, 174, 175, 176], [123, 133, 134, 137, 140, 153, 154, 155, 158],
                          [101, 167, 399], [387, 389, 390], [470, 449, 469]],
                    # the horns ride the head; each pauldron and its three spikes its clavicle (on the upper arm it
                    # swung and twisted with every arm move, into the head and across the chest: on the girdle it rises
                    # with the shoulder and the arm moves under it); each elbow's spike its upper arm
                    pieces={0: 'head', 17: 'head', 366: 'clavicle_r', 37: 'clavicle_r', 38: 'clavicle_r',
                            39: 'clavicle_r', 34: 'upperarm_r', 367: 'clavicle_l', 36: 'clavicle_l', 40: 'clavicle_l',
                            41: 'clavicle_l', 35: 'upperarm_l'},
                    max_hops=3, weld_gun=False),
    'dguard': dict(build='vrdguard', models=['vrdguard'], skeleton=DGUARD_SKELETON, gun=list(range(544, 585)),
                   thick=dict(pelvis=7.0, spine=7.5, chest=7.5, neck=3.5, head=5.0, clavicle=3.5, upperarm=3.5,
                              forearm=2.8, hand=2.0, thigh=4.0, shin=3.0, foot=2.6),
                   # (the fists rest on the tabard: its vertices beside them took the arm's region; adrigfix)
                   islands=AD_ARMS, paint={**AD_HEAD, **NECKS['dguard']}, max_hops=3, weld_gun=False),
    'dcrossbow': dict(build='vrdcrossbow', models=['vrdcrossbow'], skeleton=DCROSSBOW_SKELETON,
                      gun=list(range(772, 1120)),  # (his own poses since unsharead: no poses_from)
                      thick=dict(pelvis=7.0, spine=7.5, chest=7.5, neck=3.5, head=5.0, clavicle=3.5, upperarm=3.5,
                                 forearm=2.8, hand=2.0, thigh=4.0, shin=3.0, foot=2.6),
                      # (the body, its first 544 vertices, labelled as the death guard's: build dguard first; adrigfix)
                      regions_from=('vrdguard', 544), regions_keep=['clavicle_r', 'upperarm_r', 'forearm_r', 'hand_r'],
                      islands=AD_ARMS, paint={**AD_HEAD, **NECKS['dcrossbow']}, max_hops=3, weld_gun=False),
    'knight': dict(build='vrknight', models=['vrknight'], skeleton=KNIGHT_SKELETON,
                   gun=[334, 335, 336, 363, 364, 365, 524] + list(range(535, 541)) + list(range(557, 649)),
                   thick=dict(pelvis=7.0, spine=7.5, chest=7.5, neck=3.5, head=5.0, clavicle=3.5, upperarm=3.5,
                              forearm=2.8, hand=2.0, thigh=4.0, shin=3.0, foot=2.6),
                   # the helmet and the face (above the pads' tops, between them) the head's: the chest's thick capsule
                   # reached up into them
                   region_rules=[('head', lambda p, r: p[2] >= 18.0 and -2.5 <= p[1] <= 6.0 and r in ('chest', 'neck'))],
                   # (the sword's weight was carried onto the left pad and the neck: long red spikes from the shoulder
                   # as the arms moved)
                   max_hops=3, weld_gun=False),
    # the ogre (ogrearmed): made on id's own ogre.mdl, less what his hands hold, and its bones carried to the armed ogre's
    # neutral stand (ogre_stand.py: his model's first nine frames are carried with them, make_vrgrunt.py)
    'ogre': dict(ogre_stand.RIG, build='ogre', models=['vrogre'], skeleton=ogre_stand.SKELETON,
                 drop=set(ogre_stand.GUN), carry=lambda bones: ogre_stand.neutral(bones)[1]),
    'grunt': dict(build='vrgrunt', models=['vrgrunt', 'soldier'], skeleton=GRUNT_SKELETON,
                  gun=list(range(463, 549))),  # soldier.mdl's gun (make_vrgrunt.py's list): the `weapon` bone
    'enforcer': dict(build='vrenforcer', models=['vrenforcer', 'enforcer'], skeleton=ENFORCER_SKELETON,
                     gun=[22, 23, 100] + list(range(400, 431)) + list(range(455, 479)),  # the laser rifle's
                     pieces={285: 'chest', 9: 'chest', 0: 'pelvis'},  # the power pack, its antenna block, the belt's
                     shoulder_web=13.0,
                     max_hops=3,  # (the helmet's weight was carried onto the right pad: folds as the arm rose)
                     # (his legs have few vertices: a hip's ring, a knee's ring, a boot's top and its sole, long
                     # triangles between: the shins and feet held to their own blends, the boot's top not washed to
                     # the thigh's over the long triangles)
                     region_alpha=dict(hand=4.0, foot=4.0, head=2.0, shin=4.0),
                     # the back of each knee ring (a small triangle half way between the thigh and the shin) turns as
                     # one piece: it collapsed and turned over past a bend of 80 degrees
                     ties=[[228, 209, 211], [226, 198, 221],
                           # the right pad's front inner edge (two triangles): folded 151-177 as the arm twisted 20 in
                           [84, 147, 150, 154]],
                     # the elbow's block none of the fist's weight, the fist's back none of the upper arm's (the
                     # forearm's): the hand's turn dragged the elbow, the elbow's the fist (the wrist with its elbow:
                     # 2 flipped; stage 2b)
                     no_skip=[('upperarm_r', 'forearm_r', 'hand_r')],
                     # the left pad's back edge mostly the arm's (half the clavicle's, it turned over as the arm swung
                     # back past 7 degrees behind straight down; so, clean to 52)
                     weights_fix={v: {'upperarm_l': 0.8, 'clavicle_l': 0.2} for v in (129, 177, 144)},

                     # the helmet (z 25..33, y -5.1..2.7) the head's: the chest's thick capsule reaches up into it; the
                     # hips' top ring, above the joints, the pelvis's: on the thigh it turned back as the leg rose; the
                     # boots below the ankles the feet's (the heel was the shin's: the sole folded as the foot turned)
                     region_rules=[('head', lambda p, r: p[2] >= 24.8 and -5.4 <= p[1] <= 3.0),
                                   ('pelvis', lambda p, r: p[2] >= 0.5 and r.startswith('thigh')),
                                   ('foot_l', lambda p, r: p[2] <= -22.0 and p[1] > 0),
                                   ('foot_r', lambda p, r: p[2] <= -22.0 and p[1] < 0)],
                     # the shoulder pads (18 vertices each) rigid on their upper arms: armour turns whole with the arm,
                     # the skin between the pad and the chest blends
                     rigid_fix_off=dict([(v, 'upperarm_l') for v in range(129, 147)] +
                                    [(v, 'upperarm_r') for v in range(147, 165)]),
                     thick=dict(pelvis=7.5, spine=8.0, chest=8.0, neck=3.0, head=5.0, clavicle=3.5, upperarm=4.0,
                                forearm=3.0, hand=2.3, thigh=4.5, shin=4.0, foot=3.0)),
}


def add(a, b): return (a[0] + b[0], a[1] + b[1], a[2] + b[2])
def sub(a, b): return (a[0] - b[0], a[1] - b[1], a[2] - b[2])
def mul(a, s): return (a[0] * s, a[1] * s, a[2] * s)
def dot(a, b): return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
def cross(a, b): return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])
def length(a): return math.sqrt(dot(a, a))


def norm(a):
    n = length(a)
    return mul(a, 1.0 / n) if n > 1e-9 else (0.0, 0.0, 0.0)


def smoothstep(t):
    t = min(max(t, 0.0), 1.0)
    return t * t * (3 - 2 * t)


def closest_on_segment(p, a, b):
    ab = sub(b, a)
    t = dot(sub(p, a), ab) / max(dot(ab, ab), 1e-9)
    return add(a, mul(ab, min(max(t, 0.0), 1.0)))


def seg_hits_tri(o, e, a, b, c):
    """Whether the segment o..e crosses triangle abc (Moller-Trumbore), away from its ends."""
    d = sub(e, o)
    e1, e2 = sub(b, a), sub(c, a)
    p = cross(d, e2)
    det = dot(e1, p)
    if abs(det) < 1e-12:
        return False
    inv = 1.0 / det
    s = sub(o, a)
    u = dot(s, p) * inv
    if u < 0 or u > 1:
        return False
    q = cross(s, e1)
    v = dot(d, q) * inv
    if v < 0 or u + v > 1:
        return False
    t = dot(e2, q) * inv
    return 0.02 < t < 0.98


class Mesh:
    def __init__(self, path, drop=()):
        tris, frames = cmh.read(path)
        tris = [t for t in tris if not any(v in drop for v in t[1:])]  # (drop: a held weapon's vertices)
        self.tris = [t[1:] for t in tris]
        self.rest = frames[0]
        self.nv = len(self.rest)
        topo = cmh.Topology(tris, frames)
        self.weld = topo.weld
        self.used = sorted({v for t in self.tris for v in t})
        nb = {v: {} for v in range(self.nv)}
        for t in self.tris:
            for k in range(3):
                a, b = t[k], t[(k + 1) % 3]
                d = max(length(sub(self.rest[a], self.rest[b])), 0.05)
                nb[a][b] = 1.0 / d
                nb[b][a] = 1.0 / d
        self.nbrs = nb
        # (welded copies are neighbours: the smoothing crosses the seams)
        groups = {}
        for v, w in enumerate(self.weld):
            groups.setdefault(w, []).append(v)
        self.groups = [g for g in groups.values() if len(g) > 1]
        for g in self.groups:
            for a in g:
                for b in g:
                    if a != b:
                        nb[a][b] = 1.0

    def piece(self, seed):
        """The vertices of the separate piece (welded, connected) that holds `seed`."""
        seen, todo = {seed}, [seed]
        while todo:
            for u in self.nbrs[todo.pop()]:
                if u not in seen:
                    seen.add(u)
                    todo.append(u)
        return sorted(seen)

    def section_centre(self, point, normal):
        """The centroid of the loop of the mesh's section by the plane (point, normal) nearest `point`."""
        segs = []
        for t in self.tris:
            p = [self.rest[i] for i in t]
            cut = []
            for k in range(3):
                a, b = p[k], p[(k + 1) % 3]
                da, db = dot(sub(a, point), normal), dot(sub(b, point), normal)
                if (da < 0) != (db < 0):
                    s = da / (da - db)
                    cut.append(add(a, mul(sub(b, a), s)))
            if len(cut) == 2:
                segs.append(cut)
        if not segs:
            return point
        # Group the segments into loops by shared end points (rounded)
        key = lambda q: tuple(round(c, 3) for c in q)
        parent = {}

        def find(x):
            while parent.setdefault(x, x) != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x
        for a, b in segs:
            parent[find(key(a))] = find(key(b))
        loops = {}
        for a, b in segs:
            loops.setdefault(find(key(a)), []).append((a, b))
        # the plane's axes (for the containment test)
        ax = norm(cross(normal, (0, 0, 1) if abs(normal[2]) < 0.9 else (1, 0, 0)))
        ay = cross(normal, ax)

        def inside(segl):
            px, py = dot(point, ax), dot(point, ay)
            odd = False
            for a, b in segl:
                ax_, ay_, bx_, by_ = dot(a, ax), dot(a, ay), dot(b, ax), dot(b, ay)
                if (ay_ > py) != (by_ > py) and px < ax_ + (py - ay_) * (bx_ - ax_) / (by_ - ay_):
                    odd = not odd
            return odd
        best, bestd = None, 1e30
        for segl in loops.values():
            if not inside(segl):
                continue
            # the area centroid of the loop's polygon (a fan from its mean point, in the plane)
            m = (0.0, 0.0, 0.0)
            for a, b in segl:
                m = add(m, add(a, b))
            m = mul(m, 0.5 / len(segl))
            area, cen = 0.0, (0.0, 0.0, 0.0)
            for a, b in segl:
                ar = abs(dot(cross(sub(a, m), sub(b, m)), normal)) * 0.5
                area += ar
                cen = add(cen, mul(add(add(a, b), m), ar / 3.0))
            c = mul(cen, 1.0 / area) if area > 1e-6 else m
            # the smallest loop round the authored point (a limb's, not the body's round it)
            if area < bestd:
                best, bestd = c, area
        return best if best is not None else point


def build(mesh, cfg, quiet=False):
    cfg = dict(DEFAULTS, **cfg)
    gun = set(cfg['gun'])
    bones = [dict(b) for b in cfg['skeleton']]
    index = {b['name']: i for i, b in enumerate(bones)}
    for b in bones:
        b['pidx'] = index[b['parent']] if b['parent'] else -1
    # 1. joints refined to their sections' middles
    for b in bones:
        if not b.get('refine'):
            continue
        p = bones[b['pidx']]
        pd = norm(sub(b['pivot'], p['pivot']))
        cd = norm(sub(b['end'], b['pivot']))
        n = norm(add(pd, cd))
        c = mesh.section_centre(b['pivot'], n)
        if not quiet:
            print('  %-11s pivot %s -> %s (%.2f)' % (b['name'], fmt(b['pivot']), fmt(c), length(sub(c, b['pivot']))))
        c = add(c, b.get('nudge', (0.0, 0.0, 0.0)))  # (a joint moved off its section's middle: a knee's toward its back)
        b['pivot'] = c
        p['end'] = c if p['joint'] != 'root' else p['end']
    # ends of the bones that end at a child's pivot follow it (a chain's)
    for b in bones:
        kids = [k for k in bones if k['pidx'] == index[b['name']] and k['joint'] != 'fixed']
        if len(kids) == 1 and b['joint'] != 'root':
            b['end'] = kids[0]['pivot']
    # 2. regions
    segbones = [i for i, b in enumerate(bones) if b['joint'] != 'fixed']
    region = [-1] * mesh.nv
    tri_pos = [tuple(mesh.rest[i] for i in t) for t in mesh.tris]
    for v in mesh.used:
        p = mesh.rest[v]
        # (the nearest capsule's surface: a bone's segment less its limb's thickness, so the wide torso's sides are its own)
        cands = sorted(segbones, key=lambda i: length(sub(closest_on_segment(p, bones[i]['pivot'], bones[i]['end']), p)) -
                       cfg['thick'].get(bones[i]['name'].rstrip('_lr').rstrip('_'), 2.5))
        region[v] = cands[0]
        def sees(q):
            lo = [min(p[k], q[k]) - 0.01 for k in range(3)]
            hi = [max(p[k], q[k]) + 0.01 for k in range(3)]
            for t, tp in zip(mesh.tris, tri_pos):
                if mesh.weld[v] in (mesh.weld[t[0]], mesh.weld[t[1]], mesh.weld[t[2]]):
                    continue
                if any(min(c[k] for c in tp) > hi[k] or max(c[k] for c in tp) < lo[k] for k in range(3)):
                    continue
                if seg_hits_tri(p, q, *tp):
                    return False
            return True
        for i in cands[:4]:
            # (seen from the nearest point of the bone or points either side of it: a vertex in a hollow, between a
            # thumb and a fist, still sees its own bone)
            a, b = bones[i]['pivot'], bones[i]['end']
            ab = sub(b, a)
            t0 = dot(sub(p, a), ab) / max(dot(ab, ab), 1e-9)
            if any(sees(add(a, mul(ab, min(max(t0 + dt, 0.0), 1.0)))) for dt in (0.0, -0.2, 0.2, -0.4, 0.4)):
                region[v] = i
                break
    for _ in range(2):
        new = list(region)
        for v in mesh.used:
            votes = {}
            for u, w in mesh.nbrs[v].items():
                if region[u] >= 0:
                    votes[region[u]] = votes.get(region[u], 0) + 1
            if votes:
                top = max(votes, key=votes.get)
                if top != region[v] and votes[top] > 0.6 * sum(votes.values()) and votes.get(region[v], 0) <= 1:
                    new[v] = top
        region = new
    # regions read from another rig of the same body (its first n vertices the same, vertex for vertex): each takes that
    # rig's strongest bone (AD's crossbow knight: his left fist rests on the tabard at rest, so the fist's underside went
    # to the pelvis and the tabard beside it to the arm; the death guard's arms hang free and his labels are clean)
    if cfg['regions_from']:
        base, n = cfg['regions_from']
        taken = 0
        for ln in open(os.path.join(ROOT, 'quakevr', 'rigs', base + '.rig2.txt')):
            t = ln.split()
            if len(t) >= 4 and t[0] == 'w' and int(t[1]) < min(n, mesh.nv) and t[2] in index and t[2] != 'weapon':
                ws = [(float(t[k + 1]), t[k]) for k in range(2, len(t), 2)]
                v, other = int(t[1]), max(ws)[1]
                # (regions_keep: this rig's own where both say one of those bones: the crossbow knight's right arm,
                # posed otherwise than the death guard's, keeps its own seams between the forearm and the hand)
                if other in cfg['regions_keep'] and bones[region[v]]['name'] in cfg['regions_keep']:
                    continue
                region[v] = index[other]
                taken += 1
        if not quiet:
            print('  regions of %d vertices from %s' % (taken, base))
    # hand-picked regions (REGION_FIX: a vertex the rules put on the wrong side of a seam, found by vr_rig2_check's details)
    for name, rule in cfg['region_rules']:
        new = list(region)
        for v in mesh.used:
            if rule(mesh.rest[v], bones[region[v]]['name']):
                new[v] = index[name]
        region = new
    for v, name in cfg['region_fix'].items():
        if v < mesh.nv:
            for u in range(mesh.nv):
                if mesh.weld[u] == mesh.weld[v]:
                    region[u] = index[name]
    # islands: a bone's region in pieces (over the mesh's edges and welds) keeps the piece nearest its bone; each other
    # piece goes whole to the region round it (AD's knights: a fist resting on the tabard took the tabard's vertices
    # beside it, which no edge joins to the arm, and dragged them up with every raised arm)
    # (only within the core's own piece of mesh: a separate piece, a shoulder pad, keeps its regions)
    pieceOf = {}
    for v in (mesh.used if cfg['islands'] else ()):
        if v not in pieceOf:
            for u in mesh.piece(v):
                pieceOf[u] = v
    for _ in range(4):
        changed = False
        for name in cfg['islands']:
            bi = index[name]
            th = cfg['thick'].get(name.rstrip('_lr').rstrip('_'), 2.5)
            left = {v for v in mesh.used if region[v] == bi}
            comps = []
            while left:
                s = left.pop()
                comp, todo = [s], [s]
                while todo:
                    for u in mesh.nbrs[todo.pop()]:
                        if u in left:
                            left.discard(u)
                            comp.append(u)
                            todo.append(u)
                comps.append(comp)
            if len(comps) < 2:
                continue
            def near(comp):
                return sum(1.0 / (1.0 + max(length(sub(closest_on_segment(mesh.rest[v], bones[bi]['pivot'],
                                                                             bones[bi]['end']), mesh.rest[v])) - th, 0.0))
                           for v in comp)
            core = max(comps, key=near)
            for comp in comps:
                if comp is core or pieceOf.get(comp[0]) != pieceOf.get(core[0]):
                    continue
                inside = set(comp)
                votes = {}
                for v in comp:
                    for u in mesh.nbrs[v]:
                        if u not in inside and region[u] >= 0 and region[u] != bi:
                            votes[region[u]] = votes.get(region[u], 0) + 1
                if votes:
                    top = max(votes, key=votes.get)
                    if not quiet:
                        print('  island of %d %s vertices (%s) -> %s' % (len(comp), name,
                              ' '.join(str(v) for v in sorted(comp)[:8]), bones[top]['name']))
                    for v in comp:
                        region[v] = top
                    changed = True
        if not changed:
            break
    # the gun: the weapon bone
    for v in cfg['gun']:
        if v < mesh.nv and v not in set(mesh.used):
            region[v] = index['weapon']
    for v in range(mesh.nv):
        if region[v] < 0:
            region[v] = index['weapon'] if v in gun else 0
    # the separate pieces that ride one bone whole (a backpack): rigid, as the gun
    rigid = {v for v in range(mesh.nv) if region[v] == index['weapon']}
    for v, name in cfg['rigid_fix'].items():
        for u in range(mesh.nv):
            if mesh.weld[u] == mesh.weld[v]:
                region[u] = index[name]
                rigid.add(u)
    for seed, name in cfg['pieces'].items():
        for v in mesh.piece(seed):
            region[v] = index[name]
            rigid.add(v)
    # 3. joint blends
    weights = [{region[v]: 1.0} for v in range(mesh.nv)]
    for ci, b in enumerate(bones):
        if b['joint'] in ('root', 'fixed'):
            continue
        pi = b['pidx']
        p = bones[pi]
        cd = norm(sub(b['end'], b['pivot']))
        pd = norm(sub(b['pivot'], p['pivot'])) if p['joint'] != 'root' else cd
        u = norm(add(pd, cd))
        w = b['blend']
        # (the parent's region and its parent's: the chest round a shoulder blends with the arm as the clavicle's does,
        # so the armpit and the shoulder's front and back have no rigid seam)
        gpi = p['pidx']
        for v in mesh.used:
            if region[v] not in (pi, ci, gpi) or v in rigid:
                continue
            x = mesh.rest[v]
            if length(sub(x, b['pivot'])) > b['radius']:
                continue
            s = dot(sub(x, b['pivot']), u)
            if abs(s) >= w:
                continue
            wc = smoothstep((s + w) / (2 * w))
            base = {pi: 1.0} if region[v] == ci else weights[v]
            out = {bo: ww * (1.0 - wc) for bo, ww in base.items()}
            out[ci] = out.get(ci, 0.0) + wc
            weights[v] = out
    # painted weights (weights_fix): set and kept, as a rigid vertex's
    for v, ws in cfg['weights_fix'].items():
        for u in range(mesh.nv):
            if mesh.weld[u] == mesh.weld[v]:
                weights[u] = {index[n]: w for n, w in ws.items()}
                rigid.add(u)
    # 4. smoothing: a screened diffusion of the blended weights over the surface (each vertex pulled to its step-3
    # weights by SMOOTH_ALPHA, to its neighbours' average by 1): every seam between regions, the joints' bands too,
    # eases over a few rings
    anchor = weights
    # (round the shoulders the arm is fused to the torso along its inner side: a wider web there, SHOULDER_ALPHA)
    # (the small parts, the fists and the feet, held to their own bone: a uniform smoothing washes them to half)
    alpha = [cfg['region_alpha'].get(bones[region[v]]['name'].rstrip('_lr').rstrip('_'), cfg['smooth_alpha'])
             for v in range(mesh.nv)]
    for b in bones:
        if b["name"].startswith("upperarm"):
            for v in mesh.used:
                if length(sub(mesh.rest[v], b["pivot"])) < cfg['shoulder_web']:
                    alpha[v] = cfg['shoulder_alpha']
    for v, a in cfg['hold'].items():
        for u in range(mesh.nv):
            if mesh.weld[u] == mesh.weld[v]:
                alpha[u] = a
    for _ in range(cfg['smooth_iters']):
        new = []
        for v in range(mesh.nv):
            if v not in mesh.nbrs or not mesh.nbrs[v] or v in rigid:
                new.append(anchor[v])
                continue
            acc = {}
            tot = 0.0
            for u, k in mesh.nbrs[v].items():
                for bo, ww in weights[u].items():
                    acc[bo] = acc.get(bo, 0.0) + k * ww
                tot += k
            a = alpha[v]
            out = {bo: ww / tot / (1 + a) for bo, ww in acc.items()}
            for bo, ww in anchor[v].items():
                out[bo] = out.get(bo, 0.0) + a * ww / (1 + a)
            new.append(out)
        weights = new
    # (no bone more than two joints from the vertex's own: the forearm's weight does not reach the chest along the
    # arm's fused inner side)
    def hops(a, b):
        up = {}
        x, d = a, 0
        while x >= 0:
            up[x] = d
            x, d = bones[x]['pidx'], d + 1
        x, d = b, 0
        while x not in up:
            x, d = bones[x]['pidx'], d + 1
        return d + up[x]
    for v in range(mesh.nv):
        kept = {bo: ww for bo, ww in weights[v].items() if hops(region[v], bo) <= cfg['max_hops']}
        if cfg['reach'] is not None and v in mesh.nbrs and v not in rigid:
            # (no weight of a bone beyond its reach: its capsule's surface plus `reach` units; the diffusion carried
            # a fist's weight up a fused arm's inside, a helmet's onto a shoulder pad)
            p = mesh.rest[v]
            kept = {bo: ww for bo, ww in kept.items() if bo == region[v] or
                    length(sub(closest_on_segment(p, bones[bo]['pivot'], bones[bo]['end']), p)) -
                    cfg['thick'].get(bones[bo]['name'].rstrip('_lr').rstrip('_'), 2.5) <= cfg['reach']}
        weights[v] = kept or {region[v]: 1.0}
    # (no_skip: a vertex of one end of a chain keeps none of the other end's weight, it goes to the bone between: the
    # enforcer's fist pulled the elbow's block along as the hand turned, the elbow pulled the fist's back to the upper arm)
    for a, mid, c in cfg['no_skip']:
        ia, im, ic = index[a], index[mid], index[c]
        for v in range(mesh.nv):
            w = weights[v]
            if v in rigid or region[v] not in (ia, ic):
                continue
            far = ic if region[v] == ia else ia
            if far in w:
                w[im] = w.get(im, 0.0) + w.pop(far)
    # 5. welds (and the tied groups: vertices given one set of weights, so their triangle turns as one piece)
    ties = [sorted({u for v in t for u in range(mesh.nv) if mesh.weld[u] == mesh.weld[v]}) for t in cfg['ties']]
    for g in mesh.groups + ties:
        if not cfg['weld_gun']:
            g = [v for v in g if v not in gun] if any(v not in gun for v in g) else g
        acc = {}
        for v in g:
            for bo, ww in weights[v].items():
                acc[bo] = acc.get(bo, 0.0) + ww / len(g)
        for v in g:
            weights[v] = dict(acc)
    for v, ws in cfg['paint'].items():
        for u in range(mesh.nv):
            if mesh.weld[u] == mesh.weld[v]:
                weights[u] = {index[n]: w for n, w in ws.items()}
    # 6. at most 4, none under 0.03, rounded
    out = []
    for v in range(mesh.nv):
        items = sorted(weights[v].items(), key=lambda kv: -kv[1])[:4]
        items = [(bo, ww) for bo, ww in items if ww >= 0.03] or items[:1]
        tot = sum(ww for _, ww in items)
        items = [(bo, round(ww / tot, 3)) for bo, ww in items]
        drift = round(1.0 - sum(ww for _, ww in items), 3)
        items[0] = (items[0][0], round(items[0][1] + drift, 3))
        out.append(items)
    return bones, region, out


def frame_of(b):
    """A ball joint's neutral direction and its swing axes' directions (fwd, side) made orthonormal."""
    rest = norm(sub(b['end'], b['pivot']))
    n = norm(b['neutral']) if b.get('neutral') else rest
    f = norm(sub(b['fwd'], mul(n, dot(b['fwd'], n))))
    s = norm(sub(b['side'], add(mul(n, dot(b['side'], n)), mul(f, dot(b['side'], f)))))
    return n, f, s


def hinge_axis(b, parent):
    pd = norm(sub(b['pivot'], parent['pivot']))
    cd = norm(sub(b['end'], b['pivot']))
    if b.get('axis'):
        # an authored axis (a knee nearly straight at rest: its bones' own cross product would tilt it sideways); the
        # rest bend about it as the engine measures it (vr_rig2.cpp bendOf)
        a = norm(b['axis'])
        p, q = sub(pd, mul(a, dot(pd, a))), sub(cd, mul(a, dot(cd, a)))
        return a, math.degrees(math.atan2(dot(cross(p, q), a), dot(p, q)))
    a = cross(pd, cd)
    return norm(a), math.degrees(math.atan2(length(a), dot(pd, cd)))


def fmt(p):
    return '%.3f %.3f %.3f' % tuple(0.0 if abs(c) < 5e-4 else c for c in p)


def write(path, model, bones, weights, poses_from=None):
    lines = ['qvrrig2 1', 'model %s' % model,
             '# Made by Misc/quakevr/make_rig2.py (its header: the method); hand-editable. Model units, x forward,',
             '# y left, z up; degrees. bone <name> <parent|-> <root|ball|hinge|fixed> pivot <xyz> end <xyz>',
             '#   ball: neutral <xyz> fwd <xyz> side <xyz> swingx <min max> swingy <min max> twist <min max>',
             '#   hinge: axis <xyz> range <min max> (its bend from straight; the rest pose\'s own bend measured)',
             '# w <vertex> <bone> <weight> ... (up to 4, summing to 1)']
    if poses_from:
        # (its Rig Studio poses, override tracks and sequences are that model's: the same bones; RIGSTUDIO.md)
        lines.append('poses_from %s' % poses_from)
    for b in bones:
        s = 'bone %s %s %s pivot %s end %s' % (b['name'], b['parent'] or '-', b['joint'], fmt(b['pivot']), fmt(b['end']))
        if b['joint'] == 'ball':
            n, f, sd = frame_of(b)
            s += ' neutral %s fwd %s side %s swingx %g %g swingy %g %g twist %g %g' % (
                fmt(n), fmt(f), fmt(sd), b['sx'][0], b['sx'][1], b['sy'][0], b['sy'][1], b['tw'][0], b['tw'][1])
        elif b['joint'] == 'hinge':
            a, bend = hinge_axis(b, bones[b['pidx']])
            s += ' axis %s range %g %g' % (fmt(a), b['range'][0], b['range'][1])
            b['restbend'] = bend
        lines.append(s)
    for v, items in enumerate(weights):
        lines.append('w %d %s' % (v, ' '.join('%s %g' % (bones[bo]['name'], ww) for bo, ww in items)))
    with open(path, 'w', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


COLORS = [(230, 230, 230), (230, 160, 60), (240, 220, 60), (160, 220, 240), (240, 120, 200), (90, 200, 90),
          (60, 160, 255), (40, 220, 200), (200, 120, 255), (90, 200, 90), (255, 90, 90), (255, 160, 40),
          (200, 120, 255), (60, 120, 255), (120, 255, 120), (255, 255, 120), (255, 60, 60), (255, 140, 200),
          (255, 255, 120), (128, 128, 128)]


def preview(mesh, bones, region, weights, path):
    zs = [mesh.rest[v][2] for v in mesh.used]
    S, W = 12, 480
    H, cy = int((max(zs) - min(zs) + 6) * S), (max(zs) + 3) * S
    c = Canvas(3 * W, H)
    views = [(lambda p: (W / 2 + S * p[1], cy - S * p[2], p[0]), (1, 0, 0)),
             (lambda p: (W + W / 2 + S * p[0], cy - S * p[2], -p[1]), (0, -1, 0)),
             (lambda p: (2 * W + W / 2 - S * p[0], cy - S * p[2], p[1]), (0, 1, 0))]
    for view, d in views:
        order = sorted(mesh.tris, key=lambda t: sum(view(mesh.rest[i])[2] for i in t))
        for t in order:
            a, b, e = (mesh.rest[i] for i in t)
            n = cross(sub(b, a), sub(e, a))
            sh = dot(n, d) / max(length(n), 1e-9)
            if sh <= 0:
                continue
            col = [0.0, 0.0, 0.0]
            for i in t:
                for bo, ww in weights[i]:
                    for k in range(3):
                        col[k] += COLORS[bo % len(COLORS)][k] * ww / 3.0
            k = 0.35 + 0.65 * sh
            c.tri(view(a), view(b), view(e), tuple(int(x * k) for x in col))
        for b in bones:
            pa, pe = view(b['pivot']), view(b['end'])
            c.line(pa[0], pa[1], pe[0], pe[1], (255, 255, 255))
            c.dot(pa[0], pa[1], (255, 30, 30), 3)
    c.save(path)


def main():
    args = sys.argv[1:]
    quiet = '--quiet' in args
    prev = args[args.index('--preview') + 1] if '--preview' in args else None
    names = [a for a in args if a in RIGS or a == 'all']
    if not names or 'all' in names:
        names = [n for n in RIGS if n not in ('dguard', 'dcrossbow')]  # (those need --mesh: AD's mesh, dumped)
    names = list(RIGS) if not names or 'all' in names else names
    # --set <bone>.<field>=<python literal> (or <field>=... for the rig's own choices): a try without editing the tables,
    # e.g. --set shin_l.blend=1.5 --set smooth_iters=20 (then vr_rig2_check)
    sets = [args[i + 1] for i, a in enumerate(args) if a == '--set']
    for rig in names:
        cfg = dict(RIGS[rig], skeleton=[dict(b) for b in RIGS[rig]['skeleton']])
        for s in sets:
            key, val = s.split('=', 1)
            if '.' in key:
                bone, field = key.split('.', 1)
                [b for b in cfg['skeleton'] if b['name'] == bone][0][field] = ast.literal_eval(val)
            else:
                cfg[key] = ast.literal_eval(val)
        # Built on the armed model's mesh (no gun triangles: the gun's vertices are the weapon bone's), written for all
        # (--mesh <file>: the armed model's file elsewhere: AD's armed death guard and crossbow knight, dumped by the engine)
        meshArg = args[args.index('--mesh') + 1] if '--mesh' in args else None
        mesh = Mesh(meshArg or os.path.join(ROOT, 'quakevr', 'progs', cfg['build'] + '.mdl'), cfg.get('drop', ()))
        if not quiet:
            print('%s: %d vertices, %d triangles' % (cfg['build'], mesh.nv, len(mesh.tris)))
        bones, region, weights = build(mesh, cfg, quiet)
        if cfg.get('carry'):
            bones = cfg['carry'](bones)
        for name in cfg['models']:
            os.makedirs(os.path.join(ROOT, 'quakevr', 'rigs'), exist_ok=True)
            out = os.path.join(ROOT, 'quakevr', 'rigs', name + '.rig2.txt')
            write(out, 'progs/%s.mdl' % name, bones, weights, cfg.get('poses_from'))
            blended = sum(1 for v in mesh.used if len(weights[v]) > 1)
            if not quiet:
                print('  wrote %s (%d bones; %d of %d drawn vertices blended)' % (os.path.relpath(out, ROOT),
                                                                                len(bones), blended, len(mesh.used)))
                for b in bones:
                    if b['joint'] == 'hinge':
                        print('  %-11s rest bend %.1f' % (b['name'], b['restbend']))
        if prev:
            p = prev if len(names) == 1 else prev.replace('.png', '_%s.png' % rig)
            preview(mesh, bones, region, weights, p)
            preview(mesh, bones, region, [[(region[v], 1.0)] for v in range(mesh.nv)], p.replace('.png', '_regions.png'))


if __name__ == '__main__':
    main()
