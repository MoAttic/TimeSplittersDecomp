<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cam_layout.md) | [Up](../Home.md) | [Next](cartridge_layout.md)

# car_layout

Source: `include/car_layout.h`

## Data

### struct CarData

```c
struct CarData
```

Pointer hazard: propNew takes the next slot without a bounds check and levelcars holds 5 slots, so a level MUST NOT create more than 5 vehicles.

Per-vehicle driving state of a car prop, as seen by the path followers and the hit handler.

Behavior:

- One 112-byte slot of levelcars, which propNew hands to each type 256 prop through its door pointer. The slots are allocated at level load and zeroed on restart; the prop does not free its slot. carPropNew fills it and the car tick updates it. CarPathData and CarTickData are other views of the same bytes.

### struct CarModel

```c
struct CarModel
```

Header of a vehicle's loaded model, giving the sizes of its part table and matrix array.

Behavior:

- Belongs to the object model loaded for the prop; car code only reads it. An array of n CarPart records lies immediately before this header in memory.

### struct CarObInst

```c
struct CarObInst
```

Car code's view of a vehicle's object instance: its model, per-part matrices and part visibility mask.

Behavior:

- Created by obInstNew through propNew. The car tick rewrites the matrices every frame to pose the body, wheels, trailer and rotors.

### struct CarObject

```c
struct CarObject
```

Car code's overlay of a vehicle Prop.

Behavior:

- Created by propNew from carPropNew and ticked by carPropTick. Several member names do not match the Prop member at the same offset; the field lines give the real meaning.

### struct PathNode

```c
struct PathNode
```

Pointer hazard: pathPosUpdateAbs handles only types 0 to 3 and loops forever on any other type while distance remains. An absolute path MUST NOT let it reach another type.

One 44-byte node of an absolute vehicle path: a straight leg, a left or right arc, or a stop.

Behavior:

- Level setup data that the car only reads, walked as an array by pathPosUpdateAbs. updateData reads the same records as CarNode.

### struct PathRelNode

```c
struct PathRelNode
```

One 44-byte node of a relative vehicle path, giving a leg and the speed and attitude to blend towards along it.

Behavior:

- Level setup data that the car only reads, walked as an array by pathPosUpdateRel. Positions are relative to CarPathData.last, the point saved when the node was entered. updateData reads the same records as CarNode.

### struct CarNode

```c
struct CarNode
```

Generic view of a 44-byte path node as read by updateData, where the meaning of each parameter depends on the type.

Behavior:

- Aliases the PathNode and PathRelNode records in level setup data; read only. updateData consumes the control nodes and computes the arc centre for arc nodes.

### struct CarPathData

```c
struct CarPathData
```

Original bug: In the decreasing-heading arc of pathPosUpdateRel, the negative wrap tests and adjusts the body yaw (0x38) instead of the path heading f48, which was just decreased; the yaw is then recomputed.

Path-following view of a vehicle's levelcars slot.

Behavior:

- updateData casts CarObject.cardata to this each time it enters a node. It overlays CarData and CarTickData; the node pointers refer to level setup data that is not owned here.

### struct CarPair

```c
struct CarPair
```

Pointer hazard: The tick divides by the distance from each point to its leader without testing for zero.

Two points trailing behind the articulated vehicle (id 310), used to pull its trailer.

Behavior:

- The vehicle holds two of these, supplied by its setup arguments. Each tick copies the first into the second as the previous positions, then drags the first's points after the vehicle at distances taken from the model's part pivots.

### struct CarTickData

```c
struct CarTickData
```

Per-frame animation view of a vehicle's levelcars slot, used by carPropTick.

Behavior:

- Overlays CarData and CarPathData on CarObject.cardata. The pointed-to CarPair records are not owned by the slot.

### struct CarPart

```c
struct CarPart
```

One 80-byte record of the part table stored just before a vehicle model header.

Behavior:

- Part of the loaded model; the car tick reads only the pivot data, to rotate wheels and rotors about their own centres.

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

- Uses: none
- Used By: [car](../src/prop/car.md)
- Related Blobs: none
