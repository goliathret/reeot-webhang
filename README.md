# Web Hang

A mod for EdgeOfTimeRecomp's 2.0 update. Click the left stick in the air, and Spider-Man hangs from a web upside down.

| Button | In the hang |
|---|---|
| Left stick | swings |
| Right trigger | swings faster, up to a real web swing |
| X / Y | down / up the web |
| B | shoots webs |
| A | jumps off |
| Left stick click | lets go |

When he hangs calmly, the camera comes near.

You can change the keys and buttons in **Options > Controls > Configure Buttons**. The rows of the mod are at the end.
The settings are in **Options > Mods**.

## Install

Put the folder `reeot_webhang` from the [latest release](../../releases/latest) into the folder `mods` of the game.

## Build

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DREEOT_DIR=<source of the game>
cmake --build build
```

The mod is then in `build/mods/reeot_webhang`.

[src/main.cpp](src/main.cpp) makes the pak from the code of the mod and the poses in [assets](assets), which Blender can
open. [src/hang.cpp](src/hang.cpp) is the move, and [src/hero](src/hero) has where things are in the game.
[extract/main.cpp](extract/main.cpp) takes the poses out of the game again:

```powershell
cmake -B build -DREEOT_GAME_DATA=<folder Data of your game>
cmake --build build --target extract
```