

## audit_questgpu: the Gemini audit's Quest GPU claims checked on the headset (branch agent/audit_questgpu, 2026-12-06)

No engine change: every toggle was measured on the Quest (posed, his config, one launch a scene, variants interleaved),
then reverted (a65ce2228 + 58ae0b691 hold the probes: vr_ui_in_scene, vr_gpu_wait_prev, vr_gpu_cull_once,
vr_xr_tile_msaa, vr_gpu_mediump, all cvars; a tunable is a constant in a release build, so a Quest A/B needs a cvar).
Full report: qvr-kit review/perf_1207/audit_questgpu.md. Noise between equal blocks (GPU median): hub 0.05, e1m1 0.17,
AD 0.43 ms.
- T1.1 (UI second pass): real in play (a colour-only pass touching 4 of 8 bins; loads/stores 0.002-0.006 ms), but
  drawing the UI in the scene's pass moves its time there: hub -0.05, e1m1 +0.02, AD +0.42 ms (noise). With the menu
  open the eyes are resampled, not direct.
- T1.2 (glWaitSync on the last frame): redundant for correctness, free on Adreno (+0.01..+0.14 ms without it).
- T1.5: mediump no gain (+0.01..+0.27); vr_grade 1 costs +0.2..+0.5 ms (a look: proposal); particle saturate never runs
  in direct form 2 (VR_SceneTarget's depth 0); the light texture's uploads are call-bound (7-14 us a call), not a
  ghost copy, so a ring would not help.
- T2.6 probe (eye 2 reuses eye 1's world cull): hub -1.0 ms GPU (13.0 -> 12.0), e1m1/AD noise: proposal G1 (cull once
  with the union frustum).
- T2.7 (on-chip 2x MSAA): the multiview MS attachment with the depth array was incomplete (0x8D56): not measured.
