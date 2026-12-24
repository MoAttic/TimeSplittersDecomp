<!-- cakeunbake:generated, do not edit by hand -->

[Prev](propsetup_layout.md) | [Up](../Home.md) | [Next](refill_layout.md)

# ps2regs

Source: `include/ps2regs.h`

## Data

### enum Ps2Address

```c
enum Ps2Address
```

Pointer hazard: Register accesses MUST be volatile and of the width the register expects. Scratchpad contents are shared by all users and do not survive another user's writes.

Physical addresses of the Emotion Engine hardware registers and scratchpad that the code accesses directly.

Behavior:

- The constants are cast to volatile pointers at each use; the scratchpad is used as fast temporary memory by clipping and object drawing code. Nothing is allocated or owned.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bg](../src/bg/bg.md), [boss](../src/boss/boss.md), [em](../src/em/em.md), [zbtest](../src/fx/zbtest.md), [ob](../src/ob/ob.md), [timer](../src/util/timer.md)
- Related Blobs: none
