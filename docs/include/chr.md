<!-- cakeunbake:generated, do not edit by hand -->

[Prev](challenge_layout.md) | [Up](../Home.md) | [Next](chr_layout.md)

# chr

Source: `include/chr.h`

## Data

### struct ChrSounds

```c
struct ChrSounds
```

Sound ids a character type speaks, reached through ChrDef.sounds.

Behavior:

- chrPreload queues the hurt and death lists up to their first zero entry. The prop damage code picks a random entry of one of them, and the front end plays acting on the character selection stage.

## Functions

None.

---

## Related

- Uses: [chr_layout](chr_layout.md)
- Used By: [anim](../src/anim/anim.md), [src/chr/chr](../src/chr/chr.md), [ob](../src/ob/ob.md)
- Related Blobs: none
