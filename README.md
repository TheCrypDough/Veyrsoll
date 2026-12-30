# Veyrsoll

A night train returns empty with a punched ticket for a station six inches below the village. You're standing on a model maker's table.

![The approach to Dhorvess, captured from the Windows game](Docs/Arrival.jpg)

## Dhorvess Walk

This is a playable Unreal Engine 5.9 prototype in active development. Follow two paper tickets through the street, find what the public bridge remembers and get two passengers onto the brass rings. The current checkpoint runs a single local journey. The shared world and the city beneath the table are still in development.

A packaged Windows build starts with **Veyrsoll.exe**. Keep its neighboring folders together. The repository contains the project source and playable assets. It excludes the engine, installed SDKs, generated binaries, save files and private services.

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
| E | Take a ticket, listen or talk |
| R | Leave a shadow to retrace your steps |
| Tab | Switch between your height and the height of a visitor to the workshop |
| 1 or 2 | Answer the conductor |
| P | Options, replay, leave the game |
| H, M | Hide guidance or mute sound |
| Shift + F1 in the editor | Release the mouse |

The first journey uses a local Unreal save. **P** then **N** starts a temporary replay without writing to that save.

### Check a build

Launch a separate test process with `-TestControls` for simulated mouse and key input, `-TestWalk` for the train or `-TestWalk -LampRoute` for the second choice. These runs use the real player movement component and a private in-memory notebook. Look for `VEYS_INPUT_TEST PASS` or `VEYS_WALK_TEST PASS` in the game log. The walking test also writes screenshots under the game's Saved directory. These checks cover the local route and serialization.

### Art and audio

The textures in `Art` and the original score and foley in `Content/Listening` were created for this project with image and audio generation tools. The lettering uses EB Garamond and Inter, distributed with their SIL Open Font Licenses in `Resources/Lettering`. The editor scripts in `Tools` are for authoring the map, materials and recordings. Play uses the checked-in Unreal assets directly.
