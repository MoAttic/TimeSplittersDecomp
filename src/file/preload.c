#include "../../include/preload.h" /* TimeSplitters (USA) v2.00, file/preload.c. */
#include "../../include/em.h"
#include "../../include/mm_files.h"
#include "../../include/ob.h"






/**
 * One texture load queued for the second preload pass.
 * @behavior preloadPass2Insert links the entries in ascending texture number order.
 */
typedef struct PreloadPass2 {
	/** Texture number. */
	int texnum;
	/** Address of the texture option bytes passed to emLoadTextureNum. */
	int param1;
	/** Address of an int that receives the texture slot, or 0. */
	int param2;
	/** Next entry, or null. */
	struct PreloadPass2 *next;
} PreloadPass2;

#include "../../include/file.h"




int numpreload __attribute__((section(".sdata"))) = 0;
int numpreloadpass2 __attribute__((section(".sbss")));
Preload *preloadhead __attribute__((section(".sbss")));
PreloadPass2 *preloadpass2head __attribute__((section(".sbss")));
Preload preload[500] __attribute__((section(".bss")));
PreloadPass2 preloadpass2[1000] __attribute__((section(".bss")));

Preload *preloadGetFile(void *name);
Preload *preloadGetOb(void *name);
Preload *preloadGetTexName(void *name);
Preload *preloadGetTexNum(int num);

/**
 * Empties the preload queues.
 * @behavior Clears type, name, arg and loaded of all 500 entries, and resets both counts and list
 *   heads.
 */
void preloadReset(void)
{
	int i;
	for (i = 0; i < 500; i++) {
		preload[i].type = 0;
		preload[i].name = 0;
		preload[i].arg = 0;
		preload[i].loaded.size = 0;
	}
	numpreload = 0;
	numpreloadpass2 = 0;
	preloadhead = 0;
	preloadpass2head = 0;
}


/**
 * The head of a preload entry with its link held as an integer.
 * @behavior preloadInsert casts Preload entries to this while sorting them.
 */
typedef struct PreloadX {
	/** Kind of load, as in Preload. */
	int type;
	/** Address of the next entry, or 0. */
	int next;
	/** Disc sector used as the sort key. */
	int sector;
} PreloadX;
/**
 * Links an entry into the preload list in ascending disc sector order.
 * @behavior Updates preloadhead and the next links. An entry goes before others of the same sector.
 * @param e Entry to insert. Its next field MUST be null, which is kept when it starts the list.
 */
void preloadInsert(Preload *e)
{
	PreloadX *entry = (PreloadX *)e;
	PreloadX *prev;
	PreloadX *next;
	int inserted = 0;

	if (!preloadhead) {
		preloadhead = e;
		return;
	}
	if (entry->sector <= ((PreloadX *)preloadhead)->sector) {
		entry->next = (int)preloadhead;
		preloadhead = e;
		return;
	}
	prev = (PreloadX *)preloadhead;
	next = (PreloadX *)prev->next;
	while (next && !inserted) {
		if (entry->sector <= next->sector) {
			entry->next = (int)next;
			inserted = 1;
			prev->next = (int)entry;
		} else {
			prev = next;
			next = (PreloadX *)prev->next;
		}
	}
	if (!inserted) {
		entry->next = 0;
		prev->next = (int)entry;
	}
}


/**
 * Queues a file load.
 * @behavior Takes the next preload slot and links it with preloadInsert. Does nothing when the name
 *   is already queued as a file.
 * @param name File name. The pointer is kept, so it MUST stay valid until preloadExec.
 * @param arg Destination buffer, or null to allocate one in the level pool.
 * @bug Does not set the sector, so the entry is ordered by whatever the slot held before.
 * @hazard The 500 slot limit is not checked.
 */
void preloadAddFile(void *name, void *arg)
{
	Preload *p;
	if (preloadGetFile(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->name = name;
	p->arg = arg;
	p->type = 0;
	p->next = 0;
	preloadInsert(p);
}

/**
 * Queues an object file load.
 * @behavior Takes the next preload slot, records the disc sector of the file and links it in order.
 *   Does nothing when the name is already queued as an object.
 * @param name Object file name. MUST stay valid until preloadExec.
 * @param arg Destination buffer, or null to allocate one in the level pool.
 * @hazard The 500 slot limit is not checked.
 */
void preloadAddOb(void *name, void *arg)
{
	Preload *p;
	if (preloadGetOb(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->type = 1;
	p->sector = fileGetSector(name);
	p->name = name;
	p->arg = arg;
	p->next = 0;
	preloadInsert(p);
}

/**
 * Queues a texture load by file name.
 * @behavior Takes the next preload slot, records the disc sector of the file and links it in order.
 *   Does nothing when the name is already queued as a named texture.
 * @param name Texture file name. MUST stay valid while the queue is searched.
 * @param arg Texture option data passed to emLoadTextureName, or null.
 * @hazard The 500 slot limit is not checked.
 */
void preloadAddTexName(void *name, void *arg)
{
	Preload *p;
	if (preloadGetTexName(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->type = 2;
	p->sector = fileGetSector(name);
	p->name = name;
	p->arg = arg;
	p->next = 0;
	preloadInsert(p);
}

/**
 * Queues a texture load by number.
 * @behavior Takes the next preload slot with sector 0 and links it in order. Does nothing when the
 *   number is already queued.
 * @param num Texture number.
 * @param arg Texture option bytes passed to emLoadTextureNum, which reads them when the texture is
 *   not yet loaded.
 * @hazard The 500 slot limit is not checked.
 */
void preloadAddTexNum(int num, void *arg)
{
	Preload *p;
	if (preloadGetTexNum(num)) {
		return;
	}
	p = &preload[numpreload++];
	p->name = (void *)num;
	p->arg = arg;
	p->type = 3;
	p->sector = 0;
	p->next = 0;
	preloadInsert(p);
}

/**
 * Finds a queued file load by name.
 * @behavior Searches the used preload slots. Has no side effects.
 * @param name File name.
 * @return The entry, or null.
 */
Preload *preloadGetFile(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 0 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

/**
 * Finds a queued object load by name.
 * @behavior Searches the used preload slots. Has no side effects.
 * @param name Object file name.
 * @return The entry, or null.
 */
Preload *preloadGetOb(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 1 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

/**
 * Finds a queued texture load by name.
 * @behavior Searches the used preload slots. Has no side effects.
 * @param name Texture file name.
 * @return The entry, or null. After preloadExec its loaded field holds the texture slot.
 */
Preload *preloadGetTexName(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 2 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

/**
 * Finds a queued texture load by number.
 * @behavior Searches the used preload slots. Has no side effects.
 * @param num Texture number.
 * @return The entry, or null.
 */
Preload *preloadGetTexNum(int num)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 3 && (int)p->name == num) {
			return p;
		}
	}
	return 0;
}

/**
 * Runs every queued load in sector order.
 * @behavior Loads files and objects into their arg buffer, or allocates one in the level pool and
 *   stores it in arg. Objects then call obPreloadTextures, which feeds the second pass. Textures
 *   load through emLoadTextureName or emLoadTextureNum. Each result goes to the loaded field.
 * @hazard A caller supplied buffer is passed as 32 MiB large, so a compressed file would be staged
 *   near dst plus 32 MiB.
 */
void preloadExec(void)
{
	Preload *entry;

	for (entry = preloadhead; entry; entry = entry->next) {
		switch (entry->type) {
		case 0:
			if (entry->arg) {
				entry->loaded.size = fileLoadTo(entry->name, entry->arg, 0x02000000);
			} else {
				entry->arg = fileLoad(entry->name, 1, &entry->loaded.size);
			}
			break;
		case 1:
			if (entry->arg) {
				entry->loaded.size = fileLoadTo(entry->name, entry->arg, 0x02000000);
			} else {
				entry->arg = fileLoad(entry->name, 1, &entry->loaded.size);
			}
			obPreloadTextures((int)entry->name);
			break;
		case 2:
			emLoadTextureName(entry->name, entry->arg, &entry->loaded.texture);
			break;
		case 3:
			emLoadTextureNum((int)entry->name, entry->arg, &entry->loaded.texture);
			break;
		}
	}
}

/**
 * Links a second pass entry into its list in ascending texture number order.
 * @behavior Updates preloadpass2head and the next links. An entry goes before others of the same
 *   number.
 * @param entry Entry to insert. Its next field MUST be null.
 */
void preloadPass2Insert(PreloadPass2 *entry)
{
	PreloadPass2 *head = preloadpass2head;
	PreloadPass2 *prev;
	PreloadPass2 *next;
	int inserted = 0;

	if (!head) {
		preloadpass2head = entry;
		return;
	}
	if (entry->texnum <= head->texnum) {
		entry->next = head;
		preloadpass2head = entry;
		return;
	}
	prev = head;
	next = prev->next;
	while (next && !inserted) {
		if (entry->texnum <= next->texnum) {
			entry->next = next;
			inserted = 1;
			prev->next = entry;
			continue;
		}
		prev = next;
		next = prev->next;
	}
	if (!inserted) {
		entry->next = 0;
		prev->next = entry;
	}
}

/**
 * Queues a second pass texture load.
 * @behavior Fills the next preloadpass2 slot and links it with preloadPass2Insert. Does not check
 *   for duplicates.
 * @param texnum Texture number.
 * @param param1 Address of the texture option bytes passed to emLoadTextureNum.
 * @param param2 Address of an int that receives the texture slot, or 0.
 * @hazard The 1000 slot limit is not checked.
 */
void preloadPass2AddTexNum(int texnum, int param1, int param2)
{
	int n = numpreloadpass2;
	PreloadPass2 *p = &preloadpass2[n];
	numpreloadpass2 = n + 1;
	p->texnum = texnum;
	p->param1 = param1;
	p->param2 = param2;
	p->next = 0;
	preloadPass2Insert(p);
}

/**
 * Runs every queued second pass texture load.
 * @behavior Calls emLoadTextureNum for each entry in list order. The list is left in place.
 */
void preloadPass2Exec(void)
{
	PreloadPass2 *p = preloadpass2head;
	while (p) {
		emLoadTextureNum(p->texnum, (unsigned char *)p->param1, (int *)p->param2);
		p = p->next;
	}
}
