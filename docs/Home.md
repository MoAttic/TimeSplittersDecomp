[![Overview](Artifacts/overview-us-2.0.svg)](https://itsmo.me/attic/cake-unbake/)

# TimeSplitters

This wiki is the code sourced handbook of the TimeSplitters decompilation. The rules of these pages live in [Meta](Meta).
The baseline of the clean code guardrails is in [GuardrailsBaseline](GuardrailsBaseline).

<!-- cakeunbake:modules:begin -->
## Anatomy

[![Overview](Artifacts/overview-us-2.0.svg)](https://itsmo.me/attic/cake-unbake/)

- [Header](Header): every header and the symbols it declares.
- [Blobs](Blobs): every `@blob` tag of the code.

### Source

- [MmFiles](MmFiles): 3 types, 0 functions
- anim
  - [Anim](Anim): 37 types, 33 functions
- bg
  - [Bg](Bg): 47 types, 74 functions
- boss
  - [Boss](Boss): 8 types, 18 functions
  - [Marker](Marker): 0 types, 1 function
- cam
  - [Cam](Cam): 3 types, 6 functions
- chr
  - [Chr](Chr): 40 types, 27 functions
- em
  - [Dl](Dl): 6 types, 21 functions
  - [Em](Em): 4 types, 13 functions
  - [Image](Image): 2 types, 10 functions
- enemy
  - [Enemy](Enemy): 16 types, 6 functions
- file
  - [File](File): 3 types, 15 functions
  - [Inflate](Inflate): 1 type, 12 functions
  - [Preload](Preload): 3 types, 14 functions
- front
  - [Front](Front): 6 types, 16 functions
  - [FrontMpg](FrontMpg): 46 types, 149 functions
  - [Frontfx](Frontfx): 7 types, 16 functions
  - [Frontred](Frontred): 2 types, 4 functions
  - [Gui](Gui): 4 types, 15 functions
  - [Loading](Loading): 5 types, 4 functions
  - [Mcseq](Mcseq): 4 types, 5 functions
  - [Menus](Menus): 10 types, 14 functions
  - [Textbox](Textbox): 2 types, 4 functions
  - [Zoombox](Zoombox): 3 types, 7 functions
- fx
  - [Blastring](Blastring): 2 types, 4 functions
  - [Credits](Credits): 10 types, 18 functions
  - [Decal](Decal): 15 types, 22 functions
  - [Imageproc](Imageproc): 2 types, 7 functions
  - [Particle](Particle): 28 types, 54 functions
  - [Roomlight](Roomlight): 7 types, 8 functions
  - [Specialfx](Specialfx): 6 types, 5 functions
  - [Starfield](Starfield): 7 types, 8 functions
  - [Weather](Weather): 1 type, 10 functions
  - [Zbtest](Zbtest): 9 types, 24 functions
- game
  - [Challenge](Challenge): 7 types, 13 functions
  - [Cheats](Cheats): 3 types, 6 functions
  - [Demo](Demo): 1 type, 6 functions
  - [Game](Game): 29 types, 32 functions
  - [Signon](Signon): 12 types, 25 functions
  - [Stats](Stats): 3 types, 25 functions
  - [Unlock](Unlock): 5 types, 9 functions
- gun
  - [Bullet](Bullet): 7 types, 23 functions
  - [Cartridge](Cartridge): 9 types, 5 functions
  - [Gun](Gun): 67 types, 50 functions
- hittest
  - [Hittest](Hittest): 0 types, 15 functions
- hud
  - [Hud](Hud): 23 types, 27 functions
- ilink
  - [Ilink](Ilink): 0 types, 9 functions
- joy
  - [Joy](Joy): 3 types, 44 functions
- lv
  - [Lv](Lv): 3 types, 4 functions
  - [Lvsetup](Lvsetup): 27 types, 27 functions
- mapmaker
  - [MmDialogs](MmDialogs): 25 types, 39 functions
  - [MmDraw](MmDraw): 9 types, 22 functions
  - [MmMain](MmMain): 14 types, 31 functions
  - [MmMenus](MmMenus): 24 types, 37 functions
  - [MmObjs](MmObjs): 4 types, 19 functions
  - [MmTiles](MmTiles): 2 types, 5 functions
  - [Mmfile](Mmfile): 8 types, 14 functions
- mcard
  - [Mcard](Mcard): 5 types, 22 functions
- mem
  - [Mem](Mem): 0 types, 13 functions
  - [Memdb](Memdb): 0 types, 5 functions
- menu
  - [Debugmenu](Debugmenu): 4 types, 55 functions
  - [Ingame](Ingame): 17 types, 8 functions
  - [Menu](Menu): 4 types, 17 functions
- move
  - [Move](Move): 6 types, 11 functions
- ob
  - [Ob](Ob): 19 types, 7 functions
- pad
  - [Pad](Pad): 11 types, 61 functions
- player
  - [Player](Player): 47 types, 19 functions
- prop
  - [Car](Car): 12 types, 8 functions
  - [Prop](Prop): 76 types, 86 functions
  - [Special](Special): 15 types, 58 functions
- propsetup
  - [Propsetup](Propsetup): 4 types, 8 functions
- sound
  - [Music](Music): 1 type, 15 functions
  - [Sound](Sound): 9 types, 28 functions
  - [Soundtool](Soundtool): 13 types, 17 functions
  - [Streamrpc](Streamrpc): 1 type, 2 functions
- text
  - [Text](Text): 7 types, 11 functions
- timer
  - [Timers](Timers): 2 types, 6 functions
- util
  - [Assert](Assert): 0 types, 1 function
  - [Crc](Crc): 0 types, 2 functions
  - [Matrix](Matrix): 1 type, 29 functions
  - [Misc](Misc): 1 type, 3 functions
  - [Profile](Profile): 1 type, 15 functions
  - [Quaternion](Quaternion): 0 types, 11 functions
  - [Rnd](Rnd): 0 types, 3 functions
  - [Rtc](Rtc): 0 types, 8 functions
  - [Sceecd](Sceecd): 1 type, 5 functions
  - [Screendump](Screendump): 0 types, 4 functions
  - [Timer](Timer): 0 types, 7 functions
  - [Trig](Trig): 0 types, 1 function
- view
  - [View](View): 1 type, 1 function
- window
  - [Window](Window): 2 types, 9 functions
<!-- cakeunbake:modules:end -->
