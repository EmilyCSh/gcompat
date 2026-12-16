#define _GNU_SOURCE
#include <pthread.h>       /* pthread_getattr_np, pthread_attr_getstack */
#include <stdlib.h>        /* abort, at_quick_exit */
#include <sys/stat.h>      /* dev_t */
#include <sys/sysmacros.h> /* major, makedev, minor */

/**
 * Terminate a function in case of buffer overflow.
 *
 * LSB 5.0: LSB-Core-generic/baselib---chk-fail-1.html
 */
void __chk_fail(void)
{
	abort();
}

int __cxa_at_quick_exit(void (*func)(void), void *__dso_handle)
{
	return at_quick_exit(func);
}

unsigned int gnu_dev_major(dev_t dev)
{
	return major(dev);
}

dev_t gnu_dev_makedev(unsigned int maj, unsigned int min)
{
	return makedev(maj, min);
}

unsigned int gnu_dev_minor(dev_t dev)
{
	return minor(dev);
}

void *__libc_stack_end = NULL;

__attribute__((constructor))
static void init_libc_stack_end(void)
{
	pthread_attr_t attr;
	if (pthread_getattr_np(pthread_self(), &attr) == 0) {
		void *addr;
		size_t size;
		if (pthread_attr_getstack(&attr, &addr, &size) == 0) {
			__libc_stack_end = (char *)addr + size;
		}
		pthread_attr_destroy(&attr);
	}
}

char __libc_single_threaded = 0;
