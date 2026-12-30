# Veyrsoll

A night train returns empty with a punched ticket for a station six inches below the village. You're standing on a model maker's table.

![The approach to Dhorvess, captured from the Windows game](Docs/Arrival.jpg)

## Dhorvess Walk

This is a playable Unreal Engine 5.9 prototype in active development. Turn right at the moth mask for the occupied workshop or take two tickets from the red press on the left. Look closely at the second fare. The current checkpoint runs a single local journey. The shared world and the city beneath the table are still in development.

A packaged Windows build starts with **Veyrsoll.exe**. Keep its neighboring folders together. The repository contains the project source and playable assets. It excludes the engine, installed SDKs, generated binaries, save files and private services.

### Move an occupied building

![The Maskhouse being held on the public footbridge, captured in Unreal](Docs/Crossing.jpg)

Walk in through the front door of **Qassurek** and turn left onto the red staircase. Find Yssavet behind the upstairs bench. Use **E** to inspect the unfinished ivory moth, then **E** again to ask her permission. Return outside, face the sign and use **E** to lift the shop. Try **E** on the bridge, then follow the gold corners at the blue houses. Stand just short of the marked garden, place the shop, check the mask again and finish the fitting at the downstairs counter. The payment goes to the seller. The building stays hers.

![Yssavet working upstairs, captured in Unreal](Docs/Workroom.jpg)

After a successful move, face the settled shop and use **F** to compare the two finishes. **E** can take the whole operation home again. The offline save records the last safe site, so quitting during a carry brings the shop back there.

### Build from source

1. Install Git LFS, Unreal Engine 5.9 for Windows, Visual Studio C++ Build Tools for game development, a Windows SDK and a .NET Framework SDK. Clone this repository and run `git lfs pull`.
2. Generate project files from `Veyrsoll.uproject`. Build **VeyrsollEditor** in **Development Editor** for Win64. Alternatively use Unreal's `Build.bat` with the same target from PowerShell.

```powershell
$Project = (Resolve-Path ./Veyrsoll.uproject).Path
& "$env:UE_5_9_ROOT/Engine/Build/BatchFiles/Build.bat" VeyrsollEditor Win64 Development "-Project=$Project" -WaitMutex
```

3. Open the project and press **Play**. The level is **Content / Maps / Dhorvess**. The preview is created in the viewport and rebuilt for play. Use **Play Veyrsoll.cmd** to run a staged build or launch directly through Unreal. For a custom install, set `UE_5_9_ROOT` to the folder containing `Engine`.

### Controls

| Input | Action |
| --- | --- |
| WASD, mouse or arrow keys | Walk and look |
| Left Shift, Space, right mouse | Run, jump, inspect a detail |
| E | Inspect, talk, take a fare, lift or place |
| F | Change the settled Maskhouse finish after a move |
| R | Leave a shadow to retrace your steps |
| Tab | Switch between your height and the height of a visitor to the workshop |
| 1 or 2 | Answer the conductor |
| P | Options, replay, leave the game |
| H, M | Hide guidance or mute sound |
| Shift + F1 in the editor | Release the mouse |

The first journey uses a local Unreal save. **P** then **N** starts a temporary replay without writing to that save.

### Check a build

Launch a separate test process with `-TestControls` for simulated mouse and key input, `-TestWalk` for the train or `-TestWalk -LampRoute` for the second choice. These runs use the real player movement component and a private in-memory notebook. Look for `VEYS_INPUT_TEST PASS` or `VEYS_WALK_TEST PASS` in the game log. The walking test also writes screenshots under the game's Saved directory. These checks cover the local route and serialization.

Use `-TestCarry` for the complete occupied-shop round trip. The test walks the character into the shop, climbs the stairs, obtains the grant, checks the public-path refusal, tries both finishes at a matching sightline, visits the back door, fits one mask and brings the shop back. The success marker is `VEYS_LIFT PASS`. Use `-TestPortraits` to inspect the character surfaces.

### Art and audio

The textures in `Art` and the original score and foley in `Content/Listening` were created for this project with image and audio generation tools. The lettering uses EB Garamond and Inter, distributed with their SIL Open Font Licenses in `Resources/Lettering`. The editor scripts in `Tools` are for authoring the map, materials and recordings. Play uses the checked-in Unreal assets directly.

The original fictional portrait atlases are fitted to articulated characters by `Tools/fit.mjs` using MediaPipe Tasks Vision. The topology is adapted from MediaPipe under the [Apache License](Resources/Cast/media-license.txt). No camera is used. The model and authoring packages are unnecessary at runtime. The fitted surface coordinates are in `Resources/Cast/Residents.json`.

### Local shared-world test

The Windows game above runs solo. A separate protocol test in `World` connects two clients to one SpacetimeDB database over loopback. It verifies the occupied-shop rules, identity continuity, individual receipts, a failed placement, a disconnect and a reverse trip. It does not yet connect two Unreal games. Hosting, public accounts and scale testing remain open.

For this test, use Windows x64, Node 24.22.1 and the [SpacetimeDB 2.18.0 Windows release](https://github.com/clockworklabs/SpacetimeDB/releases/tag/v2.18.0). Set `VEYRSOLL_DB_BIN` to the folder holding the official CLI and standalone executables. From `World` run the following commands.

```powershell
npm ci --ignore-scripts
npm run check
node realm.mjs serve --lab=first-walk
```

When the operator prints `VEYS_REALM_READY`, run `npm test` in a second terminal in `World`. Use Ctrl+C in the first terminal to stop the test world. Each complete test spends the simulated escrow. Pick a fresh lab name on the next run. Lab data, local keys and CLI state stay in `Saved/RealmLab`. The lab uses only 127.0.0.1 on ports 3755 and 3757. No public server or paid account is required. The turning gauge and loaded cart are represented by validated actions at the designated plots. Physical cart handling is still to come.
