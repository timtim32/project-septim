# Tasks

## 1. Focus trace and settings

- [x] 1.1 Add iDOFAperture:Display (default 300, 25-1000) with an overlay row "Eye aperture", document it in README.md and the settings comment block; verify the build passes, the row changes the value live and it persists after a restart
- [x] 1.2 Add iDOFDebug 4 (focus trace): copy the focus state texel to a host-visible buffer and log focus, candidate, source, hold and fade to RHI.log at 10 Hz; verify in a smoke run that the log follows the crosshair and that debug values 0-3 record no readback

## 2. Eye blur model

- [x] 2.1 Replace mode 3's CoC with the eye model (coefficient K from aperture, projection, image height and the largest radius) and blend to the add-depth-of-field formula by an eased dialogue weight; verify with the blur debug view (iDOFDebug 3) from City Isle: looking at the hills the bridge's far end and ruins read zero blur and only the near ground blurs, and a near wall blurs the distance
- [x] 2.2 Verify the dialogue look at a Market District merchant in mode 3: background and face detail match the values measured for add-depth-of-field (face about 4, background about 7 on the half-size mean luma gradient) and closing the menu shows no one-frame jump in the trace

## 3. Focus target and steady focus

- [x] 3.1 Send the activation pick point's view depth as the target while pActivateRef is set (after the dialogue speaker); verify with the trace that aiming at a door within reach focuses on the door's depth with a different depth beside the crosshair
- [x] 3.2 Replace the 9-sample centre median with the 25-sample centre-weighted weighted median in diopters and the 25% sky rule; verify with the trace that a slow sweep across grass and the bridge edge gives a steadier target than before (count of target changes over 0.3 D in the sweep, before against after)
- [x] 3.3 Add the RGBA32F focus state with deadband, dwell and asymmetric ease; verify with the trace that the sweep moves the focus by less than the deadband and that moving from the hills to a near wall settles within about 0.5 s after the dwell

## 4. Motion hold and fade

- [x] 4.1 Compute camera turn and move speed in UpdateDofFocus, the hold flag and the eased fade (reset on jumps over 1000 units), skipped during dialogue focus; verify with the trace during a quick half turn (hold on, fade near 0, focus unchanged) and while running (fade near 0), and that the trace reports the camera speed used for the 150-300 units/s band (walk 90-130, run 3-4x, from the game formula)

## 5. Finish

- [x] 5.1 Build (ninja -C build/macos) and run one short smoke run at City Isle (Save 9, 60 fps cap, sound off, settings switched by harness console commands): hills view, near wall, sweep, quick turn, weapon drawn (first-person mask unchanged), and gpu_fx_dof against add-depth-of-field's mode 3 (0.258 ms at 1512x917, measured); record results with labels in design.md
- [x] 5.2 In-game check on the ultrawide window (21:9): hills view and near wall in mode 3, centre area and edges behave as at 16:10
- [x] 5.3 Update README.md's depth of field section for the new mode 3 behaviour and the overlay status text; verify every setting name in README matches the code

## 6. One mode (after the user's test)

- [x] 6.1 Remove modes 1, 2 and 4: iDOF 0 off / other on (default 1), the auto path only in the shaders and DofPass, mode 4's fade and mode 2's CPU easing gone, sky fallback the far plane, iDOFFocus and iDOFTransition replaced by iDOFDialogueRange; verify the build and that an ini with iDOF=4 runs auto focus (status text)
- [x] 6.2 Video menu row Off / Subtle / Strong over iDOF and iDOFAperture; verify by setting the row's values through the settings (Subtle -> aperture 300, Strong -> 600) and that an aperture of 582 reads as Strong (checked by the user in game, 2026-12-15)
- [x] 6.3 Smoke run at City Isle and the Market District (Save 9, clear weather forced with fw, 60 fps cap, sound off): sky view blurs only the near ground, merchant dialogue face as sharp as off at strength 72, iDOF 0 records no gpu_fx_dof; README and the settings comment block updated, every setting name matching the code

## Workflow follow-up

- Archive add-depth-of-field before this change, so the depth-of-field spec this delta modifies exists.
- Archive this change after review.
