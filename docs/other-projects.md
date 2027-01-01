# What other projects do with Need for Speed II

A survey of the forks of [zaps166/NFSIISE](https://github.com/zaps166/NFSIISE) and of every other project found that
changes, ports or rebuilds Need for Speed II (SE). State of 1 January 2027.

**How far to trust it.** None of these projects was run.

- **[code]**: the commits or source files were looked at, and the feature is there. It may still work badly.
- **[readme]**: only the project's own description says so.

## Short answers

- **Reflections:** yes, two forks: [kr4ckhe4d/NFSIISE](https://github.com/kr4ckhe4d/NFSIISE) and
  [dursuntokgoz/NFSIISE-renew](https://github.com/dursuntokgoz/NFSIISE-renew). Both use screen-space reflections:
  the road mirrors what is already in the picture, so things outside the picture are missing from it.
- **Ray tracing:** none found for Need for Speed II. It does exist for two later games of the series, and *Underground 2*
  is easily mistaken for NFS 2: see [Ray tracing](#ray-tracing).
- **The most complete graphics rework:** kr4ckhe4d/NFSIISE.
- **The most new content** (cars, tracks): [AshutoshSundresh/nfs2se-modern](https://github.com/AshutoshSundresh/nfs2se-modern).

## Who does what

| Change | Projects |
|---|---|
| Road reflections (screen space) | kr4ckhe4d, NFSIISE-renew |
| Cars that reflect their surroundings | kr4ckhe4d, NFSIISE-renew |
| Ambient occlusion, bloom, tone mapping | kr4ckhe4d, NFSIISE-renew |
| Real shadows | kr4ckhe4d (screen space), NFSIISE-renew (shadow maps) |
| New 3D car models | kr4ckhe4d, NFSIISE-renew (both load glTF files) |
| Replacement (HD) textures | kr4ckhe4d, NFSIISE-renew |
| New skies, 3D landscape, 3D trees | kr4ckhe4d; NFSIISE-renew (sky only) |
| Rebuilt scenery of the original tracks | nfs2se-modern |
| New cars and tracks | nfs2se-modern, mods on NFSAddons |
| Cockpit view in the 3dfx version | upstream, Ligutrino, lndnfsu2-pixel, ultnfs2se |
| Night driving in the 3dfx version | upstream, ultnfs2se |
| Longer view distance | this fork, ultnfs2se (twice as far), lndnfsu2-pixel, NFS2 SE Enhanced |
| More than 64 frames per second | this fork, nfs2se-modern |
| CRT filter | ultnfs2se |
| Vulkan renderer | gachlab, NFS2-PS5 |
| Metal renderer | nfs2se-apple |
| Online rooms, lap records, replays | nfs2se-web |
| Runs in a browser | nfs2se-web and six others, see [Browser](#browser) |

## Forks of NFSIISE

GitHub lists 74 forks. Every branch of 73 was compared with upstream; HinVec/NFSIISE could not be downloaded. Apart from
this fork, 24 have commits of their own.

Upstream rewrote its wrapper in C++20 with SDL3 on 21 December 2026. Of the forks that change the
game, only NFSIISE-renew starts from the rewritten code, as this fork does. The others start from the older C code, so
their changes cannot be merged here directly, only redone.

### Graphics

**[kr4ckhe4d/NFSIISE](https://github.com/kr4ckhe4d/NFSIISE)** [code], November 2026. OpenGL 2 on the desktop.

- Reflections on the road. The road turns wet by itself when it rains; a dry road has only a faint sheen. Rays that leave
  the screen take their colour from the sky.
- Ambient occlusion, bloom, tone mapping, sun shafts, haze, fog per pixel, camera motion blur, screen-space sun shadows.
- Supersampling, MSAA, FXAA, sharpening, mipmaps, anisotropic filtering.
- HD textures: the game's textures are saved as PNG, enlarged with Real-ESRGAN and loaded back.
- Skies from 8K photographs, turned so that their sun is where the game's sun is.
- Distant 3D landscape from real elevation data, for example Uluru for Outback.
- 3D trees in place of the flat ones, so far only near the start of each track.
- Detailed car models with physically based paint, which reflect the sky and the scenery. Wheels spin and steer. Only the
  McLaren F1 has a model; others must be supplied by the player.
- Headlights and darker scenery at night, spray behind cars, raindrops on the camera.
- Wider view on wide screens, with parts of the HUD in the corners. Only in the 32-bit x86 build.
- `Alt+P` switches between the new and the original picture. Its
  [ROADMAP.md](https://github.com/kr4ckhe4d/NFSIISE/blob/master/ROADMAP.md) lists what is still unchecked on a real GPU.

**[dursuntokgoz/NFSIISE-renew](https://github.com/dursuntokgoz/NFSIISE-renew)** [code], December 2026. Three picture modes:

- `classic`: the original look.
- `enhanced` (default): OpenGL 3.3, HDR, MSAA, road reflections, ambient occlusion, bloom, normal maps calculated from the
  textures, motion blur, sharpening, HD textures.
- `remaster`: a second renderer draws the race from the game's own car and track files, with physically based car paint,
  shadow maps, a generated sky with moving clouds and stars, headlights, and wet asphalt. The original HUD is laid on top.
  Cars and tracks can be replaced with `.glb` models.
- All of it was written in five commits over two days, so expect rough edges.

**[gachlab/NFSIISE](https://github.com/gachlab/NFSIISE)** [code], August 2026. A Vulkan renderer beside OpenGL, a 64-bit
port, and tools that record the game's drawing calls and replay them to measure renderers.

**[lndnfsu2-pixel/NFSIISE](https://github.com/lndnfsu2-pixel/NFSIISE)** [code], November 2026. For Windows.

- Installer and launcher for four versions of the game: original software, software with OpenGL, 3dfx through dgVoodoo,
  and NFSIISE.
- Cockpit view with working needles and steering wheel, glowing brake lights, xBR texture enlarging, sharpening,
  selectable detail and view distance, cheats in a text file, Brazilian Portuguese translation.
- The changed game is on the `cockpit` branch, the Windows tools on `master`.

### Platforms and controls

| Fork | What it changes |
|---|---|
| [Ligutrino/NFSIISE](https://github.com/Ligutrino/NFSIISE) [code] | 64-bit Linux and Android, cockpit view, touch controls with a steering wheel, tilt steering and a gear lever |
| [Link4Electronics/NFSIISE](https://github.com/Link4Electronics/NFSIISE) [code] | x86-64 and arm64, SDL3, attempts at big-endian CPUs |
| [aspizu/NFSIISE](https://github.com/aspizu/NFSIISE/tree/wasm) [code] | Browser version on the `wasm` branch, with gamepad and on-screen controls |
| [thiekus/NFSIISE](https://github.com/thiekus/NFSIISE) [code] | Browser version, the first one ([issue 136](https://github.com/zaps166/NFSIISE/issues/136)) |
| [makaherpasswordlostmedia/NFSIIiOS](https://github.com/makaherpasswordlostmedia/NFSIIiOS) [code] | Build for iOS 7 |
| [ToNi3141/NFSIISE](https://github.com/ToNi3141/NFSIISE/tree/ZynqPort) [code] | Zynq board (ARM processor with an FPGA), 2023 |
| [dargor123/NFSIISE](https://github.com/dargor123/NFSIISE) [code] | Build scripts for 32-bit ARM and Windows |
| [FileBin/NFSIISE-nix](https://github.com/FileBin/NFSIISE-nix) [code] | Package for the Nix package manager |
| [kofredwan13/NFS2SE](https://github.com/kofredwan13/NFS2SE) [code] | Start of gamepad code |
| [sonik-br/NFSIISE](https://github.com/sonik-br/NFSIISE) [code] | One fix for controllers on Windows |

### Small or no changes

- Automatic builds only: TC999, teh-pro, shadowlmd.
- One or two small edits to documentation or scripts: git-anti-git (Batocera), TheSharpOwl, rdeprera, Tekkenfede, M-y.
- growwithgm: a [document](https://github.com/growwithgm/NFSIISE/blob/claude/nfs2-se-design-teardown-v75lav/docs/NFS2SE_DESIGN_TEARDOWN.md)
  that takes the game's design apart as the plan of a remake, no code.
- ckorn: an old macOS branch of upstream.
- The remaining 48 have no commits of their own. That includes AdrielXXO/NFSIISE.AndroidDev, although its description
  says "Now with buttons".

## Built on NFSIISE, but not GitHub forks

GitHub does not show these in the list of forks.

**[AshutoshSundresh/nfs2se-modern](https://github.com/AshutoshSundresh/nfs2se-modern)** [readme], Windows. The most new content.

- Three new cars: Vector M12, Bugatti EB110 SS, Bugatti Chiron, each with its own Showcase page.
- Four new tracks: Raceway, Dolphin Cove, Metropolis, Yerba Buena (San Francisco with cable cars).
- Rebuilt scenery for Proving Grounds, Outback, Pacific Spirit, North Country and Last Resort.
- Races with 12 cars together with traffic, more car colours, denser tyre smoke.
- Frame rates above 64, supersampling, bloom, sharpening.

| Project | What it changes |
|---|---|
| [NoiseOvOre/Need-For-Speed-2-SE-Enhanced](https://github.com/NoiseOvOre/Need-For-Speed-2-SE-Enhanced) [readme] | Windows: widescreen with adapted HUD, better horizon, MSAA, longer view distance, launcher |
| [username0x0a/nfs2se-apple](https://github.com/username0x0a/nfs2se-apple) [readme] | macOS with a Metal renderer and true widescreen; iOS and tvOS in progress |
| [nabeelalam/nfs2seios](https://github.com/nabeelalam/nfs2seios) [readme] | iPad, with recording of performance data |
| [veitorman/nfs2se-vita](https://github.com/veitorman/nfs2se-vita) [readme] | PS Vita, 15-50 frames per second |
| [tibelchior/NFS2-PS5](https://github.com/tibelchior/NFS2-PS5) [readme] | PS5 with homebrew, Vulkan renderer, 60 frames per second |
| [hmlendea/nfs2re](https://github.com/hmlendea/nfs2re) [readme] | Plan to replace all assets with open HD ones, and to add tracks and cars |
| [pkgforge-dev/NFSIISE-AppImage](https://github.com/pkgforge-dev/NFSIISE-AppImage) [readme] | AppImage for Linux |

## Different ways to run the original game

### The nfs-recompiled family

[motor-dev/nfs-recompiled](https://github.com/motor-dev/nfs-recompiled) [code] translates the original programs of NFS II SE
and NFS III into C++ by machine. NFSIISE starts from a hand-maintained disassembly instead. It is the base of:

| Project | What it changes |
|---|---|
| [eriken/nfs2sea-recomp](https://github.com/eriken/nfs2sea-recomp) [code] | macOS, the 3dfx version, sharper picture, widescreen races, launcher |
| [gromilicx/nfs2se-apple-silicon](https://github.com/gromilicx/nfs2se-apple-silicon) [readme] | macOS, software version, a panel with 59 cheats |
| [mnmt25/nfs-recompiled-mac](https://github.com/mnmt25/nfs-recompiled-mac) [code] | macOS |
| [PalindromicBreadLoaf/HotPursuitNX](https://github.com/PalindromicBreadLoaf/HotPursuitNX) [code] | Nintendo Switch; NFS II SE is included in spite of the name |
| [TeleTubby666/HotPursuitNX](https://github.com/TeleTubby666/HotPursuitNX) [code] | The same with the 3dfx version, force feedback and a mirror that shows more of the track |
| [AlirezaXdehghan/nfs-recompiled-vita](https://github.com/AlirezaXdehghan/nfs-recompiled-vita) [code] | PS Vita |
| [szymonn121/nfs-recompiled-vita](https://github.com/szymonn121/nfs-recompiled-vita) [readme] | PS Vita, not tried on a real device |
| [htdguide/nfs-recompiled](https://github.com/htdguide/nfs-recompiled/tree/wasm-port) [code] | Browser, `wasm-port` branch |
| [lndnfsu2-pixel/nfs-recompiled](https://github.com/lndnfsu2-pixel/nfs-recompiled/tree/windows-support) [code] | Windows, OpenGL picture for the software version with its cockpit |
| [daaku/nfs-recompiled](https://github.com/daaku/nfs-recompiled) [code] | Runs directly from a read-only CD image |

### Other recompilations and reimplementations

| Project | What it does |
|---|---|
| [sanyokkua/nfs-classics-pc-recompile](https://github.com/sanyokkua/nfs-classics-pc-recompile) [readme] | NFS 1-5 for macOS: up to 4 times the resolution, widescreen, optional picture effects |
| [sanyokkua/nfs-classics-ps1-recompile](https://github.com/sanyokkua/nfs-classics-ps1-recompile) [readme] | The same for the PlayStation versions |
| [alexbeavs-ps1-ports/need-for-speed-ii-recomp](https://github.com/alexbeavs-ps1-ports/need-for-speed-ii-recomp) [readme] | PlayStation version on Windows, Linux and macOS; no play test recorded |
| [Eldricos/Reluva3D](https://github.com/Eldricos/Reluva3D) [readme] | Runs many old games; NFS II SE is partly done |
| [thiekus/re-nfs2](https://github.com/thiekus/re-nfs2) [readme] | Rebuilds the source code from a demo that still contains its debug symbols, about 1500 functions. The [names](https://github.com/thiekus/nfs2-demo-dumps) are published separately |

### Browser

| Project | Method |
|---|---|
| [mrz944/nfs2se-web](https://github.com/mrz944/nfs2se-web) [readme] | Own recompilation of the 3dfx version, playable at [nfs2se.xyz](https://nfs2se.xyz/): online rooms, lap records with replays, touch and tilt control |
| [riza/NFS2WEB](https://github.com/riza/NFS2WEB) [readme] | NFSIISE; the minimap is faulty |
| [xwings/nfs2se](https://github.com/xwings/nfs2se) [readme] | NFSIISE's game code with a new platform layer; not yet tried with real game data |
| [SHEIKHSAAD2561/nfs2se-browser](https://github.com/SHEIKHSAAD2561/nfs2se-browser) [readme] | DOSBox emulation in the page |

Also aspizu, thiekus and htdguide, listed above.

## Patches for the original Windows program

| Project | What it changes |
|---|---|
| [jayyanz/ultnfs2sepub](https://github.com/jayyanz/ultnfs2sepub) ("ultnfs2se") [readme] | The richest one: cockpit view and night driving in the 3dfx version, widescreen up to 32:9, view twice as far, CRT filter, field of view, rumble, all in the game's own options menu |
| [Verok's patch 1.05](https://community.pcgamingwiki.com/files/file/2448-need-for-speed-ii-second-edition-patch-by-verok-verokster-105/) [readme] | The usual base for mods: widescreen, more detailed cars, choice of renderer, no CD needed |
| [CookiePLMonster/SilentPatchNFS90s](https://github.com/CookiePLMonster/SilentPatchNFS90s) [readme] | Bug fixes: threads, controllers, online races |
| [Maslin0/nfs-classics-widescreen](https://github.com/Maslin0/nfs-classics-widescreen) [readme] | On top of Verok's patch: HUD at the screen edges, gamepad hints in the menus |
| [zaps166/NFSIISEN](https://github.com/zaps166/NFSIISEN) [readme] | The software version on modern Windows, by the author of NFSIISE |
| [lsnderick/NFSIISE_D3DPatch](https://github.com/lsnderick/NFSIISE_D3DPatch) [readme] | Direct3D 5 in place of 3dfx, for Windows 95, 98 and XP |
| [SubpixelDynamics/Glide2-CIF](https://github.com/SubpixelDynamics/Glide2-CIF) [readme] | The 3dfx version on an ATI 3D Rage Pro under Windows 98 |

## New engines that read NFS II files

These replace the program and use only its data, so handling and opponents are not the original ones.

- **[OpenNFS](https://github.com/OpenNFS/OpenNFS)** [readme]: one engine for NFS 1-5 with dynamic light and shadows. NFS II cars and
  tracks load to about 90%. It is not a finished game.
- **OpenNFS forks** [code]: [maxw4334](https://github.com/maxw4334/opennfs-Daniel-fork) is the most active, with racing, police and
  traffic, mainly for NFS III and High Stakes. [Centrale73](https://github.com/Centrale73/OpenNFS_AI_Mods) began a tyre and
  engine heat model. [ilanTech-dev](https://github.com/ilanTech-dev/OpenNFS) works on Porsche Unleashed.
- **[TECHNICANGEL/VulkanOpenNFS](https://github.com/TECHNICANGEL/VulkanOpenNFS)** [code]: OpenNFS with a start of a Vulkan renderer. In
  spite of the name there is no ray tracing in it.
- **[Spirited Drive](https://github.com/BytesNRust/spirited-drive)** [readme]: a new engine for the first game of the series. Its editor,
  not released yet, imports the cars and tracks of an NFS II SE disc. Its rules for contributors refuse ray-traced reflections.

## Ray tracing

No project that adds ray tracing to Need for Speed II was found: not in the files of any NFSIISE fork with its own commits, not
in the other projects above, and not in web searches. Projects that do have it are for later games:

| Project | Game | What it has |
|---|---|---|
| [j0braun/overbright](https://github.com/j0braun/overbright) [readme] | **Underground 2** (2004) | New engine in Rust; optional ray-traced reflections and shadows |
| [Ekozmaster/NFSU2-RTX-Remix](https://github.com/Ekozmaster/NFSU2-RTX-Remix) [readme] | **Underground 2** | Path tracing through NVIDIA RTX Remix |
| [47PADO47/nfs-mw](https://github.com/47PADO47/nfs-mw) [readme] | Most Wanted (2005) | New engine in Rust; optional ray-traced reflections, shadows and global illumination |

RTX Remix itself is made for games that use DirectX 8 or 9. NFS II SE uses 3dfx Glide, so it does not work with it directly.

## Mods, translations and tools

- **[NFSAddons](https://www.nfsaddons.com/downloads/nfs2/)** lists 32 tracks, 33 cars and 13 tools for NFS II. Examples: tracks
  converted from NFS 1, III and High Stakes (Vertigo Ridge, Celtic Ruins, Summit), the cars Hennessey Venom GT and
  Mercedes CLK GTR, **Track Extender** (adds tracks without replacing the original ones) and **Unlocked Pack** (12 cars with traffic).
- **Translations:** [Brazilian Portuguese](https://github.com/fqsguitar/NFSIISE-PTBR),
  [experimental Russian](https://github.com/vdistortion/nfs2se-localization-editor).
- **File formats:** [TailsLab](https://github.com/AndyGura/tailslab) (editor and format descriptions for NFS 1-9),
  [Blender add-on for NFS II models](https://github.com/polysouplist/blender_nfs2_models),
  [nfs2tools](https://github.com/hmlendea/nfs2tools) (records and texts),
  [replay format](https://github.com/Ruslan0Dev/nfs2).
- **Records:** [online ranking](https://github.com/vgarcia007/NFSIISE-Online-Ranking-Stats-Sync),
  [race capture](https://github.com/hoovdizz/NFS-Race-Capture-Release).

## What may be missing

- Projects outside GitHub that search engines do not show, and anything shown only in videos or on Discord.
- Forks of forks, and five forks that GitHub counts (79) but does not list.
- Repackaged copies of the game with EA's data inside were left out on purpose.
