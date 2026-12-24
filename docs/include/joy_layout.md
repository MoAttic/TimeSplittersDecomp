<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ingame_layout.md) | [Up](../Home.md) | [Next](libc_stdlib.md)

# joy_layout

Source: `include/joy_layout.h`

## Data

### struct Controller

```c
struct Controller
```

Pointer hazard: dma is the buffer handed to scePadPortOpen, so the array MUST stay at its aligned static address while the port is open.

State of one pad slot: port and slot, connection state machine, buttons with their edges, stick bytes, dead zone and rumble bytes.

Behavior:

- Entries of the static controllers array, opened at start up and polled by joyTick through controllerTick (first eight entries). Button and axis readers reach them through playercontrollers; replay playback overwrites the inputs.

Invariants:

- When state is not 99, buttons read as released and the sticks as 128.

## Functions

None.

---

## Related

- Uses: none
- Used By: [joy](../src/joy/joy.md)
- Related Blobs: none
