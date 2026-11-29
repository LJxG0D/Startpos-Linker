<p align="center">
  <img src="logo.png" width="160" alt="StartPos Linker logo">
</p>

# StartPos Linker

A [Geode](https://geode-sdk.org) mod for Geometry Dash that links your **start position copy** of a level to the **original level**, so you can switch between them with one button or key. No more searching for the level every time you go from practicing to real attempts.

## Features

- Link any of your created levels to an online level using its **level ID**
- Switch between the two front pages with a button or a key
- Switch while playing with a key or from the pause menu
- Links are saved, so you only set them up once
- Buttons use the game's textures, with a white-outlined style for the [GDClean](https://github.com/Asky740/gdclean) texture pack

## Requirements

| Geometry Dash | Geode | Devices |
| --- | --- | --- |
| 2.2081 | 5.11.2 or a newer 5.x | Windows, macOS, iOS, Android |
| 2.2091 | 6.0.0 or a newer 6.x | Windows, macOS, iOS, Android |

You also need the **Node IDs** mod. Install it from the in-game Geode menu if you don't have it.

## Installation

1. Install [Geode](https://geode-sdk.org/install) if you haven't already.
2. Go to the [**Releases**](../../releases) page and download the zip for your game version: `GD-2.2081.zip` or `GD-2.2091.zip`.
3. Unzip it and open the folder for your device. On Android, pick `Android64` for most phones, or `Android32` for older 32-bit ones. The file you need is `ljxgod.startpos-linker.geode`.
4. Put that file in your Geode mods folder. On Windows, this is `geode/mods` inside your Geometry Dash folder.
5. Restart the game.

## How to use

### 1. Make your copy

Copy the level you want to practice into your created levels, and add your start positions.

### 2. Link it

Open your copy's page and press the **link button** (chain icon) next to the share button. The original level's ID is usually filled in for you. Check it, or type it in, then press **Link**.

### 3. Switch

| Where you are | How to switch |
| --- | --- |
| Your copy's page | Press the **switch button** (arrows icon) or **S** |
| The original level's page | Press the switch button on the left side, or **S** |
| Playing either level | Press **S** |
| Pause menu | Press the switch button |

To change or remove a link, press the link button again.

## Settings

| Setting | What it does | Default |
| --- | --- | --- |
| Switch Level | The key that switches between your copy and the original | S |
| Pause Menu Button | Shows the switch button in the pause menu, which is useful on phones and tablets | On |

## Good to know

- Switching while playing quits the current level and starts the other one **from the beginning**.
- You need to be online the first time, so the original level can be downloaded.
- If you link several copies to the same level, switching back opens the one you used last. After restarting the game, it may pick a different one.
- **If you disable or uninstall the mod, your links are removed the next time the game saves.** Your levels are not affected, but you'll need to link them again.
- The GDClean button style depends on the pack's file name, so keep "GDClean" in it.

## Reporting a problem

Open an [issue](../../issues) and include your device, game version, Geode version, what you were doing, and a screenshot or crash log if you have one.

## Building from source

With the [Geode CLI and SDK](https://docs.geode-sdk.org/getting-started/) set up, run this in the project folder:

```
geode build
```

The project is set up for Geometry Dash 2.2091. The [build workflow](.github/workflows/build.yml) builds both supported game versions on GitHub, and shows the changes needed for 2.2081.

## Credits

Made by **LJxGOD**.
