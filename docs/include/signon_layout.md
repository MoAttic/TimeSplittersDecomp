<!-- cakeunbake:generated, do not edit by hand -->

[Prev](signon.md) | [Up](../Home.md) | [Next](sound_layout.md)

# signon_layout

Source: `include/signon_layout.h`

## Data

### struct SignonGameParms

```c
struct SignonGameParms
```

Sign on code's view of the global current game parameters, used to test the game flags.

Behavior:

- curgameparms is owned by the game code and viewed by many modules; signon.c only reads the word at byte offset 80.

### struct StatsRow

```c
struct StatsRow
```

One 36 byte per level record of a stats block, as nine untyped words.

Behavior:

- statsNew zeroes every word through this view. The named meaning of the words is given by StatsLevel, which overlays the same bytes.

### struct NewStats

```c
struct NewStats
```

Layout of a whole 2804 byte stats block as statsNew clears it.

Behavior:

- An overlay on the stats array of a Signon or on multiplayer_gamestatus; it owns no memory of its own.

### struct PlayerPrefs

```c
struct PlayerPrefs
```

A player's saved control, character and game preferences.

Behavior:

- Stored inside each Signon and filled with defaults by playerprefsNew. A player's prefs pointer refers to it in place during a game, through other structs that view the same bytes.

Note: The names of the first two members do not match their use: other views treat them as the control preset and a control option flag word.

### struct Signon

```c
struct Signon
```

Pointer hazard: signonNew copies the name with strcpy, so a name MUST fit in 32 bytes including the terminator.

One player profile: name, preferences, settings word and statistics, 2936 bytes as stored in save files.

Behavior:

- signonMake allocates the main list of 144 records in signonarray. A save file holds a 16 byte header followed by 16 records, which signonAddFile copies into the main list. signonDelete closes gaps by shifting later records down.

Invariants:

- Used records are contiguous from index 0; signonCount stops at the first empty name.

### struct signonGVDisp

```c
struct signonGVDisp
```

One entry of a menu variable's choice list, mapping a value to its text.

Behavior:

- Lists are static arrays such as disp_yesno, referenced by a GameVar; the front end walks them until disp_val is 0.

### struct StatsChallenge

```c
struct StatsChallenge
```

A profile's record for one challenge: how often it was won and the best score.

Behavior:

- Part of StatsData. The game updates it after a successful challenge, and statsCombine merges the records of several players into the shared block.

### struct StatsLevel

```c
struct StatsLevel
```

A profile's record for one level: play counts, total time and best completion times.

Behavior:

- Part of StatsData. The game updates it when a level ends without cheats or demo playback, and statsCombine sums counts and takes the fastest times across players.

### struct StatsData

```c
struct StatsData
```

The leading 1616 bytes of a stats block: character, level and challenge records.

Behavior:

- An overlay on Signon stats or on multiplayer_gamestatus. statsCombine builds the shared block by merging the signed on players' records through this view and leaves the lifetime records that follow cleared.

## Functions

None.

---

## Related

- Uses: none
- Used By: [ingame_layout](ingame_layout.md), [player_layout](player_layout.md), [include/signon](signon.md), [src/game/signon](../src/game/signon.md)
- Related Blobs: none
