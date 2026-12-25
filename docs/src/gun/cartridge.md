<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bullet.md) | [Up](../../Home.md) | [Next](gun.md)

# cartridge

Source: `src/gun/cartridge.c`

## Data

None.

## Functions

### cartridgesRestart

```c
void cartridgesRestart(void);
```

Empties the shell casing ring for a fresh level.

Behavior:

- Zeroes the whole of `cartridge_groups`, which resets the count, the oldest index and all 10 slots.

Note: It does not delete the props of live casings. Call `cartridgesEnd` first when those props still exist.

### cartridgesReset

```c
void cartridgesReset(void);
```

Module reset entry for shell casings.

Behavior:

- Calls `cartridgesRestart` and does nothing else.

### cartridgesEnd

```c
void cartridgesEnd(void);
```

Pointer hazard: The ring count and oldest index are left unchanged, so `cartridgesRestart` MUST run before the next `cartridgesTick`, which would otherwise read a null prop.

Releases the props owned by shell casings at teardown.

Behavior:

- Calls `propDelete` on the prop of each of the 10 slots that has one and clears that pointer.

### addCartridge

```c
void addCartridge(int player, int remote, int type, CaseHand *hand, CaseModelState *view, CaseGun *gun, CaseChr *chr);
```

Original bug: With `remote` 0 and `player` above 3, or `remote` nonzero and `player` equal to 4, the draw flags of the slot keep their previous value.

Pointer hazard: `currentplayer` MUST be set and `updateframesf` MUST be nonzero, because the shooter velocity divides by it. The result of `propNew` is not checked.

Ejects a spent shell casing for one shot, launched along the barrel with random scatter plus the shooter's own motion.

Behavior:

- Spawns a casing prop with `propNew` in the current player's room and stores it in the 10 slot ring. A full ring first deletes the oldest casing. It builds the casing matrix from the source rotation and the current player's matrix, sets velocity, spin, floor height (the shooter's Y) and age 0, moves the prop one step, then sets the draw flags of the slot by `player` and `remote`.

Parameters:

- `player`: player index that selects the viewport draw flags. 0 to 3 name a player. Other values are described in the notes.
- `remote`: 0 takes the muzzle points and rotation from the first person view. Nonzero takes them from the hand and the character prop.
- `type`: prop model of the casing, one of 218 to 221. Any other value spawns nothing.
- `hand`: hand data. Its `type` is always read for a local shot and its barrel points `caseA` and `caseB` are used when `remote` is nonzero.
- `view`: first person view data with barrel points and model. Read only when `remote` is 0.
- `gun`: gun data that gives the base scatter and the scale from barrel vector to velocity.
- `chr`: shooting character. Its prop gives the floor height and the motion since last frame.

Note: A local shot from gun 23 subtracts 0.03 from the X scatter.
Note: The empty asm in the local shot branch keeps the matrix translation stores ahead of the barrel point loads, as in the original code.

### cartridgesTick

```c
void cartridgesTick(void);
```

Advances every live shell casing by one frame of falling, bouncing and spinning.

Behavior:

- For each casing from the oldest: hides it when its prop has no room, and at age 100 or more removes the oldest slot and deletes its prop. A new casing only starts its animation and takes the slot draw flags. Otherwise it integrates velocity, spin and gravity, damps horizontal speed by 0.97 per elapsed frame and bounces off the floor height, stopping once the bounce is slower than 0.01. It then rebuilds the model matrix and moves the prop to the current player's room.

Note: Age counts `updateframesi`. The EU build uses stronger gravity and spins casings 1.2 times faster.
Note: The obj pin and the two empty asm statements keep a second register for the prop and reload its Y position after the damping loop, as in the original code.

---

## Related

- Uses: [cartridge_layout](../../include/cartridge_layout.md)
- Used By: none
- Related Blobs: none
