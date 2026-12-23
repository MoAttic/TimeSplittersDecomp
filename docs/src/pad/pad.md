<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../ob/ob.md) | [Up](../../Home.md) | [Next](../player/player.md)

# pad

Source: `src/pad/pad.c`

## Data

### struct Pad

```c
struct Pad
```

No docblock yet.

### struct Link

```c
struct Link
```

No docblock yet.

### struct Route

```c
struct Route
```

No docblock yet.

### struct Hall

```c
struct Hall
```

No docblock yet.

### struct PiWindow

```c
struct PiWindow
```

No docblock yet.

### struct PadTile

```c
struct PadTile
```

No docblock yet.

### struct Plug

```c
struct Plug
```

No docblock yet.

### struct TileLink

```c
struct TileLink
```

No docblock yet.

## Functions

### padFileInName

```c
char *padFileInName(void);
```

Builds the name of the pad file the level loads. Some game types of level 27 use their own file.

Returns: The shared name buffer.

### padFileOutName

```c
char *padFileOutName(void);
```

Builds the name of the pad file the editor saves.

Returns: The shared name buffer.

### padMake

```c
void padMake(void);
```

Creates the pad module. Does nothing.

### padPreload

```c
void padPreload(void);
```

Allocates the level pad and link tables and clears the pad table.

### padRestart

```c
void padRestart(void);
```

Clears the visited flag of every pad.

### padReset

```c
void padReset(void);
```

Loads the pads and links of the level and builds the hall tables. Level 100 gets its tile pads set up first.

### padEnd

```c
void padEnd(void);
```

Releases the pad and link tables unless the level is only restarting.

### padOnePadLabelGfx

```c
void padOnePadLabelGfx(void);
```

Draws the label of one pad. Does nothing.

### padOnePadLabelExtrefGfx

```c
void padOnePadLabelExtrefGfx(void);
```

Draws the external reference label of one pad. Does nothing.

### padPadExtrefGfx

```c
void padPadExtrefGfx(void);
```

Draws the external reference of a pad. Does nothing.

### padOnePadGfx

```c
void padOnePadGfx(void);
```

Draws one pad. Does nothing.

### padDrawLineGfx

```c
void padDrawLineGfx(void);
```

Draws a line between pads. Does nothing.

### padOneLinkGfx

```c
void padOneLinkGfx(void);
```

Draws one link. Does nothing.

### printpadinfo

```c
void printpadinfo(Pad *p);
```

Prints the details of a pad. Does nothing.

Parameters:

- `p`: Pad to print.

### generatepad

```c
void generatepad(Pad *p);
```

Fills a pad from the position and angle of the current player.

Parameters:

- `p`: Pad to fill.

### createpad

```c
void createpad(void);
```

Adds a new pad at the current player and links it to the hall.

### deletelink

```c
void deletelink(Link *l);
```

Disables a link and updates the hall link counts.

Parameters:

- `l`: Link to delete.

### deletepad

```c
void deletepad(Pad *p);
```

Disables a pad and every link that uses it.

Parameters:

- `p`: Pad to delete.

### newlink

```c
Link *newlink(void);
```

Finds a free link slot, or adds one at the end of the table.

Returns: The link.

### findlink

```c
Link *findlink(Pad *p1, Pad *p2);
```

Looks for an active link between two pads.

Parameters:

- `p1`: First pad.
- `p2`: Second pad.

Returns: The link, or null when none exists.

### padGetLinkNum

```c
int padGetLinkNum(int extref1, int extref2);
```

Finds the link between two pads named by external reference.

Parameters:

- `extref1`: External reference of the first pad.
- `extref2`: External reference of the second pad.

Returns: The link index, or a negative value when none exists.

### findpadslinked2pad

```c
int findpadslinked2pad(int pad, int *out, int max);
```

Lists the pads that a pad is linked to.

Parameters:

- `pad`: Pad index.
- `out`: Receives the linked pad indexes.
- `max`: Size of the output list.

Returns: Number of pads written.

### padvalid

```c
int padvalid(Pad *p);
```

Tells whether a pad is in use and has an external reference.

Parameters:

- `p`: Pad to test.

Returns: Nonzero when valid.

### createlink

```c
void createlink(Pad *p1, Pad *p2);
```

Links two valid pads when they are different and not yet linked.

Parameters:

- `p1`: First pad.
- `p2`: Second pad.

### counthallpads

```c
int counthallpads(int hall);
```

Counts the pads of a hall.

Parameters:

- `hall`: Hall number.

Returns: Number of pads.

### padFlagsToString

```c
char *padFlagsToString(int flags, int n, char *buf);
```

Writes the pad flag bits as text, highest bit first.

Parameters:

- `flags`: Flag word.
- `n`: Number of bits to write.
- `buf`: Receives the text.

Returns: The buffer.

### padTogglePadFlag

```c
void padTogglePadFlag(Pad *p, int flag);
```

Flips a flag bit of a pad.

Parameters:

- `p`: Pad to change.
- `flag`: Flag mask.

### padInfoGfx

```c
void padInfoGfx(Pad *p);
```

Draws the info text of a pad on the screen.

Parameters:

- `p`: Pad to describe.

### padDisplayPads

```c
void padDisplayPads(void);
```

Draws the pads. Does nothing.

### padGfx

```c
void padGfx(void);
```

Draws the pad editor display. Does nothing.

### padNumFromExtref

```c
int padNumFromExtref(int extref);
```

Finds the pad that holds an external reference.

Parameters:

- `extref`: External reference.

Returns: The pad index, or a negative value when none matches.

### linkEnable

```c
void linkEnable(int idx);
```

Turns a link on.

Parameters:

- `idx`: Link index.

### linkDisable

```c
void linkDisable(int idx);
```

Turns a link off.

Parameters:

- `idx`: Link index.

### findTwinPlugPad

```c
int findTwinPlugPad(float *pos, int flags, int hall);
```

Finds the closest pad with matching flags inside a hall. Gives up beyond the twin plug distance limit.

Parameters:

- `pos`: Position to search from.
- `flags`: Flags the pad must hold.
- `hall`: Hall to search.

Returns: The pad index, or -1.

### padLinkTileSetPads

```c
void padLinkTileSetPads(void);
```

Links the pads of the tile set level to their neighbours.

### padAddTilePads

```c
void padAddTilePads(int *data, float *matrix, PadTile *tile);
```

Adds the pads and links of a tile at its place in the level. Moves each pad by the tile matrix.

Parameters:

- `data`: Pad data of the tile.
- `matrix`: Placement matrix of the tile.
- `tile`: Tile being added.

### padLoad

```c
void padLoad(char *name);
```

Reads a pad file and fills the pad and link tables. Skips entries that are not in use.

Parameters:

- `name`: Path of the pad file.

### padSetRoomNums

```c
void padSetRoomNums(void);
```

Works out the room number of every pad in use.

### padCheckLinks

```c
void padCheckLinks(void);
```

Checks the links of every pad. Skipped for a level with only 4 pads.

### padSave

```c
void padSave(void);
```

Writes the pads and links to the editor output file and keeps a backup.

### editTranslate

```c
void editTranslate(float *v);
```

Moves a vector from the pad buttons. A held button moves faster.

Parameters:

- `v`: Vector to change.

### editRotate

```c
void editRotate(float *rot);
```

Turns a rotation from the pad buttons.

Parameters:

- `rot`: Rotation to change.

### hr_initroutes

```c
void hr_initroutes(void);
```

Chains the hall route nodes into a free list.

### hr_addroute

```c
void hr_addroute(int parent, int pad, int dest, float g, float f);
```

Adds a hall route node to the open list, sorted by estimated cost.

Parameters:

- `parent`: Parent route node.
- `pad`: Pad of the node.
- `dest`: Destination pad.
- `g`: Cost so far.
- `f`: Estimated total cost.

### hr_findroute

```c
int hr_findroute(int *head, int dest);
```

Finds the node that leads to a destination in a route list.

Parameters:

- `head`: Head of the list.
- `dest`: Destination pad.

Returns: The node index, or a negative value when absent.

### hr_findroutetohall

```c
int hr_findroutetohall(int *head, int hall);
```

Finds the node whose pad lies in a hall.

Parameters:

- `head`: Head of the list.
- `hall`: Hall number.

Returns: The node index, or a negative value when absent.

### hr_deleteroute

```c
void hr_deleteroute(int *head, int r);
```

Removes a hall route node from a list.

Parameters:

- `head`: Head of the list.
- `r`: Node index.

### hr_calcestcost

```c
float hr_calcestcost(int from, int to);
```

Estimates the cost between two pads as the straight line distance.

Parameters:

- `from`: Start pad.
- `to`: End pad.

Returns: The estimated cost.

### hr_calclinkcost

```c
float hr_calclinkcost(int *link);
```

Gets the cost of a link as the distance between its pads.

Parameters:

- `link`: Link record.

Returns: The cost.

### hr_addnewroutes

```c
int hr_addnewroutes(int parent, int pad, float cost);
```

Opens the hall route nodes for every link of a pad.

Parameters:

- `parent`: Parent route node.
- `pad`: Pad being expanded.
- `cost`: Cost to reach the pad.

Returns: Number of nodes added.

### hallrouteCalc

```c
int hallrouteCalc(int from, int to, int *out, int max);
```

Finds a route between two pads by an A star search over the halls.

Parameters:

- `from`: Start pad.
- `to`: End pad.
- `out`: Receives the pads of the route.
- `max`: Size of the output list.

Returns: Number of pads written, or a negative value when no route exists.

### r_initroutes

```c
void r_initroutes(void);
```

Chains the route nodes into a free list.

### r_addroute

```c
void r_addroute(int parent, int pad, int dest, float g, float f);
```

Adds a route node to the open list, sorted by estimated cost.

Parameters:

- `parent`: Parent route node.
- `pad`: Pad of the node.
- `dest`: Destination pad.
- `g`: Cost so far.
- `f`: Estimated total cost.

### r_findroute

```c
int r_findroute(int *head, int dest);
```

Finds the node that leads to a destination in a route list.

Parameters:

- `head`: Head of the list.
- `dest`: Destination pad.

Returns: The node index, or a negative value when absent.

### r_deleteroute

```c
void r_deleteroute(int *head, int r);
```

Removes a route node from a list.

Parameters:

- `head`: Head of the list.
- `r`: Node index.

### r_calcestcost

```c
float r_calcestcost(int from, int to);
```

Estimates the cost between two pads as the straight line distance.

Parameters:

- `from`: Start pad.
- `to`: End pad.

Returns: The estimated cost.

### r_calclinkcost

```c
float r_calclinkcost(int *link);
```

Gets the cost of a link as the distance between its pads.

Parameters:

- `link`: Link record.

Returns: The cost.

### r_addnewroutes

```c
int r_addnewroutes(int parent, int pad, float cost);
```

Opens the route nodes for every link of a pad.

Parameters:

- `parent`: Parent route node.
- `pad`: Pad being expanded.
- `cost`: Cost to reach the pad.

Returns: Number of nodes added.

### routeCalc

```c
int routeCalc(int from, int to, int *out, int max);
```

Finds a route between two pads by an A star search over the pad links.

Parameters:

- `from`: Start pad.
- `to`: End pad.
- `out`: Receives the pads of the route.
- `max`: Size of the output list.

Returns: Number of pads written, or a negative value when no route exists.

### closestpad

```c
int closestpad(float *pos, float mindist);
```

Finds the pad nearest a position.

Parameters:

- `pos`: Position to search from.
- `mindist`: Distance the pad must be at least.

Returns: The pad index, or -1.

### closestpadinlist

```c
int closestpadinlist(float *pos, int n, int *list);
```

Finds the pad of a list that is nearest a position.

Parameters:

- `pos`: Position to search from.
- `n`: Number of pads in the list.
- `list`: Pad indexes.

Returns: The pad index.

---

## Related

- Uses: [pad_layout](../../include/pad_layout.md)
- Used By: none
- Related Blobs: none
