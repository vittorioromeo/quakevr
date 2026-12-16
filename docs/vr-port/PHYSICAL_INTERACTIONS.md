# Discoverable physical interactions

Design candidates for playtesting. None are enabled by this document.

## First prototype — draughts through new openings

A torch leans toward a hairline crack in a wall. Dust slips through it. Open a second hole and the flame bends more strongly, a cobweb lifts, grass ripples, and the smoke shows that the two rooms connect. Hold a plank over the opening to quiet the movement. A curious player can find a secret this way without reading a prompt.

Start in one yard with two chambers and a visible vent. Give the vent a direction and a short reach. Recheck connectivity locally when a door moves or a carve completes. Share the resulting air movement with the existing flame, smoke and vegetation effects. Keep the particles local. Avoid a whole-map fluid simulation. Let players see the air move before it can affect anything important.

## Four more experiments

1. **Tracks that survive the encounter.** Walking through water leaves wet footprints on dry stone. Grass bends along a patrol route. Tracks fade as boots dry, and rising water washes them away. Start with visual clues. If dogs later follow a scent, let a stream break the trail and give the dog a readable searching animation.
2. **Buoyant platforms.** A loose plank floats up in a flooded shaft. Stand on one end and it tips. Add a second plank or move a heavy prop to change the balance. Test a single stable raft first, especially contact jitter and VR comfort. Never carry the player's camera through a forced rotation.
3. **Physical doorstops.** A block of rubble holds an ordinary sliding door partly open. A wooden crate creaks and eventually breaks under the same load. A companion can slip through, or a player can retrieve the block to close the route. Prototype on opted-in doors so one jam cannot break a scripted sequence.
4. **Rope and load.** Loop a rope over a beam and use the weight of a crate to raise a gate. Flood the pit under the crate and buoyancy lets the gate descend again. Show the tension in the rope and let the gate settle quietly at either limit. Start with a mapper-placed pulley and one moving load.

## Acceptance checks

- Watch a new player without giving instructions. Can they predict the second interaction after seeing the first?
- Give each system a reversible experiment with a visible response, and preserve the map's original route.
- Keep gameplay state authoritative on the server. Check a late join, a save and reload, a second local seat, flatscreen controls and VR.
- Measure frame cost in a quiet room and after several changes at once. Use nearby active objects and bounded work per change.
