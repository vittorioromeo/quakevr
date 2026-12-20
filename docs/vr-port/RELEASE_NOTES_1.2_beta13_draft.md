<!-- DRAFT for beta 13: new since beta 12 only, from what is on next at 96922f46d5 (2026-12-20). Not published, no version set.
     Before the release: fill in "Speed", check that the network version below is still vr_api_core.h's and that the
     refusal names beta 13 (mp_test.py version --old-exe <beta 12's ironwail.exe>, on beta 13's exe), drop this comment, and put the
     text on top of RELEASE_NOTES_1.2.md and the lasting points into PATCH_NOTES_1.2.md. -->

# New in beta 13

## Speed

<!-- The optimisation round: only measured numbers, each with its scene, the PC or headset, and the build it is compared with.
     Say what got worse too. Beta 12's notes left two things open: the slowest frame of a 48-monster fight was not measured
     again, and the finished hub was not measured on a Quest. -->

## Playing with others

A large part of the multiplayer code was reworked, so that guests see and feel more of what the host does.

- **Ladders, portals and flails show properly for guests.** A ladder built with the toolgun looks like metal rungs to everyone, portals show where they lead and react when they are switched on or off, and the chain of a flail you hold swings on your own screen.
- **Guests' hands and feet fit the world better.** Feet find moving platforms, crates and barrels while climbing, and hands stay where they belong on held objects on maps with many objects. Other players' holsters sit in the right place, whether they play seated, standing or on a flat screen.
- **Crouching under low ceilings** now feels the same for guests: the view stays down until there is room to stand up.
- **Wall buttons, kicks and stomps** respond on a guest's own screen straight away.
- The wrist gadget stays locked while a guest holds an enemy with both hands, as it does for the host.
- **Toolgun previews for guests** show the enemy with the weapons it will really carry. Labels on permanent objects and the hub's screens appear for guests too.
- Blades with something stuck on them feel as heavy for a guest as for the host.
- Noclip, god mode and the other cheat indicators belong to the player who uses them.

## The hub

- The green specks on the lake are gone: the water is dark blue all over.
- Every lantern shows its whole flame inside its iron frame.
- The settings hut's **Advanced Graphics** screen has **Ambient Light**, **Light Contrast** and **Rain**. Changes show outside at once.

## Enemies

- Flies come to a body after it has lain still for about 16 seconds, instead of 4.

## Before you update

- **Update everyone together.** Beta 13 uses network version **77**. Beta 12 and earlier (version 76 and below) cannot join a beta 13 game or server, and beta 13 cannot join theirs. The game says which version to install.
- Quest standalone players on betas 3 to 12 can update in place. <!-- the release key and the version code: check on the built APK -->

## Known limitations

- A guest sees the exact weight of held objects only approximately, and ladders without their fine detail.
<!-- Carry over from beta 12 what is still true: experimental parts, port forwarding, the axe on a body lying on the floor,
     Quest testing on the Quest 3, wind sounds as placeholders. -->
