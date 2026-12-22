# Explosion debris and fire particles

For developers and players who tune them: explosions' glowing chunks and fires' particles as they are now. Code in
`Quake/vr/`: `vr_explosiondebris_server.cpp` (the chunks), `vr_explosiondebris.cpp` (their trails and light),
`vr_fireparticles.cpp`.

Settings: **Advanced Settings > Graphics > Particles** has **Large Fireballs per Explosion** and **Explosion Debris**;
**Fire Particles** is under **Advanced Settings > Combat > Burning**.

## Explosion debris

Every explosion the game code broadcasts (ordinary, colored or tarbaby: the game's weapons, monsters, explosive boxes
and the mission packs') launches physical model chunks. One event makes one set.

The chunks use the debris mesh, scaled like small gibs, with molten fullbright skins. Since 2026-10-08 they are server
entities moved by Box3D (before, the client's own models): they bounce, tumble, ride lifts and doors, are thrown by
later blasts, and knock props without moving them much. They meet neither the hands nor what the hands hold, make no
sounds or touches, and cannot injure players or monsters. The oldest go first past the limit; in multiplayer the limit
is `vr_explosion_debris_mp_max` (24; -1: as in single player), because each chunk in sight costs every remote client's
datagram about 26 bytes a frame.

Each expires after its independently randomized lifetime and fades in the last half second. Flames and smoke trail
moving chunks. The nearest chunks cast small unshadowed orange dynamic lights; a separate light budget (default 8,
maximum 16) preserves room for other game lights. Their model skins remain incandescent even outside that budget.

Defaults: 16 chunks, 4–14 m/s, upward direction bias 2, diameters 1.4–3.2 Quake units, 2–4 seconds, bounciness 0.45, at
most 96 chunks, trail density 1, 8 lights with 48-unit radii. Speed/size/light radius scale with VR world scale.

`vr_explosion_particles` (default 1) is the exact number (0–16) of large textured fireball sprites per ordinary, colored
or tarbaby explosion, independent of `vr_particle_mult`. Each gets independent size, rotation, position and velocity.
Zero keeps the other blast particles. Tarbaby fireballs retain their violet tint.

The chunk's model comes from `vr_rock1.blend`: exporting it writes `vr_explosion_debris.mdl` too, its molten skin made
by `Misc/quakevr/make_explosion_debris.py`'s code ([MODELS_IN_BLENDER.md](MODELS_IN_BLENDER.md)).

## Fire particles and torch tilt

The generated `particle_fire.tga` is a soft curled tongue of fire, neutral in color for engine tinting. Its
full-resolution source and prompt are in `Misc/quakevr/particles/`, beside the explosion's.

The emitter scans static and current dynamic `flame.mdl`, `flame2.mdl`, candle and lantern models. This includes map
fires and every attached flame on burning monsters, corpses and objects. Taken/hung torch flames, which are generated
temporary model entities, emit at their actual transformed flame position through the torch renderer. Emission does not
depend on the torch-light budget. Out-of-range sources pause, extinguished/missing sources are pruned, and
map/game-directory/model changes release emitter clocks.

The values (`vr_fire_particles_*`, compiled into a release build) are particles per burst, bursts per second, outward
and upward speed, life, size, opacity and emission distance. Default: 8 particles at 10 bursts/s, 0.1–0.4 m/s outward,
0.3–0.9 m/s up, 0.25–0.65 seconds, size 2.5, fully opaque, from 0.2 of the way up the flame (the author's choice). Fire
particles require both particle toggles; emission frequency or count zero stops new emissions without removing flame
models.

A taken torch has one flame at its head. It follows the torch's direction, keeps full height through 90°, then smoothly
shortens to 15% at 180°. `vr_walltorch_inv_size` controls the inverted height (0.05–0.3; saved values above 0.3 use
0.15). Width remains unchanged. Particles always rise in world space.

## Validation

Runtime diagnostics:

- `vr_explosion_debris_test [normal|colored|tar|preset|clear]`: effects ahead, without blast damage.
- `vr_explosion_debris_stats`: pool, collision, trail, light, lifetime/speed and health counters.
- `vr_fire_particles_stats`: static/dynamic/torch sources and emitted count.
- `vr_walltorch_tilt_test`: actual flame transforms at 0°, 90°, 180°.
