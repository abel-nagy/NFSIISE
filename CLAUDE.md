## Working mode
- **Git**: `Claude commits + pushes`, in parts that make sense, without being asked. Branches are Claude's to manage: see Branches.
- **Tests**: `tdd`. Configure once with `cmake -S src -B build/work -G Ninja -DNFS_BUILD_TESTS=ON -DSDL3_DIR=$PWD/build/sdl3-devel/usr/lib64/cmake/SDL3`, then build target `nfs2se_core_test` and run it with HOME set to an empty temp dir. The build the user plays with: `cmake --build build/release --target nfs2se`.
- **Sandbox off for**: `build/devtools/race.sh`, `batch.sh`, `keys.sh` (headless game runs), and `git commit` (signing needs the key).
- **Visibility**: `public`.
- **Models**: opus is the minimum for subagents, for gathering too. Never haiku or sonnet: game code is too intricate, and their work has to be revisited.
- **Priorities**: 1. the original behaviour stays intact (see Rules); 2. how the game looks and feels to play. Staying close to upstream and learning value do not count.

## Branches
- `master` mirrors upstream: never commit to it. `main` is our version: finished, checked work only.
- A piece of work gets its own branch off `main`, named after its topic. When it is done and checked, merge it into `main` with a merge commit, push, and delete the branch here and on the fork.
- Submodule `src/asm` lives in the same fork, as branch `asm`. Work in it goes on `asm-<topic>` and is fast-forwarded into `asm` when the topic merges into `main`. Commit and push it before the main repo. No `git submodule update --force` with uncommitted work in it.
- `enhanced-graphics` is the baseline of `mkdbg.sh old`: keep it.
- `~/src/NFSIISE-master` is a second worktree on `master`, with the build behind the user's "original game" launcher.

## Rules
- `origin` is upstream: never push there. The fork is the remote `fork`.
- `README.md` states how the game differs from upstream, briefly, with a link to `docs/` for detail and pictures. Update both when a change is one a player can see.
- `~/.nfs2se` is the user's real configuration: never write to it, and never stop a game you did not start.
- No rewrite from scratch. The game code stays the generated C++ from `src/asm/NFS2SE.asm`. Every routine and variable that a task works out gets a real name there, with a comment at the definition of a variable when the name is not enough. Labels inside a routine keep the `loc_` prefix; a routine that `nfs_asm_to_cpp.py` or a C++ file knows by name is renamed there too. The comment of a routine is a `;` line above its label; the comment of a variable goes at the end of its definition line, because a comment line above a variable breaks the translator. Jump tables (`off_` labels with `dd loc_`) keep their name: the translator finds them by it. `flt_` and `dbl_` labels keep their name too, because the translator aligns them by that prefix: they get `name: comment` as their comment (`build/devtools/applynames.py` does this). Names go in only when the code proves them: a second reader tries to refute each one, and a doubtful one stays `sub_`. Naming goes in rounds, as many as it takes: the names of a round go into the code, and the next readers work on the code with those names. A part is done when a round brings almost no new proven names. Record layouts that the readers prove go into `docs/records.md`. A rename must leave the machine code identical: `build/devtools/checknames.sh` builds the committed file and the working file and compares the sections `.text`, `.rodata` and `.data` of `build/release/nfs2se`. A routine is rewritten as C++ in `src/game` only where its behaviour changes.
- Split screen, Monolithic Studios (track file 8), lap times and network play must behave as before. Physics too, for now: an error found in it is written down in the TODO list of `README.md` and left as it is, until the user decides to fix it.

## Test tools (`build/devtools`, local only)
- `mkdbg.sh` builds `b-new/nfs2se` from a copy of the working tree with the test switches of `dbgsrc.py` (`NFS_SKIP`, `NFS_NOALL`, `NFS_NOFILL`, `NFS_NOWIDE`, `NFS_TRACK`, `NFS_NOFOG`) and its `DBG` lines in `game.log`: chunks that reach drawing, polygons, rendering buffer use, view distances. `mkdbg.sh old` builds the `enhanced-graphics` baseline into `b-old`.
- `race.sh`, `batch.sh` (all tracks and start chunks) and `keys.sh` (menu keys, split screen) run isolated headless races with screenshots in `runs/`.
- Memory: the headless games use system memory for graphics. At most 3 at once (`batch.sh` does this), never next to a build or another run; `race.sh` and `keys.sh` refuse to start below 5 GB available.
- Speed: `framecpu.sh <slot> <chunk> <build dir>...` compares builds side by side by the CPU time of the game thread per drawn frame. Do not use fps: the number of frames follows the display (64 per second, one per physics step, with `video.smooth_motion` off or in network play). Compare only builds of the same call, and never while the user plays.
- Physics unchanged: `mkdbg.sh <commit>` builds a baseline into `b-<hash>` and `mkdbg.sh` the working tree into `b-new`; `physcheck.sh b-<hash> b-new [slot|split] [seconds]` races both with the same scripted input (`NFS_DRIVE`) and compares a fingerprint of all cars after every physics step. Run it a second time with `NFS_FRAMEMS2=40`, which slows the frames of the second build. Without `NFS_DRIVE` two races never match: the seed comes from the clock. Not covered: network play, track 8, state outside the car structs.
- 3D data: `S3D=1 mkdbg.sh` adds `scene3d.py`, which works out every vertex again from 3D data and compares (`sum3d.py <run>...` sums it up); with `NFS_GPU3D=1` the game draws with those values. `NFS_SEED=1` fixes the random numbers, so that `cmpshots.py` can compare pictures of two runs with a standing car.
- A crash: pass `gdbrun.sh` to `race.sh` as the binary for a backtrace; `gdbwatch.sh` with `WATCH_ADDR` reports who writes to an address.
- A claim about what is drawn needs the `DBG chunks` count, not a polygon count: polygons rise for other reasons too.
- Menu slots: 0 = TR00, 1 = TR02, 2 = TR04, 3 = TR05, 4 = TR03, 5 = TR06, 6 = TR07. `race.sh` serves TR08 as slot 0 when asked for track 8; add `NFS_TRACK=8` so the code treats it as Monolithic Studios.
