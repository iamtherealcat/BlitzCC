# BlitzCC

![BlitzCC with the animated cat and 3D preview on a Code Engine background](docs/preview.png)

An independent recreation of the Blitz.cc interface by Code Engine. Explore three layouts built with Dear ImGui, C++20 and DirectX 11. The controls affect local UI state only. The application runs offline and does not connect to a game, account or music service.

## Try it

1. Start on **Visuals**. Open the three dots on the Chams card to expand its material list. Open **Settings** to try the three themes.
2. Press **F6** for the animated cat. Click it to change the speech bubble. Open **Visuals** here and drag the character to rotate it. Click the three dots on Player ESP to try the color picker.
3. Press **F6** again to browse the compact **Configs** screen. Search for a profile or create one for the current session.

| Input | Action |
| --- | --- |
| F6 or profile | Cycle through the three layouts |
| F8 | Cycle through the status and music widgets |
| Ctrl + mouse wheel | Resize the interface |
| Insert | Toggle the menu while the app has focus |
| Escape | Dismiss an active panel or exit |

## Build on Windows

Install **Visual Studio 2026** with Desktop development with C++, MSVC v145 and a Windows SDK. Open [BlitzCC.sln](BlitzCC.sln), select **Release / x64** and press **Ctrl+F5**. The resulting executable is in `bin/Release/BlitzCC.exe`.

To build and run the offline tests in PowerShell, use the repository root.

```powershell
.\build.ps1 -Test
```

## Source map

[main.cpp](framework/main.cpp) hosts the Win32 window. [gui.cpp](framework/gui.cpp) draws the screens. The [widgets](framework/widgets/), [renderer](framework/helpers/), [embedded resources](framework/data/) and [test route](framework/tests/replay.hpp) are separate.

## Credits and scope

This is an unofficial visual study based on recordings of Blitz.cc. It is independent of the original product and its developers. Some controls and animations were reconstructed from partial views. The music panel uses original sample text. No video or music files are required.

The [FBI preview](framework/data/model/) uses the existing local CS2 agent mesh and five textures. The [pose](framework/headers/pose.hpp) transforms the joints and geometry together. This character differs from the original recording. The model and textures belong to their respective owners. The original interface, names, trademarks and artwork belong to their respective owners. Permission to redistribute third-party content is not granted by this repository.

Bundled licenses cover [Dear ImGui](thirdparty/imgui/LICENSE.txt), [Inter](framework/data/fonts/Inter-OFL.txt) and [Font Awesome](framework/data/fonts/FontAwesome-LICENSE.txt).
