# posepar: writes docs/vr-port/POSE_PARITY.md's table from the flat Rig Studio's ImGui labels and the mapping below.
import re, sys, glob, os
tree = sys.argv[1]
W = r'Begin|BeginMenu|MenuItem|BeginTabItem|CollapsingHeader|SeparatorText|Button|SmallButton|Checkbox|RadioButton|SliderFloat\d?|SliderInt\d?|DragFloat\d?|DragInt\d?|Combo|BeginCombo|InputText|InputFloat\d?|InputInt|ColorEdit\d'
pat = re.compile(r'ImGui::(' + W + r')\(')
def windows(fname, line):
    f = fname
    if 'strike' in f: return 'Pose Studio Data (a strike: keys, timeline, ghosts)'
    if 'aimline' in f: return 'Tools > Aim Target (aim lines)'
    if '_rom' in f: return 'Range of Motion'
    if 'qol' in f:
        for lo, hi, w in [(1500, 1605, 'Problems'), (1606, 1633, 'Compare'), (1634, 1682, 'Ghost'), (1683, 1730, 'Undo History'), (1731, 1800, 'Snapshots'), (2600, 2700, 'View menu')]:
            if lo <= line <= hi: return w
        return 'QoL'
    for lo, hi, w in [(1, 140, 'Pose Studio Data (Dazzle Shield)'), (141, 430, 'menu bar'), (431, 775, 'Tools'), (776, 816, 'Outliner'), (817, 970, 'Properties'), (971, 1450, 'Timeline'), (1451, 1606, 'Sequence'), (1607, 1912, 'Pose Studio Data'), (1913, 1985, 'Help'), (1986, 2100, 'Preferences')]:
        if lo <= line <= hi: return w
    return '?'
labels = {}
for f in sorted(glob.glob(os.path.join(tree, 'Quake/vr/vr_rigstudio*.cpp'))):
    txt = open(f, encoding='utf-8').read()
    for m in pat.finditer(txt):
        # the first string literal in the call's first argument
        i = m.end(); depth = 1; arg = ''
        while i < len(txt) and depth:
            c = txt[i]
            if c == '"':
                j = txt.index('"', i + 1)
                while txt[j - 1] == '\\': j = txt.index('"', j + 1)
                arg += txt[i:j + 1]; i = j + 1; continue
            if c in '([{': depth += 1
            elif c in ')]}': depth -= 1
            elif c == ',' and depth == 1: break
            arg += c; i += 1
        s = re.search(r'"([^"]*)"', arg)
        if not s: continue
        lab = s.group(1).split('##')[0]
        if not lab: continue
        line = txt.count('\n', 0, m.start()) + 1
        w = windows(os.path.basename(f), line)
        labels.setdefault(lab, [])
        if w not in labels[lab]: labels[lab].append(w)

G = ('gap', '')
def V(tok, txt): return ('VR', '`%s` %s' % (tok, txt))
def N(txt): return ('n/a', txt)
CAM = N('the desk camera: in VR your head and feet are the camera')
BONE = ('gap', 'bone-level authoring (the studio mesh\'s bones: no VR bone posing yet)')
SEQ = ('gap', 'sequence authoring (bones keyed over time)')
WGT = ('gap', 'weight painting')
ROM = ('gap', 'the authored rig\'s joint limits (Range of Motion)')
AIM = ('gap', 'the aim target (where the subject aims; Align to Target)')
STRK = ('gap', 'a strike\'s key times and in-between keys, its onion skin and IK ghosts')
QOL = ('gap', 'the posing helpers\' windows (rigqol)')
SUBJ = ('gap', 'the subject\'s weapons, bayonet and armour (in VR: walk to another humanoid; Debug > Pose Line-up)')
WIN = N('a window\'s toggle: its rows are listed under it')
m = {
 'File': V('Done', 'Done keeps (and prints, writes quakevr/proposed_defaults/), Cancel puts back'),
 'Save': V('Done', 'the edits are kept at once (vr_agrunt_grips, _poses, _ik_stretch, archived); Done. (Snapshots > Save: a gap, see Snapshots)'),
 'Revert to Files': N('the rig files (bones, sequences) are not edited in VR; Cancel puts the pose data back'),
 'Print as Defaults': V('Print', 'the bottom row\'s Print (every page): the pose keys and grips as code'),
 'Close Studio': V('Done', 'Done / Cancel (the menu button: Done)'),
 'Edit': V('Undo', 'Undo (B/Y, the Pose page), Redo (the bottom row)'),
 'Undo': V('Undo', 'the Pose page\'s Undo, B/Y'), 'Redo': V('Redo', 'the bottom row\'s Redo (every page)'),
 'Copy Pose': BONE, 'Paste Pose': BONE, 'Paste Pose on Selected Bones': BONE, 'Mirror Pose': BONE, 'Clear Pose Changes (not keyed)': BONE,
 'View': V('Page: ', 'the panel\'s pages (Pose, Grips, Keys, View)'),
 'Tools': WIN, 'Outliner': BONE, 'Properties': BONE, 'Timeline': V('Live: ', 'the strike\'s Play and the Live tape (Pause, < Frame, Frame >, Loop, Speed); the bone timeline: a gap (Sequence)'),
 'Sequence': SEQ, 'Pose Studio Data': V('Page: ', 'the Grips and Keys pages (and the Pose page\'s grabs)'),
 'Range of Motion (authored rig)': ROM, 'Range of Motion': ROM,
 'Frame Selection': CAM, 'Front': CAM, 'Back': CAM, 'Right': CAM, 'Left': N('the desk camera\'s Left view (IK Ghost: Left: a gap with its strike tools)'), 'Top': CAM, 'Bottom': CAM,
 'Subject': V('walk up to an armed grunt', 'the subject is the armed humanoid nearest within reach (Debug > Pose Line-up: one per weapon category)'),
 'None': ('gap', 'the subject\'s left weapon (Subject menu) and Weights > None (weight painting)'), 'Fists': SUBJ, 'Bayonet': SUBJ, 'Armour': SUBJ, 'All Pieces': SUBJ, 'No Pieces': SUBJ, 'Respawn': SUBJ,
 'Count Entities (console)': N('a console diagnostic (vr_rigstudio_count)'),
 'Help': V('button: touch it', 'the hint text over the panel'), 'Controls': V('button: touch it', 'the hint text over the panel'), 'Help: Controls': V('button: touch it', 'the hint text over the panel'),
 'Preferences': N('the desk camera and ImGui'), 'Orbit Speed': CAM, 'Pan Speed': CAM, 'Zoom Speed': CAM, 'Fly Speed': CAM,
 'Handle Size': N('the desk\'s mouse handles (VR: the boxes you grip)'), 'Theme': N('ImGui\'s colours'),
 'Snap (Ctrl)': V('placeSteps', 'the Grips and Keys pages step exact amounts (0.05, 0.25, 1, 5 units; 0.25, 1, 5, 15 degrees)'),
 'Auto Key': BONE, 'Display': ('gap', 'the studio mesh\'s display modes (VR draws the game\'s model and the parts\' boxes)'),
 'Mesh': ('gap', 'the studio mesh\'s display modes'), 'Colours': WGT, 'Bones': BONE, 'Joints': BONE, 'Names': BONE, 'Limits': ROM,
 'Proxies': ('gap', 'the body proxies\' drawing (vr_agbody)'), 'IK': ('gap', 'the IK targets\' drawing and a bone\'s IK chain (Properties)'),
 'Grips': V('Grips', 'the Grips page (the tab), the parts\' boxes (the drawing)'), 'Aim Lines': AIM,
 'Aim Target': AIM, 'Aim': AIM, 'Show': ('gap', 'the aim target\'s and the Ghost\'s Show'), 'At Camera': AIM, 'Reset (ahead, level)': AIM, 'Select': AIM,
 'Place': V('Place X', 'the Grips page\'s Place X/Y/Z (the aim target\'s Place: a gap, see Aim Target)'),
 'Layers (the game\'s drawing)': V('Page: ', 'the View page'),
 'Arms on Weapons (agarms IK)': V('Arms on Weapons', 'the View page'), 'Legs (one-knee pickup)': V('Legs (kneel)', 'the View page'),
 'Upper Body Held': V('Upper Body Held', 'the View page'), 'Smoothing (r_lerpmodels 3)': V('Smoothing', 'the View page'), 'Hit Reactions': V('Hit Reactions', 'the View page'),
 'Weights': WGT, 'By Bone': WGT, 'Grow': WGT, 'Shrink': WGT, 'Assign to Bone': WGT, 'Normalize': WGT, 'Set Weight': WGT, 'Brush': WGT, 'Radius': WGT, 'Strength': WGT, 'Mirror (left/right)': WGT,
 'Poses': BONE, 'Save Pose': BONE, 'Apply': BONE, 'Sel': BONE, 'X': ('gap', 'a bone pose\'s or a sequence event\'s delete'), 'Mirror': BONE, 'Copy': BONE, 'Paste': BONE,
 'Show All': BONE, 'Select All': BONE, 'Rest Pose': BONE, 'Pivot': BONE, 'End': BONE, 'Length': BONE, 'Cone': BONE, 'Twist': BONE, 'Lower': BONE, 'Upper': BONE, 'Hinge': BONE,
 'Reset to Computed': BONE, 'Turn': BONE, 'Offset': BONE, 'Key (I)': BONE, 'Clear': ('gap', 'a bone\'s unkeyed pose cleared; Problems > Clear'),
 'Pose': V('< Pose', '< Pose / Pose > (the Pose and Keys pages); Properties > Pose (a bone\'s): a gap'),
 'The model\'s animations': SEQ, 'New sequences': SEQ,
 '|<': STRK, '<': V('< Frame', 'the Live tape\'s < Frame, < 0.5 s'), '>': V('Frame >', 'the Live tape\'s Frame >, 0.5 s >'), '>|': STRK,
 'Loop': V('Loop: ', 'the Live tape\'s Loop (a sequence\'s Loop: a gap, see Sequence)'), 'Speed': V('Speed: ', 'the Live tape\'s Speed'),
 'Onion': STRK, 'Onion Skin': STRK, 'Each Way': STRK, 'Spacing': STRK, 'Step': STRK, 'Refresh': STRK,
 'New Sequence': SEQ, 'Name': ('gap', 'a sequence\'s or a snapshot\'s name'), 'Frames': SEQ, 'Seconds': SEQ, 'FPS': SEQ, 'Arms': SEQ, 'Hold': SEQ,
 'Blend In': SEQ, 'Blend Out': SEQ, 'Base Frame': SEQ, 'Events (QC\'s VR_RigSeq_Event)': SEQ, 'Add at %d': SEQ, 'Duplicate': SEQ, 'Test on Subject': SEQ,
 'Kind': V('walk up to an armed grunt', 'the subject\'s kind (walk up to another; Copy > the other kind); Ghost > Kind: a gap'),
 'Follow the Subject': V('walk up to an armed grunt', 'always: the pages edit the subject\'s own kind, class and pose'),
 'Pose Keys': V('Keys', 'the Keys page'), 'Class': V('walk up to an armed grunt', 'the subject\'s class (Debug > Pose Line-up: one humanoid per class)'),
 'IK Stretch': V('IK Stretch', 'the Keys page\'s [-] IK Stretch [+] (the stretch used: the hint)'),
 'Remove Override (use shared)': V('Remove Override', 'the Pose page (Pickup) and the Keys page'),
 'Make Override for this class': V('Make Override', 'the Pose page (Pickup) and the Keys page'),
 'Chest Bend (standing, kneeling)': V('Chest Bend', 'the Keys page in Pickup: X standing, Y kneeling'),
 'Off Hand': V('Off Hand: ', 'the Keys page\'s Off Hand (Auto, On Gun, Free); its grip: Left Grip Place / Turn'),
 'Legs (the kneel)': V('Pelvis Place', 'the Keys page in Pickup (the legs\' six parts) and the Pose page\'s leg boxes'),
 'Reset This Pose': V('Reset Pose', 'the Pose page'), 'Print': V('Print', 'the bottom row (every page)'),
 'Hand': V('Hand: ', 'the Grips page (Main, Off (dual), Second)'), 'Every Weapon (the kind\'s global)': V('Every Weapon', 'the Grips page (and the Pose page\'s scope)'),
 'Angles': V('Pitch', 'the Grips page\'s Pitch / Yaw / Roll'), 'Reset': V('Reset Grip', 'the Grips page (the Pose page\'s Reset Grips: both hands)'),
 'Dazzle Shield': V('Shield Extra', 'the Keys page on the Dazzle pose (its parts, its extra)'),
 'Live (rise and fall)': ('gap', 'the Dazzle Shield\'s rise and fall shown'), 'Subject Aims': AIM,
 'Key': V('Key >', 'the Pose page\'s < Key / Key >, the Keys page\'s Key > (the named keys; in-betweens: a gap)'),
 'Key Time': STRK, 'Default Time': STRK, 'Add Key at Playhead': STRK, 'Remove Key': STRK, 'IK Ghost: Right': STRK,
 'Pause': V('Pause', 'the Live tape\'s Pause / Play; the strike: Play'), 'Let Go': STRK,
 'Loop in the World': V('Live: ', 'Live: its real loops in place'), 'Stop the Loop': V('Live: ', 'Live: Off'),
 'Aligning...': AIM, 'Also Move': AIM,
 'Problems': QOL, 'Stop': QOL, 'Scan All': QOL, 'Scan This Class': QOL, 'Auto-Fix This Key': QOL, 'Go': QOL,
 'Compare': QOL, 'Every Kind Beside the Subject': QOL, 'Ghost': QOL, 'Source': QOL, 'Capture': QOL, 'A/B (J)': QOL,
 'Undo History': ('gap', 'the undo steps listed (VR: Undo / Redo a step at a time)'), 'Snapshots': QOL, 'Restore': QOL, 'Forget': QOL,
 'Ortho': CAM, 'Isolate the Subject': CAM, 'Frame the Picked Part': CAM,
 'Dual quaternions': ROM, 'Show limits': ROM, 'Random Pose': ROM, 'Reset All': ROM, 'Reload': ROM, 'Swing X (fwd)': ROM, 'Swing Y (side)': ROM, 'Bend': ROM,
 'Sweep': ROM, 'Reset Joint': ROM, 'Joint (rest pose, limits)': ROM, 'Swing X min/max': ROM, 'Swing Y min/max': ROM, 'Twist min/max': ROM, 'Neutral dir': ROM, 'Bend min/max': ROM, 'Axis': ROM,
 'Right Hand': SUBJ, 'S*': BONE, 'Save *': V('Done', 'the edits are kept at once; Done'),
}
rows = []
miss = []
for lab in sorted(labels, key=lambda s: s.lower()):
    st = m.get(lab)
    if st is None:
        miss.append(lab); st = G
    rows.append((lab, '; '.join(labels[lab]), st[0], st[1]))
gaps = sum(1 for r in rows if r[2] == 'gap')
out = []
out.append('| Flat feature (its label) | Where (flat) | VR | The VR counterpart, or why not |')
out.append('|---|---|---|---|')
for lab, where, st, txt in rows:
    out.append('| %s | %s | %s | %s |' % (lab.replace('|', '\\|'), where, st, txt))
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
print('rows', len(rows), 'gaps', gaps, 'vr', sum(1 for r in rows if r[2] == 'VR'), 'na', sum(1 for r in rows if r[2] == 'n/a'), 'unmapped', miss)
