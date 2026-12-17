extern int *_impure_ptr __attribute__((section(".data")));

int *__errno(void)
{
	return _impure_ptr;
}
