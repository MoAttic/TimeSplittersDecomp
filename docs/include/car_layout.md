<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cam_layout.md) | [Up](../Home.md) | [Next](cartridge_layout.md)

# car_layout

Source: `include/car_layout.h`

## Data

### struct CarNode

```c
struct CarNode
```

Pointer hazard: pathPosUpdateAbs handles only types 0 to 3 and loops forever on any other type while distance remains. An absolute path MUST NOT let it reach another type.

One 44-byte node of a vehicle path: a leg, a wait or a control command, with parameters that depend on the type.

Behavior:

- Level setup data that the car only reads, walked as an array. The path followers consume the leg and wait nodes; updateData consumes the control nodes and computes the arc centre for arc nodes.

### struct CarPair

```c
struct CarPair
```

Pointer hazard: The tick divides by the distance from each point to its leader without testing for zero.

Two points trailing behind the articulated vehicle (id 310), used to pull its trailer.

Behavior:

- The vehicle holds two of these, supplied by its setup arguments. Each tick copies the first into the second as the previous positions, then drags the first's points after the vehicle at distances taken from the model's part pivots.

### struct CarData

```c
struct CarData
```

Original bug: In the decreasing-heading arc of pathPosUpdateRel, the negative wrap tests and adjusts the body yaw instead of the path heading, which was just decreased; the yaw is then recomputed.

Pointer hazard: propNew takes the next slot without a bounds check and levelcars holds 5 slots, so a level MUST NOT create more than 5 vehicles.

Per-vehicle driving state of a car prop, as seen by the path followers, the car tick and the hit handler.

Behavior:

- One 112-byte slot of levelcars, which propNew hands to each type 256 prop through its type data pointer. The slots are allocated at level load and zeroed on restart; the prop does not free its slot. carPropNew fills it and the car tick updates it. The nodes are level setup data and the trail pairs are not owned by the slot.

### struct VehicleVector

```c
struct VehicleVector
```

Three-component float vector for the vehicle hit response.

Behavior:

- vehicleDamage copies the constant vehicleForward into one, rotates it by the body matrix and compares it with the hit direction.

## Functions

None.

---

## Related

- Uses: [prop_layout](prop_layout.md)
- Used By: [src/chr/chr](../src/chr/chr.md), [src/enemy/enemy](../src/enemy/enemy.md), [car](../src/prop/car.md)
- Related Blobs: none
