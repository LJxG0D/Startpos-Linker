# StartPos Linker

A Geode mod for Geometry Dash **2.2081** (Geode **5.11.2**) and **2.2091** (Geode **6.0.0**) that links a start position copy
in your created levels to the original online level, so you can switch between them.

How to use the mod in game is described in [about.md](about.md).

## Building

This project is source code. It has to be compiled into a `.geode` file before the game can load it.

### Option A: build on GitHub (nothing to install)

1. Create a new GitHub repository.
2. Upload everything in this folder, **including the hidden `.github` folder**.
   Dragging files into the website can skip hidden folders. If it does, use
   "Add file > Create new file", name it `.github/workflows/build.yml` and paste in the contents.
3. Open the **Actions** tab and wait for "Build Geode Mod" to finish.
4. At the bottom of the finished run, download the artifact for your device and game version
   (for example `Windows-GD-2.2081`) and unzip it.

Each combination builds separately, so one failing does not stop the others.

### Option B: build on your computer

1. Install a C++ compiler (Visual Studio 2022 with "Desktop development with C++" on Windows),
   CMake, and the [Geode CLI](https://docs.geode-sdk.org/getting-started/geode-cli).
2. Set up the SDK. These steps and `mod.json` target **2.2091**. For 2.2081, change `geode` to
   `5.11.2`, every `gd` entry to `2.2081` and `geode.node-ids` to `>=v1.23.2` in `mod.json`, use
   SDK 5.11.2, and set `GEODE_BINDINGS_REPO_PATH` to a checkout of
   [geode-sdk/bindings](https://github.com/geode-sdk/bindings) at commit
   `1605f500d053f8de122bf5c7dc6d17c24866e02e`. Also configure CMake with
   `-DSKIP_BUILDING_CODEGEN=OFF`:
   ```
   geode sdk install
   geode sdk install-binaries
   ```
3. In this folder:
   ```
   geode build
   ```

The [Geode getting started guide](https://docs.geode-sdk.org/getting-started/) covers each platform.

## Installing

Put `ljxgod.startpos-linker.geode` in the `geode/mods` folder inside your Geometry Dash folder,
then restart the game. Install the **Node IDs** mod if Geode asks for it.

## Making it yours

In `mod.json`, change `developer` and the first half of `id` (`ljxgod.startpos-linker`) to your
own name. Do this **before** you start linking levels or changing settings.

## Test checklist

1. Link a copy to its original; check the notification appears.
2. Use the switch button on both front pages, and the back button afterwards.
3. Press F6 on both front pages, then while playing the copy and the original.
4. Quit after switching; you should land on that level's front page.
5. Restart the game and confirm the link is still there.

## Files

| Path | Purpose |
| --- | --- |
| `src/Links.*` | Saving and finding links |
| `src/Switcher.*` | Downloading and switching levels |
| `src/SwapLayer.*` | Loading screen between two levels |
| `src/LinkPopup.*` | Level ID popup |
| `src/hooks/` | Changes to the game's menus and gameplay |
| `resources/`, `logo.png` | Button and mod icons |
