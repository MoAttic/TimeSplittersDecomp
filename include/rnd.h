#ifndef RND_H
#define RND_H

unsigned int newrnd2(void);
unsigned int newrnd(void);
void newrndseed(unsigned int seed);

extern unsigned long long newrndseedval;

#endif
