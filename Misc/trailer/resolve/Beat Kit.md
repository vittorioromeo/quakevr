# QVR Beat Kit for Resolve Studio 21.1 on Windows

Run **Launch Beat Kit.cmd** or choose **Workspace → Scripts → QVR Beat Kit** after restarting Resolve. The floating panel uses Python 3.13 and Resolve's local scripting connection. For a fresh install, copy `QVR Beat Kit.py` to `%APPDATA%\Blackmagic Design\DaVinci Resolve\Support\Fusion\Scripts\Utility`.

On the **Edit** page, pause on the accent and select one video clip under the playhead. Linked audio is fine. All effects stay on that clip. Other tracks, including any title above, stay still.

- **Zoom** reaches maximum magnification on the playhead frame. The default 9-frame effect builds for 3 frames, peaks at +2.6% on the beat, and decays for 5 frames. The duration includes the build and peak. Near the start of a clip, the build shortens to keep the peak on the beat. Set the peak from 0.1% to 100%.
- **Glitch** shifts three horizontal bands. Strength sets the first displacement as a percentage of frame width, from 0.1% to 25%. The default is 1.4% for two frames. Longer bursts alternate direction and taper off.
- **Both** starts the glitch at the zoom peak. Enter independent durations from 1 to 600 frames before clicking. Each hit retains its own settings. A new hit on the same frame replaces the earlier hit.
- **Start Shake** remembers the playhead position. Move forward on the same clip and press **End Shake** on the first steady frame. The range includes a slight zoom for edge coverage. **Cancel** clears a pending start. You can layer individual hits over the shake.
- **Remove effect at playhead** removes the most recent active hit, then the shake if you press it again while inside the range. Reapply at the original start to change strength or duration.
- **Clear All** clears all Beat Kit effects on the selected video clip, including shakes. No other clips are affected.
- **Undo** and **Redo** use the selected clip's native Fusion history. With the panel focused, use **Ctrl+Z** and **Ctrl+Shift+Z** or **Ctrl+Y**. Resolve's Edit page shortcuts control its own timeline history. If an unrelated Fusion edit comes next, the panel stops. Use the Fusion page to manage those changes. The clip must still have its Fusion history available.

Use normal speed or constant forward retimes with matching source and timeline frame rates. Select the retimed clip directly. Set the speed before applying hits. The panel converts each timeline sample to the source frame Fusion processes, including fractional start positions on split clips. Durations are in timeline frames. Slow motion can hold one source image across several timeline frames, so the peak may be shared. Nearest frame sampling gives the most predictable timing. Frame blending and optical flow may soften the result. Variable ramps, reverse, and freezes are unsupported.

Keep each shake within one clip. Use an unlocked, enabled video track and a clip with at most one Fusion composition and one connected MediaOut. The tool adds a composition if needed. It manages QVRKick, QVRTear and the QVRBand masks immediately before MediaOut. Removing the last effect leaves neutral nodes in place. Keep their keyframes, names, wiring and Comments intact so the panel can update the effect list.

Beat Kit marks the Fusion composition modified after each change, including Undo and Redo, so Resolve picks it up on the Edit page and in timeline exports. If an older hit appears in Fusion alone, reapply it at the same beat with the same settings using the updated panel.

If a hit seems invisible, pause on the beat and inspect the selected layer. A hit on a transparent logo affects only the logo. Check that Resolve's viewer bypass for color grades and Fusion effects is off. The panel checks for bypassed Beat Kit nodes and out-of-range keys. It cannot check the viewer's global bypass.

Existing hits retain their original timing. To correct an old hit that landed early due to an incoming dissolve, remove it at its old peak before applying the new hit on the beat. The Light, Normal and Heavy presets apply to shake only.
