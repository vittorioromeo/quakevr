# Settings hierarchy proposal

**Approved and implemented on next.** Existing cvar names remain valid. The old Changed Settings title still resolves in saved positions, fold keys and page lookups.

Search now shows editable cards. Drag a slider, click a switch or pick a dropdown choice. Select the star to pin a setting or the * to reset it. Insert and Delete act on the keyboard selection. The sidebar counts resolved favorites in menu_shortcuts.txt. Options > More contains the three history and modified-settings links. On a keyboard or controller, select a result and use Left and Right. Enter or a click on the label opens the original page. Breadcrumbs lead to ancestors and the last section chip opens the source row. Back returns to the search. Specialized controls such as colour pickers and per-slot offsets use their original editors.

All groups Developer matches after everyday results. Gameplay excludes Developer and Tunables. Development builds also offer Cvars and Tunables. A setting's page and cvar identify it in recent searches, so identical labels under different headings stay distinct. Old path entries are still read.

## Evidence## Evidence

A Windows development build in flatscreen mode on 15 December 2026 emitted 12,932 complete records from vr_menu_dump_paths. They include pages and actions as well as settings. Among 8,722 distinct named settings, 1,163 had multiple entries. Of the total records, 422 were Standard, 4,859 Advanced and 7,651 Developer. The development build includes 3,772 Tunables records. These figures describe discoverable paths, not the number of controls visible simultaneously or a count of redundant controls.

## Approved changes

1. **Keep one common name for each control.** The turning control is Turning Mode on Comfort, Teleport and Turning and Turning under Advanced Settings > Movement > Locomotion. Call both Turning Mode and display Smooth and Snap as the choices. Keep Turn Speed separate. Preserve the existing wrapper that maps the simplified choice to the underlying settings.
2. **Make Destructible World available at Standard detail.** Add a link from Options > Gameplay to the existing World setting. Keep damage tuning and technical limits in Advanced. Review the Experimental qualifier separately against current stability.
3. **Group visual settings by the effect the player wants to change.** Keep Grass in Display and Graphics and keep advanced vegetation controls together under Graphics. Retain the shortcut to the same grass setting in both places. Label the mode-specific Render Scale as Headset or Desktop in results so users can tell which scale they are changing.
4. **Break up the busiest advanced pages.** Locomotion has 160 entries, Arcane Dimensions Monsters 145 and Gore 140. Start with collapsible groups for movement, turning, climbing and swimming. Group monsters by family and gore by blood, wounds and debris. Keep a single searchable page per topic until navigation tests justify another level.
5. **Keep expert tuning out of everyday results.** A search for brightness currently has a literal Developer match as well as Gamma. Keep exact matches visible, add a clearly marked developer section and offer a Gameplay only results filter. Keep diagnostic tests and Hitboxes on Disk in Developer.
6. **Use one player-facing entry for local multiplayer.** Retain Multiplayer > VR and flatscreen and make the Debug > Reports desktop-seat override explicitly diagnostic. Put a link to desk audio settings beside the mixed-seat setup.
7. **Shorten deep tuning paths without flattening the tree.** Advanced Settings > Combat > Armed Grunts > Worn Backpacks > Knights > Yaw is five steps below the root. Keep precise controls together in Developer and link from the related gameplay topic. Include the monster family in search results for repeated labels such as Ogres.
8. **Consolidate changed-setting terminology.** The Advanced link still says Changed Settings. The new shortcut says Modified Settings and points to that same page. Standardize on Modified Settings after adding a migration for the stored title. Keep Recently Changed separate because it includes edits that have since been reset.

## Follow-up with players

Have returning and new players find brightness, turn mode, grass, destruction and local co-op without prompting. Record elapsed time, searches and wrong turns in both modes. Compare the shortcuts and the hierarchy. Recheck old paths, favorites, folds and filter state after any approved moves.
