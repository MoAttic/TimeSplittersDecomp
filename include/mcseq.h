#ifndef MCSEQ_H
#define MCSEQ_H

#ifdef VERSION_US_1_1
char *mcseqSlotMakeName(int card);
#endif
#ifndef VERSION_US_1_1
char *mcseqSlotMakeName(int card);
#endif
int mcseqTick(void);

#endif
