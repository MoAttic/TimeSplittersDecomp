<!-- cakeunbake:generated, do not edit by hand -->

[Prev](makebuf_layout.md) | [Up](../Home.md) | [Next](mcseq_layout.md)

# mcard

Source: `include/mcard.h`

## Data

### struct sceMcIconSys

```c
struct sceMcIconSys
```

Contents of the icon.sys file that tells the PS2 browser how to title, light and animate a memory card save.

Behavior:

- The single instance mkdir_iconsys is rebuilt by makeIconSys and written to the save directory by the card state machine, which also compares an existing file's size against this structure.

Note: makeIconSys copies 5 bytes into Head, so the string terminator lands in Reserv1, which is already 0.

### struct CardDateTime

```c
struct CardDateTime
```

Time of a memory card directory entry, as sceMcGetDir returns it.

Behavior:

- Member type of CardDirEntry.

### struct CardDirEntry

```c
struct CardDirEntry
```

One memory card directory entry as returned by sceMcGetDir.

Behavior:

- The static getdir_table of seven entries is filled when a save directory already exists; the state machine then checks which icon files are present with the right size. Only the first result count entries are valid.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mcseq](../src/front/mcseq.md), [src/game/signon](../src/game/signon.md), [src/mcard/mcard](../src/mcard/mcard.md)
- Related Blobs: none
