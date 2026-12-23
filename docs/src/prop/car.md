<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../player/player.md) | [Up](../../Home.md) | [Next](prop.md)

# car

Source: `src/prop/car.c`

## Data

### struct CarPart

```c
struct CarPart
```

No docblock yet.

### struct VehicleVector

```c
struct VehicleVector
```

No docblock yet.

## Functions

### pathPosUpdateAbs

```c
void pathPosUpdateAbs(Prop *p, float dist);
```

Advances a car along its absolute path nodes by a travel distance. Consumes the distance node by node until it is used up.

Parameters:

- `p`: Car prop whose path data is updated.
- `dist`: Distance to travel along the path.

### pathPosUpdateRel

```c
void pathPosUpdateRel(Prop *p, float dist);
```

Advances a car along its relative path nodes by a travel distance. Walks the relative node list and tracks the fraction covered on the current node.

Parameters:

- `p`: Car prop whose path data is updated.
- `dist`: Distance to travel along the path.

### updateData

```c
void updateData(Prop *p);
```

Refreshes the car path target from the current path node, including the node heading and offset. Uses fixed registers and a local mfc1 encoding so the build matches.

Parameters:

- `p`: Car prop whose path data is refreshed.

### carPropNew

```c
Prop *carPropNew(int param0, int param1, float *param2, int param3, int param4, int param5, int param6);
```

Creates a car prop at the given position and sets up its path data and starting orientation.

Parameters:

- `param0`: Prop type id.
- `param1`: Path or car selector.
- `param2`: Position array, read from index 1 for x.
- `param3`: Extra setup value.
- `param4`: Extra setup value.
- `param5`: Extra setup value.
- `param6`: Extra setup value.

Returns: The new car prop.

### carPropTick

```c
void carPropTick(Prop *p);
```

Runs one frame of car behaviour. Follows the path, applies speed and turning, and rebuilds the car matrices from the rotation angles.

Parameters:

- `p`: Car prop to update.

### vehicleDamage

```c
static __inline__ void vehicleDamage(Prop *p, const float direction[3], float damage, const float *piConstant, float turnScale);
```

Applies a hit to a vehicle. Turns the vehicle away from the hit direction in proportion to damage.

Parameters:

- `p`: Vehicle prop that was hit.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.
- `piConstant`: Pointer to the pi constant for the vehicle type.
- `turnScale`: Scale applied to the resulting turn.

### taxiDamage

```c
void taxiDamage(Prop *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

Damage handler for taxis. Forwards the hit to vehicleDamage with the taxi turn scale.

Parameters:

- `p`: Taxi prop that was hit.
- `source`: Source of the hit.
- `hit`: Hit type.
- `effect`: Effect id.
- `flags`: Hit flags.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.

### copterDamage

```c
void copterDamage(Prop *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

Damage handler for helicopters. Forwards the hit to vehicleDamage with the copter turn scale.

Parameters:

- `p`: Helicopter prop that was hit.
- `source`: Source of the hit.
- `hit`: Hit type.
- `effect`: Effect id.
- `flags`: Hit flags.
- `direction`: Direction of the hit.
- `damage`: Amount of damage dealt.

---

## Related

- Uses: [car_layout](../../include/car_layout.md)
- Used By: none
- Related Blobs: none
