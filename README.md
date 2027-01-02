<div align="center">

<img src="logo.png" width="120" alt="Claudium logo">

# Claudium

**Decorates your Geometry Dash levels, right in the editor.**

Pick a style, preview it on your own level, use it.

[**Download**](../../releases/latest) · [How to install](#install) · [How to use](#how-to-use) · [All styles](#styles) · [FAQ](#faq)

</div>

![A plain layout and the same layout in two styles](docs/before-after.png)

Claudium is a [Geode](https://geode-sdk.org) mod for Geometry Dash. It reads the layout you built and decorates it: blocks, slopes, spikes, orbs, portals and the background. The decoration is made of normal Geometry Dash objects, so you can edit it afterwards like anything else in the editor.

## What it does

- **54 styles**, each with its own spikes and its own frames for orbs and portals. Eight of them are modelled on famous levels.
- **10 structure styles** that structure your layout with default objects: chains of blocks, pillars, steps, ramps, outlines, spikes and saws. Decorate it yourself, or put any style on top.
- **A 3D style** (experimental). The walls and roofs of *Diorama 3D* shift with the camera while you play.
- **Pictures** (experimental). Choose an image and Claudium rebuilds it from soft dots, each one moved, stretched, turned and colored until all of them together look like the image, not from a grid of little squares. Choose several and they become an animation.
- **Follows your level.** Touching blocks become one shape, slopes are filled, and scenery goes where the player's camera is.
- **Preview first.** See a style on the part of the level you are looking at before anything is kept.
- **12 color themes** for every style, or five colors of your own.
- **Leaves your gameplay alone.** Your layout stays where it is, and one button takes the decoration off again.
- **Respects hidden objects.** Anything you set to *Hide* is ignored and stays hidden.
- **Turns finished levels back into layouts**, with a backup copy saved first.
- **Beat sync.** Finds the tempo of your song, so the glow can pulse with it.
- **Own Idea** (optional): describe a style in your own words and Claude designs it.

## Install

You need **Geometry Dash 2.2091** and **[Geode](https://geode-sdk.org/install) 6.1.0 or newer**.

One file works on Windows, macOS, Android and iOS. The versions for phones and macOS are new and have not been tested much yet.

1. Install the **node IDs** mod from the Geode mod list in the game, if you don't have it yet.
2. Download `noxel.claudium.geode` from the [latest release](../../releases/latest).
3. Close the game and put the file into the `geode/mods` folder:
   - **Windows (Steam):** usually `C:\Program Files (x86)\Steam\steamapps\common\Geometry Dash\geode\mods`
   - **Android:** `Android/media/com.geode.launcher/game/geode/mods`
   - **iOS and macOS:** the `geode/mods` folder inside the game folder of Geode
4. Start the game. Claudium shows up in the Geode mod list.

Instead of steps 3 and 4 you can also use the button in the Geode mod list that installs a mod from a file, then restart the game.

To update, replace the old file with the new one.

## How to use

<img src="docs/menu.png" width="640" alt="The Claudium window with its style list">

1. Open your level in the editor. Save it first, or work on a copy.
2. Press the **Claudium button** next to the playback buttons.
3. **Click a style.** It appears on your level as a preview.
4. In the preview bar at the top, use the arrows to try other styles, the color dots to change the theme, **Colors** to pick your own, and the star to keep a favorite.
5. Press **Use** to decorate the whole level, or close the bar to go back to how it was.

> **Tip:** Playtest the level once in the editor before you decorate it. Claudium then knows where the camera really goes. Without a playtest it has to estimate the path.

### Buttons

| Button | What it does |
| --- | --- |
| **Shuffle** | Decorates again in the same style with a different arrangement |
| **Structure** | Opens the styles that structure your layout with default objects |
| **Tools** | Switches, song tempo, *Make layout* and *Picture* |
| **Remove** | Deletes the decoration Claudium added. Press it again to delete the structure as well. Your layout stays |
| **Gear** | Mod settings: object limit and the API key for *Own Idea* |

### Tools

| Switch | What it does |
| --- | --- |
| Background | Scenery behind the level |
| Details | Small decoration on and around the blocks |
| Supports | Pillars and chains that hold up floating blocks |
| Motion | Lets some of the decoration move |
| Color changes | Changes the mood in the course of the level |
| Beat pulse | Makes the glow pulse with the song |
| No object limit | Ignores the limit in the settings (80,000 objects by default, 40,000 on phones) |
| Orbs and portals | Frames around orbs, pads and portals (experimental) |

**Detect** finds the tempo of the song. You can also type the BPM yourself.

**Make layout** turns a finished level into a layout. Everything with a hitbox, hidden objects and gameplay triggers stay, decoration is deleted. A copy named *"… Backup"* is saved to your created levels first.

### Pictures (experimental)

![A picture on the left and the same picture made of 2704 objects on the right](docs/picture.png)

1. Press **Tools → Picture** and choose a PNG, JPG or WebP. Transparent parts stay empty. Choose several for an animation.
2. Set how many objects it may use. Simple pictures use fewer on their own.
3. Tap the spots that matter most, like a face. They get more of the objects.
4. Press **Place**. The picture appears in the middle of the screen, behind your level, and is selected so you can move it. **Remove** in the same window deletes all pictures of the level.

The objects have no hitbox and share five color channels. Styles leave them alone, *Make layout* deletes them like other decoration.

**Animations** play the pictures in the order of their file names, once or in a loop, for as long as you set for each. The object limit is for all pictures together, and what stays the same in all of them, like a background, is only built once. Claudium places the triggers too: in the editor all pictures lie on top of each other, so playtest the level to see it move. Leave the toggle triggers in front of the start of the level where they are, they hide the pictures that are not on yet. An animation takes longer to calculate than a single picture.

They are ordinary objects, but many of them in one spot can lag, and players have reported failed uploads of levels with thousands of objects. Start with 3000 or fewer. Only use pictures you are allowed to share.

### Own Idea (optional)

Type something like *"a flooded library at night"* and Claude designs a style for it. This is the only feature that needs the internet, an [Anthropic API key](https://platform.claude.com) and API credit, which costs money. All built-in styles work offline and for free.

- Your description, a short summary of the level (its size, the number of blocks, slopes and spikes, and the game modes) and the current style are sent to the Anthropic API. The level itself is not.
- The key is stored **unencrypted** in the mod settings on your device. Never share that file. You can set the environment variable `ANTHROPIC_API_KEY` instead.

## Styles

The pictures are rendered with a preview tool from the real objects, so details can look a little different in the game.

**Detailed**

![Foundry, Basilica, Mainframe](docs/detailed.png)

**Famous**, modelled on well-known levels without copying any parts of them

![Nine Circles, Bloodbath, Sonic Wave, Tartarus, Deadlocked, The Nightmare, Windy Landscape, Fingerdash](docs/famous.png)

**Structure** (10), default objects only, no decoration and no colors. New blocks look like the ones your layout is made of. They have no hitbox, spikes and saws included, and stay out of the way of the player. Playtest the level first: without a playtest Claudium leaves out every place you might need

![Blocks, Pillars, Steps, Slopes, Outline, Arches, Bricks, Chains, Saws, Mixed](docs/structure.png)

**3D** (experimental), the same spot from three camera positions

![Diorama 3D from three camera positions](docs/3d.png)

<details>
<summary><b>Nature</b> (12)</summary>

![Sky Islands, Aurora, Sunset Bay, Jungle, Tide, Crystal Cave, Forest, Frozen, Golden Hour, Abyss, Rose Garden, Desert](docs/nature.png)

</details>
<details>
<summary><b>Places</b> (8)</summary>

![Pirate Cove, Reactor, Cathedral, Ancient Temple, Clockwork, Night City, Castle, Toxic Lab](docs/places.png)

</details>
<details>
<summary><b>Fantasy</b> (8)</summary>

![Dragon Scale, Pixel World, Relic, Inferno, Deep Space, Candy, Moonlit, Hive](docs/fantasy.png)

</details>
<details>
<summary><b>Glow</b> (5)</summary>

![Circuit, Neon Grid, Eclipse, Core, Retro Wave](docs/glow.png)

</details>
<details>
<summary><b>Modern</b> (9)</summary>

![Pop Art, Orbit, Glass, Midnight, Monochrome, Blueprint, Low Poly, Storm, Flat Wave](docs/modern.png)

</details>
<details>
<summary><b>Classic</b> (16)</summary>

Version 1.5 rebuilt 16 styles. The old versions are still here, unchanged, in case you liked them more.

![The old versions of Tide, Abyss, Crystal Cave, Dragon Scale, Jungle, Eclipse, Inferno, Frozen, Storm, Relic, Deep Space, Night City, Clockwork, Circuit, Low Poly and Midnight](docs/classic.png)

</details>

## FAQ

**The 3D style looks flat or broken in the editor.**
Triggers create the depth, so it only shows while the level is running. Start a playtest to see it.

**The level lags after decorating.**
Lower *Max. objects* in the settings, or turn off *Background* or *Details* in the tools, and decorate again.

**The scenery is in the wrong place.**
Playtest the level once in the editor, then decorate again. Camera triggers such as zoom, static and offset are not taken into account yet.

**Some blocks were not decorated.**
Check whether they are set to *Hide*. Those are skipped on purpose.

**Can I use it on an already decorated level?**
Yes, but run *Tools → Make layout* first, so that the old and the new decoration don't mix.

**I found a bug.**
Please [open an issue](../../issues) with a screenshot, the name of the style and what the spot looks like without decoration.

## Building it yourself

<details>
<summary>For developers</summary>

You need the [Geode SDK and CLI](https://docs.geode-sdk.org/getting-started/) with the `GEODE_SDK` environment variable set, Visual Studio 2022 with the C++ tools, LLVM (`clang-cl`), CMake and Ninja. The MSVC compiler itself does not work, use `clang-cl`. In an *x64 Native Tools Command Prompt*:

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl -DGEODE_DONT_INSTALL_MODS=ON
cmake --build build
```

The result is `build/noxel.claudium.geode`. It only works on the system it was built for. The workflow in `.github/workflows` builds one file for all systems.

| Folder | What is in it |
| --- | --- |
| `src/core` | The decorator itself. It does not depend on Geode or the game |
| `src/core/Presets.cpp`, `Famous.cpp` | The styles |
| `src/core/Craft.cpp` | Scenery and block materials of the styles rebuilt in 1.5 |
| `src/core/Structure.cpp` | The structure styles |
| `src/core/Stage.cpp` | The 3D style |
| `src/core/Picture.cpp` | Turns pictures into objects |
| `src/Editor.cpp` | Reads the level and places the objects |
| `src/main.cpp` | The windows in the editor |
| `src/Claude.cpp` | *Own Idea* |
| `test/main.cpp` | Test that decorates a sample layout with every style, without the game |

The test runs on its own. Its argument is an existing folder for the output:

```sh
clang++ -std=c++20 -O2 src/core/*.cpp test/main.cpp -o decotest
mkdir out
./decotest out
```

</details>

## Credits

Made by **Noxel** with the help of Claude.

Claudium is a fan project. It is not affiliated with or endorsed by RobTop Games or Anthropic. Geometry Dash belongs to RobTop Games. The famous levels the styles are named after belong to their creators.
