# Veyrsoll

A night train returns empty with a punched ticket for a station six inches below the village. You're standing on a model maker's table.

This repository is the native Unreal Engine 5.9 experiment. Its first walk explores Dhorvess at street level. The earlier browser game, personal notes and player records live separately.

## Working on the project

Install Unreal Engine 5.9 for Windows, Visual Studio C++ Build Tools, the Windows SDK, a .NET Framework SDK and Git LFS. Clone with LFS enabled. Use `git lfs pull` after cloning if binary assets appear as text.

The two Unreal targets are VeyrsollEditor and Veyrsoll. Content under `Content/Display` comes from the project's own textures and the editor script `Tools/bake.py`. The game uses the engine's empty entry level. The street is assembled by game code when play begins.

Keep engine installations, SDKs, player saves, intermediates and private services outside version control.
