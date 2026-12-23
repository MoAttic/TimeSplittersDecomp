#include "../../include/preload.h" /* TimeSplitters (USA) v2.00, file/preload.c. */
typedef struct Preload {
	int type;
	struct Preload *next;
	int sector;
	void *name;
	void *arg;
	int loaded;
} Preload;

typedef struct PreloadPass2 {
	int texnum;
	int param1;
	int param2;
	struct PreloadPass2 *next;
} PreloadPass2;

extern int fileGetSector(void *name);
extern int strcmp(const char *lhs, const char *rhs);
extern void emLoadTextureNum(int num, unsigned char *tex, int *outid);
extern void emLoadTextureName(char *name, void *tex, int *outid);
extern void obPreloadTextures(int id);
extern int fileLoadTo(const char *name, void *dst, int size);
extern void *fileLoad(const char *name, int flags, int *size);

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
 * Clears all 500 preload entries.
 */
void preloadReset(void)
{
	int i;
	for (i = 0; i < 500; i++) {
		preload[i].type = 0;
		preload[i].name = 0;
		preload[i].arg = 0;
		preload[i].loaded = 0;
	}
	numpreload = 0;
	numpreloadpass2 = 0;
	preloadhead = 0;
	preloadpass2head = 0;
}


typedef struct PreloadX {
	int type;
	int next;
	int sector;
} PreloadX;
/**
 * Inserts an entry into the list that is sorted by disc sector.
 *
 * @param e Entry to insert.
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
 * Queues a file load. Does nothing when the name is queued already.
 *
 * @param name File name.
 * @param arg Destination buffer.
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
 * Queues an object file load. Does nothing when the name is queued already.
 *
 * @param name Object file name.
 * @param arg Destination for the object.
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
 * Queues a texture load by name. Does nothing when the name is queued already.
 *
 * @param name Texture file name.
 * @param arg Destination for the texture.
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
 * Queues a texture load by number. Does nothing when the number is queued already.
 *
 * @param num Texture number.
 * @param arg Destination for the texture.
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
 *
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
 *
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
 *
 * @param name Texture file name.
 * @return The entry, or null.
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
 *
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
 */
void preloadExec(void)
{
	Preload *entry;

	for (entry = preloadhead; entry; entry = entry->next) {
		switch (entry->type) {
		case 0:
			if (entry->arg) {
				entry->loaded = fileLoadTo(entry->name, entry->arg, 0x02000000);
			} else {
				entry->arg = fileLoad(entry->name, 1, &entry->loaded);
			}
			break;
		case 1:
			if (entry->arg) {
				entry->loaded = fileLoadTo(entry->name, entry->arg, 0x02000000);
			} else {
				entry->arg = fileLoad(entry->name, 1, &entry->loaded);
			}
			obPreloadTextures((int)entry->name);
			break;
		case 2:
			emLoadTextureName(entry->name, entry->arg, &entry->loaded);
			break;
		case 3:
			emLoadTextureNum((int)entry->name, entry->arg, &entry->loaded);
			break;
		}
	}
}

/**
 * Inserts a second pass entry into its sorted list.
 *
 * @param entry Entry to insert.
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
 *
 * @param texnum Texture number.
 * @param param1 Destination buffer.
 * @param param2 Size output.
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
 */
void preloadPass2Exec(void)
{
	PreloadPass2 *p = preloadpass2head;
	while (p) {
		emLoadTextureNum(p->texnum, (unsigned char *)p->param1, (int *)p->param2);
		p = p->next;
	}
}
