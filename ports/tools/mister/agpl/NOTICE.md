# MiSTer wrapper

This folder is a derived work, under the GNU Affero General Public License 3.0
(LICENSE), kept apart from the rest of the port.

- `wrapper/` builds MiSTer_CVS2 from MiSTer-devel/Main_MiSTer (GPL 3) at
  3380931329b8acb442bd3d35a24d89f88641b7cf. `main-mister.patch` carries 3s-mister-arm's changes to
  fpga_io, input and user_io (child shutdown on core load, pad export, OSD trigger capture) and
  drops the OSD's core browser. `main-spd-quirk.patch` is Main's own `spd_quirk` option (upstream a33df4c9, without
  its block write, which upstream reverted in 342568f).
  `main-vrr.patch` is upstream's guard from 32958d2 in `video_set_mode`: without it `vrr_mode=3` in MiSTer.ini
  (or `vrr_mode=1` on a TV with HDMI VRR and no FreeSync) hangs MiSTer_CVS2 at the core load: the PLL search
  for a pixel clock of 0 never ends.
  `cvs2_wrapper.cpp` is a cut-down version of 3s-mister-arm's
  thirdsarm_wrapper.cpp; `cvs2_joy_shm.h` is its mister_joy_shm.h renamed.
