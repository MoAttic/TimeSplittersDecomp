<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../player/player.md) | [Up](../../Home.md) | [Next](prop.md)

# car

Source: `src/prop/car.c`

## Data

None.

## Functions

### pathPosUpdateAbs

```c
void pathPosUpdateAbs(CarObject *p, float dist);
```

Pointer hazard: A node type above 3 loops forever while distance remains.

Advances a vehicle along its absolute path.

Behavior:

- Consumes dist node by node, moving p->pos, the yaw and the current node. A stop node discards the remaining distance.

Parameters:

- `p`: Vehicle prop to move.
- `dist`: Distance in world units; nothing happens when it is not positive.

### pathPosUpdateRel

```c
void pathPosUpdateRel(CarObject *p, float dist);
```

Original bug: The decreasing-heading arc wraps the body yaw instead of the path heading it just lowered.

Advances a vehicle along its relative path.

Behavior:

- Consumes dist on the current node and blends speed and body angles towards that node's targets by the fraction covered. A finished node is passed to updateData.

Parameters:

- `p`: Vehicle prop to move.
- `dist`: Distance in world units; nothing happens when it is not positive.

### updateData

```c
void updateData(CarObject *p);
```

Pointer hazard: Control nodes that form a cycle without a leg or wait never return.

Enters the current path node of a vehicle.

Behavior:

- Saves the position as the leg origin, runs control nodes (restart, jump, set pose, event) until a leg or wait is reached, and stores the arc centre for an arc node.

Parameters:

- `p`: Vehicle prop whose path data is updated.

### carPropNew

```c
CarObject *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6);
```

Pointer hazard: The propNew result is not checked for null.

Creates a vehicle prop and starts it on its path.

Behavior:

- Creates the prop at the first node, fills its levelcars slot, picks the nearest pad and installs the taxi or helicopter damage handler.

Parameters:

- `param0`: Prop number passed to propNew.
- `param1`: Path mode: 0 for absolute nodes, else relative.
- `param2`: Path node array; words 1 to 3 of the first node are the start position.
- `param3`: Stored in CarData.pathDir.
- `param4`: Address of the first trail pair of vehicle id 310.
- `param5`: Address of the second trail pair of vehicle id 310.
- `param6`: Stored in CarData.lastTick.

Returns: The new vehicle prop.

### carPropTick

```c
void carPropTick(CarObject *p);
```

Pointer hazard: The id 310 trailer divides by point distances without testing for zero.

Runs one frame of a vehicle.

Behavior:

- Advances the path, decays the hit turn, poses the model matrices by vehicle id and updates the nearest pad.

Parameters:

- `p`: Vehicle prop to update.

### vehicleDamage

```c
static __inline__ void vehicleDamage(CarObject *p, const float direction[3], float damage, float pi, float turnScale);
```

Pointer hazard: A zero direction divides by zero.

Turns a vehicle away from a hit.

Behavior:

- Compares the hit direction with the body forward vector and adds damage times a factor between -1 and 1 times turnScale to the hit turn.

Parameters:

- `p`: Vehicle prop that was hit.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.
- `pi`: Pi value of the calling handler; each handler keeps its own constant.
- `turnScale`: Turn added per unit of damage.

Note: The asm statement and the $4 pin hold the original code generation: they keep the address of the forward vector in a saved register and clear turn after the three angles.

### taxiDamage

```c
void taxiDamage(CarObject *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

Handles damage to a taxi.

Behavior:

- Calls vehicleDamage with a turn scale of 13.

Parameters:

- `p`: Taxi prop that was hit.
- `source`: Ignored.
- `hit`: Ignored.
- `effect`: Ignored.
- `flags`: Ignored.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.

### copterDamage

```c
void copterDamage(CarObject *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

Handles damage to a helicopter.

Behavior:

- Calls vehicleDamage with a turn scale of 20.

Parameters:

- `p`: Helicopter prop that was hit.
- `source`: Ignored.
- `hit`: Ignored.
- `effect`: Ignored.
- `flags`: Ignored.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.

---

## Related

- Uses: [car_layout](../../include/car_layout.md), [challenge_layout](../../include/challenge_layout.md), [chr_layout](../../include/chr_layout.md), [include/game](../../include/game.md), [ob_layout](../../include/ob_layout.md), [player_layout](../../include/player_layout.md)
- Used By: none
- Related Blobs: none
