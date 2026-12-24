<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_main_layout.md) | [Up](../Home.md) | [Next](mm_menus_layout.md)

# mm_menus

Source: `include/mm_menus.h`

## Data

### struct MenuPageDef

```c
struct MenuPageDef
```

The static definition of one editor menu page, passed to frontPageSet.

Behavior:

- Read by the front end, which runs tick and draw each frame while the page is open and drawAfter over it. The definitions live in mm_menus.c and are never freed.

## Functions

None.

---

## Related

- Uses: [mm_dialogs_layout](mm_dialogs_layout.md), [mm_menus_layout](mm_menus_layout.md)
- Used By: [mm_draw](../src/mapmaker/mm_draw.md), [src/mapmaker/mm_menus](../src/mapmaker/mm_menus.md)
- Related Blobs: none
