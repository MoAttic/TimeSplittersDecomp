extern int lvnumplayers;

void ilinkMake(void)
{
}

void ilinkConnect(void)
{
}

extern void joyTick(void);

void ilinkTick(void)
{
	joyTick();
}

int ilinkOKToTick(void)
{
	return 1;
}

int ilinkGetNumLocalPlayers(void)
{
	return lvnumplayers;
}

void ilinkSetNumLocalPlayers(int n)
{
}

int ilinkGetStartLocalPlayerNum(void)
{
	return 0;
}

int ilinkIsILinkGame(void)
{
	return 0;
}

void ilinkSetFramesi(int n)
{
}
