# December 24–25 offline backport (iOS)

Adapt offline input sampling from mr-finster/vf2-recomp@7c1b9aa4: sample just before normal and ahead frames on the host thread. Preserve controller/Guide bindings, script frame numbering, rendering, and post-frame feedback.

The last device-confirmed colour/iOS source was used as baseline (7246b4ac182a072d7d63b42c41c778f4300f7fea). That iOS port did not have the desktop Practice mode, so Guard→Counter, the phantom-hit fixes, the VF2 Counter Hit Practice stall and Secret Akira dummy fixes, and the VF1 Practice replay change were not independently applicable. No expansion to online, Kids, Team Battle, optional rendering or costumes. No game input archive is used by CI; device gameplay needs separate verification.
