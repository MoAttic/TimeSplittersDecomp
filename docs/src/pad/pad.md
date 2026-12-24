<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../ob/ob.md) | [Up](../../Home.md) | [Next](../player/player.md)

# pad

Source: `src/pad/pad.c`

## Data

### struct Pad

```c
struct Pad
```

A navigation point placed in a level.

Behavior:

- One record of the levelpads table, as loaded from a pad file or built from map tiles.

### struct Link

```c
struct Link
```

A connection between two pads.

Behavior:

- One record of the levellinks table, read by both route searches.

Invariants:

- from and to index levelpads.

### struct Route

```c
struct Route
```

One node of the A* route searches.

Behavior:

- Nodes sit on an open, closed or free list; hr_routes and r_routes hold the two pools.

### struct Hall

```c
struct Hall
```

Pointer hazard: indices is declared with one element but holds pads + external + internal entries.

The links belonging to one hall.

Behavior:

- halls[n] points at one variable length record used to expand a route node.

### struct TileLink

```c
struct TileLink
```

A link record as stored in a map tile.

Behavior:

- padAddTilePads reads these after the tile pad records.

## Functions

### padFileInName

```c
char *padFileInName(void);
```

Names the pad file that the current level loads.

Behavior:

- Writes `host0:pad/data/level<n>.raw` to padfileinname; level 27 with game type 1, 2, 3, 5 or 6 uses the `_reduced` file instead.

Returns: padfileinname, overwritten by the next call

### padFileOutName

```c
char *padFileOutName(void);
```

Names the text pad file that the pad editor saves.

Behavior:

- Writes `host0:pad/data/level<n>.dsm` to padfileoutname.

Returns: padfileoutname, overwritten by the next call

### padMake

```c
void padMake(void);
```

Empty module creation hook of the pad system.

Behavior:

- Does nothing and has no side effects.

### padPreload

```c
void padPreload(void);
```

Allocates the pad and link tables for a new level.

Behavior:

- Allocates and zeroes room for 2400 pads, 4400 links and an extra pad-sized area. On level 100 it zeroes all counts; on other levels it queues the pad file for preload.

### padRestart

```c
void padRestart(void);
```

Clears the per-pad restart flag.

Behavior:

- Clears flag 0x10000 on every pad below numpads.

### padReset

```c
void padReset(void);
```

Pointer hazard: More than 2400 pads or 4400 links calls exit(-1), after the tables have already been filled.

Loads the level's pad graph and builds the per-hall tables used by routing.

Behavior:

- Loads the pad file (level 100 links its tile pads instead), checks the links, allocates halls with each hall's pads, external links and internal links, then sets pad rooms and clears restart flags.

Note: Stops early when there are no pads. Only links enabled at this time enter the hall tables.

### padEnd

```c
void padEnd(void);
```

Forgets the pad and link tables when the level ends.

Behavior:

- Nulls levelpads and levellinks unless the level is restarting; no memory is freed here.

### padOnePadLabelGfx

```c
void padOnePadLabelGfx(void);
```

Empty retail stub for drawing one pad label.

Behavior:

- Does nothing and has no side effects.

### padOnePadLabelExtrefGfx

```c
void padOnePadLabelExtrefGfx(void);
```

Empty retail stub for drawing a pad's external reference label.

Behavior:

- Does nothing and has no side effects.

### padPadExtrefGfx

```c
void padPadExtrefGfx(void);
```

Empty retail stub for drawing pad external references.

Behavior:

- Does nothing and has no side effects.

### padOnePadGfx

```c
void padOnePadGfx(void);
```

Empty retail stub for drawing one pad.

Behavior:

- Does nothing and has no side effects.

### padDrawLineGfx

```c
void padDrawLineGfx(void);
```

Empty retail stub for drawing a pad editor line.

Behavior:

- Does nothing and has no side effects.

### padOneLinkGfx

```c
void padOneLinkGfx(void);
```

Empty retail stub for drawing one pad link.

Behavior:

- Does nothing and has no side effects.

### printpadinfo

```c
void printpadinfo(Pad *p);
```

Empty retail stub for printing a pad's details.

Behavior:

- Does nothing and has no side effects.

Parameters:

- `p`: pad that would be printed; ignored

### generatepad

```c
void generatepad(Pad *p);
```

Initialises a pad from where the current player stands and faces.

Behavior:

- Sets external reference -1, flags 1, hall curhall, the player's position and the yaw of the player's direction in degrees, 0 when looking straight up or down. The room is not set.

Parameters:

- `p`: pad to overwrite

Note: The position is the three words from the record's sway[1] and the direction the three from sway[4].

### createpad

```c
void createpad(void);
```

Pointer hazard: The 2400 pad capacity is not checked.

Appends a new editor pad at the current player.

Behavior:

- Fills the next slot with generatepad, numbers it one above the previous pad (1001 for the first) and counts it as active.

### deletelink

```c
void deletelink(Link *l);
```

Disables a link and removes it from the link totals.

Behavior:

- Clears the enabled flag and decrements the internal or between-hall count. The hall tables are not rebuilt.

Parameters:

- `l`: enabled link; a disabled one is counted out twice

### deletepad

```c
void deletepad(Pad *p);
```

Disables a pad together with all of its links.

Behavior:

- Deletes every enabled link that starts or ends at the pad, clears the pad's in-use flag and decrements numactivepads.

Parameters:

- `p`: pad in levelpads that is in use

### newlink

```c
Link *newlink(void);
```

Pointer hazard: The 4400 link capacity is not checked.

Obtains a link slot for a new link.

Behavior:

- Reuses the first slot whose flags are all zero, otherwise grows numlinks by one.

Returns: the slot, not yet initialised

### findlink

```c
Link *findlink(Pad *p1, Pad *p2);
```

Looks for an enabled link joining two pads in either direction.

Behavior:

- Scans all links and ignores the one-way flag.

Parameters:

- `p1`: first pad in levelpads
- `p2`: second pad in levelpads

Returns: the link, or null when the pads are not linked

### padGetLinkNum

```c
int padGetLinkNum(int extref1, int extref2);
```

Original bug: A missing link is indistinguishable from link 0.

Finds the link index joining two pads given by external reference.

Behavior:

- Converts both references to pad indexes and returns the first link between them, enabled or not, in either direction.

Parameters:

- `extref1`: external reference of one pad
- `extref2`: external reference of the other pad

Returns: the link index, or 0 when none matches

### findpadslinked2pad

```c
int findpadslinked2pad(int pad, int *out, int max);
```

Lists the pads reachable from a pad over one enabled link.

Behavior:

- Writes the far end of each enabled link, following one-way links only from their start.

Parameters:

- `pad`: pad index
- `out`: receives pad indexes; MUST hold `max` entries
- `max`: output capacity; MUST be positive

Returns: the number of indexes written

### padvalid

```c
int padvalid(Pad *p);
```

Tells whether a pad can take part in an editor link.

Behavior:

- Reads the pad only.

Parameters:

- `p`: pad, or null

Returns: 1 when non-null, in use and with an external reference other than -1, else 0

### createlink

```c
void createlink(Pad *p1, Pad *p2);
```

Adds an editor link when two distinct valid pads are not yet linked.

Behavior:

- Takes a link slot, sets flags from linkmode (1 one-way, 2 adds flag 4) and counts it as internal or between halls. The cost is not set.

Parameters:

- `p1`: first pad, used for the validity tests
- `p2`: second pad, used for the validity tests

Note: The link stores lastpadnum and curpadnum, so callers MUST pass those pads.

### counthallpads

```c
int counthallpads(int hall);
```

Counts the pads in use in a hall.

Behavior:

- Scans all pads.

Parameters:

- `hall`: hall number

Returns: the number of pads of that hall with the in-use flag

### padFlagsToString

```c
char *padFlagsToString(int flags, int n, char *buf);
```

Formats flag bits as a string of ones and zeroes.

Behavior:

- Writes bit n-1 first and bit 0 last.

Parameters:

- `flags`: flag word
- `n`: number of low bits to write
- `buf`: receives the text; MUST hold n+1 bytes

Returns: buf

Note: With `n` of 0 or less nothing is written, not even a terminator.

### padTogglePadFlag

```c
void padTogglePadFlag(Pad *p, int flag);
```

Toggles flag bits of a pad.

Behavior:

- Clears the whole mask when any of its bits is set, else sets all of them.

Parameters:

- `p`: pad to change
- `flag`: bit mask

### padInfoGfx

```c
void padInfoGfx(Pad *p);
```

Draws a text panel describing a pad.

Behavior:

- Prints external reference, position, heading and the low 8 flag bits near the top of the window.

Parameters:

- `p`: pad to describe

### padDisplayPads

```c
void padDisplayPads(void);
```

Empty retail stub of the pad display.

Behavior:

- Does nothing and has no side effects.

### padGfx

```c
void padGfx(void);
```

Empty retail stub of pad editor drawing.

Behavior:

- Does nothing and has no side effects.

### padNumFromExtref

```c
int padNumFromExtref(int extref);
```

Converts a pad's external reference to its table index.

Behavior:

- Scans the loaded pads, including unused ones, and takes the first match.

Parameters:

- `extref`: external reference

Returns: the pad index, or -1 when none matches

### linkEnable

```c
void linkEnable(int idx);
```

Re-enables a link.

Behavior:

- Sets the enabled flag only; link totals and hall tables are not updated.

Parameters:

- `idx`: link index; not range checked

### linkDisable

```c
void linkDisable(int idx);
```

Closes a link so routing and neighbour searches skip it.

Behavior:

- Clears the enabled flag only; link totals and hall tables are not updated.

Parameters:

- `idx`: link index; not range checked

### findTwinPlugPad

```c
int findTwinPlugPad(float *pos, int flags, int hall);
```

Finds the nearest matching pad of another hall that touches a position.

Behavior:

- Considers pads outside `hall` with any of the flags, closer than 3.5 units.

Parameters:

- `pos`: position to search from
- `flags`: mask of which at least one bit must be set
- `hall`: hall to exclude

Returns: the pad index, or -1 when none is close enough

### padLinkTileSetPads

```c
void padLinkTileSetPads(void);
```

Pointer hazard: The link capacity is not checked.

Joins the plug pads of adjoining tiles in a tile-built level.

Behavior:

- For each open plug pad (flags 0x1e0 without 0x200), finds a pad of another hall with the opposite direction flag, adds an enabled two-way link and marks both pads connected with 0x200.

### padAddTilePads

```c
void padAddTilePads(int *data, float *matrix, PadTile *tile);
```

Pointer hazard: Table capacity is not checked, and a link reference missing from the tile leaves index -1.

Appends one map tile's pads and links to the level graph.

Behavior:

- Places each pad by the tile matrix and rotation, renumbers it, marks unsealed plugs with a direction flag, resolves links by the tile's references and grows the pad, link and hall totals.

Parameters:

- `data`: tile pad block: word 1 pad count, word 2 link count, then pads and links
- `matrix`: placement transform of the tile
- `tile`: placement record giving tile id, rotation (0 to 3 quarter turns) and seal mask

### padLoad

```c
void padLoad(char *name);
```

Pointer hazard: Counts from the file are copied without capacity checks.

Reads a pad file into the pad and link tables.

Behavior:

- Uses the preloaded file or loads it, copies every pad, keeps only links whose two references resolve and recounts the pads and enabled links.

Parameters:

- `name`: path of the pad file

Note: Room numbers and link costs are not filled from the file; costs are set to 0.

### padSetRoomNums

```c
void padSetRoomNums(void);
```

Assigns each pad its room and drops it onto the floor.

Behavior:

- For every pad in use, stores the room found at its position and replaces its height with the floor height plus 0.01.

### padCheckLinks

```c
void padCheckLinks(void);
```

Scans the pad links, as the remains of a debug consistency check.

Behavior:

- Counts links into a local that is discarded, so there are no side effects. Returns at once when there are exactly 4 pads.

### padSave

```c
void padSave(void);
```

Pointer hazard: The 1000000 byte allocation is not checked and writes are unbounded.

Writes the edited pad graph as a text file on the development host.

Behavior:

- Formats the pads in use and enabled links into a heap buffer, clears flag 0x10000 on every pad, backs up an existing output file and saves the new one.

Note: numactivepads is corrected if it disagrees with the pad flags.

### editTranslate

```c
void editTranslate(float *v);
```

Nudges a position with pad 0 in the editor.

Behavior:

- Acts on a new press, or continuously while button 8 is held: directions move x and z by 0.01; with button 0x400 held, up and down move y instead of x.

Parameters:

- `v`: position to adjust

### editRotate

```c
void editRotate(float *rot);
```

Turns a heading with pad 0 in the editor.

Behavior:

- On a new press, or while button 8 is held, right adds 1 degree and left subtracts 1, then wraps once into 0 to 360.

Parameters:

- `rot`: heading in degrees

### hrInitroutes

```c
void hrInitroutes(void);
```

Empties the between-hall route search.

Behavior:

- Chains all 1000 nodes into the free list and clears the open and closed lists.

### hrAddroute

```c
void hrAddroute(int parent, int pad, int dest, float g, float f);
```

Pointer hazard: Running out of the 1000 nodes is not detected.

Queues a between-hall search node in order of estimated total cost.

Behavior:

- Takes a free node, inserts it into the open list after nodes of equal or lower cost and stores the fields.

Parameters:

- `parent`: node it was reached from, or -1 for the start
- `pad`: pad reached by this node
- `dest`: link index used to reach that pad
- `g`: cost from the start
- `f`: estimated total cost

### hrFindroute

```c
int hrFindroute(int *head, int dest);
```

Finds the between-hall node that uses a given link.

Behavior:

- Walks one node list.

Parameters:

- `head`: pointer to the open or closed list head
- `dest`: link index

Returns: the node index, or -1 when absent

### hrFindroutetohall

```c
int hrFindroutetohall(int *head, int hall);
```

Checks a node list for one that has reached a hall.

Behavior:

- Walks the list in order and stops at the first node whose pad is in the hall.

Parameters:

- `head`: pointer to the list head
- `hall`: hall number

Returns: that node's link index, or -1 when none has reached the hall

### hrDeleteroute

```c
void hrDeleteroute(int *head, int r);
```

Removes a between-hall node from a list and frees it.

Behavior:

- Unlinks the node and pushes it on the free list.

Parameters:

- `head`: pointer to the head of the list holding the node
- `r`: node index; MUST be in that list

### hrCalcestcost

```c
float hrCalcestcost(int from, int to);
```

Estimates between-hall travel cost by straight line distance.

Behavior:

- Reads the two pad positions.

Parameters:

- `from`: pad index
- `to`: pad index

Returns: the distance in world units

### hrCalclinkcost

```c
float hrCalclinkcost(int *link);
```

Measures the length of a link for the between-hall search.

Behavior:

- Uses the distance between the link's end pads, not its stored cost.

Parameters:

- `link`: link record, passed as its words

Returns: the distance in world units

### hrAddnewroutes

```c
int hrAddnewroutes(int parent, int pad, float cost);
```

Expands one between-hall search node over its hall's exit links.

Behavior:

- Queues or improves a node for each usable link leaving the hall of `pad`, honouring one-way links, then looks for an open node in the destination hall.

Parameters:

- `parent`: node being expanded, or -1 at the start
- `pad`: pad reached by that node
- `cost`: cost accumulated to that pad

Returns: the link index that reaches hr_desthallnum, or -1 when not reached yet

### hrPoproute

```c
static __inline__ void hrPoproute(int *head, int r);
```

Takes the head node off a between-hall search list.

Behavior:

- Moves the list head to the node's successor. The node is not freed.

Parameters:

- `head`: pointer to the list head
- `r`: node index; MUST be the head of that list

### hrPushroute

```c
static __inline__ void hrPushroute(int *head, int r);
```

Puts a node at the front of a between-hall search list.

Behavior:

- Links the node to the old head and makes it the head. Cost order is not kept.

Parameters:

- `head`: pointer to the list head
- `r`: node index; MUST NOT be on a list

### hallrouteCalc

```c
int hallrouteCalc(int from, int to, int *out, int max);
```

Finds a chain of between-hall links towards a destination pad's hall.

Behavior:

- A* search over the links that join halls. Writes link indexes from the destination end back to the start and records the cost in lasthallroutecost.

Parameters:

- `from`: start pad index
- `to`: destination pad index; SHOULD lie in another hall than `from`
- `out`: receives link indexes, last hop first
- `max`: output capacity; SHOULD be positive

Returns: the number of links written, 0 when the open list runs out

Note: lasthallroutecost excludes the final link; for a one-link route it reads the link cost field, which padLoad does not fill.

### rInitroutes

```c
void rInitroutes(void);
```

Empties the in-hall route search.

Behavior:

- Chains all 1000 nodes into the free list and clears the open and closed lists.

### rAddroute

```c
void rAddroute(int parent, int pad, int dest, float g, float f);
```

Pointer hazard: Running out of the 1000 nodes is not detected.

Queues an in-hall search node in order of estimated total cost.

Behavior:

- Takes a free node, inserts it into the open list after nodes of equal or lower cost and stores the fields.

Parameters:

- `parent`: node it was reached from, or -1 for the start
- `pad`: pad reached by this node
- `dest`: link index used to reach that pad
- `g`: cost from the start
- `f`: estimated total cost

### rFindroute

```c
int rFindroute(int *head, int dest);
```

Finds the in-hall node that uses a given link.

Behavior:

- Walks one node list.

Parameters:

- `head`: pointer to the open or closed list head
- `dest`: link index

Returns: the node index, or -1 when absent

### rDeleteroute

```c
void rDeleteroute(int *head, int r);
```

Removes an in-hall node from a list and frees it.

Behavior:

- Unlinks the node and pushes it on the free list.

Parameters:

- `head`: pointer to the head of the list holding the node
- `r`: node index; MUST be in that list

### rCalcestcost

```c
float rCalcestcost(int from, int to);
```

Estimates in-hall travel cost by straight line distance.

Behavior:

- Reads the two pad positions.

Parameters:

- `from`: pad index
- `to`: pad index

Returns: the distance in world units

### rCalclinkcost

```c
float rCalclinkcost(int *link);
```

Measures the length of a link for the in-hall search.

Behavior:

- Uses the distance between the link's end pads, not its stored cost.

Parameters:

- `link`: link record, passed as its words

Returns: the distance in world units

### rAddnewroutes

```c
int rAddnewroutes(int parent, int pad, float cost);
```

Expands one in-hall search node over the hall's internal links.

Behavior:

- Stops at the first usable link that reaches the destination; otherwise queues or improves a node for each usable link from `pad`, honouring one-way links.

Parameters:

- `parent`: node being expanded, or -1 at the start
- `pad`: pad reached by that node
- `cost`: cost accumulated to that pad

Returns: the link index that reaches r_destpadnum, or -1 when not reached yet

### rPoproute

```c
static __inline__ void rPoproute(int *head, int r);
```

Takes the head node off an in-hall search list.

Behavior:

- Moves the list head to the node's successor. The node is not freed.

Parameters:

- `head`: pointer to the list head
- `r`: node index; MUST be the head of that list

### rPushroute

```c
static __inline__ void rPushroute(int *head, int r);
```

Puts a node at the front of an in-hall search list.

Behavior:

- Links the node to the old head and makes it the head. Cost order is not kept.

Parameters:

- `head`: pointer to the list head
- `r`: node index; MUST NOT be on a list

### routeCalc

```c
int routeCalc(int from, int to, int *out, int max);
```

Original bug: An unreachable destination is not detected: the search runs past the empty open list and indexes with -1.

Finds the chain of links between two pads of the same hall.

Behavior:

- A* search over internal links. Writes link indexes from the destination back to the start and records the cost in lastroutecost.

Parameters:

- `from`: start pad index
- `to`: destination pad index; MUST differ from `from` and be reachable within the hall
- `out`: receives link indexes, last hop first
- `max`: output capacity; SHOULD be positive

Returns: the number of links written

Note: lastroutecost excludes the final link; for a one-link route it reads the link cost field, which padLoad does not fill.

### closestpad

```c
int closestpad(float *pos, float mindist);
```

Finds the pad nearest a position, optionally skipping close ones.

Behavior:

- Scans every pad, including unused ones.

Parameters:

- `pos`: position to search from
- `mindist`: minimum distance; 0 or less accepts any

Returns: the pad index, or -1 when none qualifies

Note: A positive `mindist` is squared and raised by 0.01 before comparing.

### closestpadinlist

```c
int closestpadinlist(float *pos, int n, int *list);
```

Picks the pad of a list nearest a position.

Behavior:

- Measures each listed pad.

Parameters:

- `pos`: position to search from
- `n`: number of entries
- `list`: pad indexes

Returns: the nearest pad index, or 0 when the list is empty

---

## Related

- Uses: [include/pad](../../include/pad.md), [pad_layout](../../include/pad_layout.md), [player_layout](../../include/player_layout.md)
- Used By: none
- Related Blobs: none
