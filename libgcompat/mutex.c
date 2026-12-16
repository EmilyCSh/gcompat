#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

/*
 * Translate glibc static pthread_mutex_t initializers
 */
#ifdef __LP64__
#define GLIBC_KIND_IDX 4
#define GLIBC_OWNER_IDX 2
#define GCOMPAT_SAVED_TID_IDX 3
#define MUSL_COUNT_IDX 5
#else
#define GLIBC_KIND_IDX 3
#define MUSL_COUNT_IDX 5
#endif

static inline int fixup_glibc_mutex(pthread_mutex_t *m)
{
	if (!m) { 
		return 0;
	}

	volatile int *w = (volatile int *)m;
	int kind = w[GLIBC_KIND_IDX];

	if ((unsigned)(kind - 1) > 2 || (w[0] | w[1] | w[2] | w[MUSL_COUNT_IDX])) {
		return 0;
	}

	if (kind != 3) {
		__sync_bool_compare_and_swap(&w[0], 0, kind);
	}

	__sync_bool_compare_and_swap(&w[GLIBC_KIND_IDX], kind, 0);
	return kind;
}

int pthread_mutex_lock(pthread_mutex_t *m)
{
	static int (*real_lock)(pthread_mutex_t *);
	if (!real_lock) {
		real_lock = dlsym(RTLD_NEXT, "pthread_mutex_lock");
	}
	
	int kind = fixup_glibc_mutex(m);
	int ret = real_lock(m);
#ifdef __LP64__
	/* Expose the real TID at glibc's __data.__owner */
	if (ret == 0 && kind == PTHREAD_MUTEX_RECURSIVE) {
		volatile int *w = (volatile int *)m;
		int tid = (int)syscall(SYS_gettid);
		if (tid > 0 && __sync_bool_compare_and_swap(&w[GCOMPAT_SAVED_TID_IDX], 0, tid)) {
			__sync_fetch_and_add(&w[GLIBC_OWNER_IDX], tid);
		}
	}
#else
	(void)kind;
#endif
	return ret;
}

int pthread_mutex_trylock(pthread_mutex_t *m)
{
	static int (*real_trylock)(pthread_mutex_t *);
	if (!real_trylock)
		real_trylock = dlsym(RTLD_NEXT, "pthread_mutex_trylock");
	fixup_glibc_mutex(m);
	return real_trylock(m);
}

int pthread_mutex_timedlock(pthread_mutex_t *restrict m, const struct timespec *restrict ts)
{
	static int (*real_timedlock)(pthread_mutex_t *, const struct timespec *);

	if (!real_timedlock) {
		real_timedlock = dlsym(RTLD_NEXT, "pthread_mutex_timedlock");
	}

	fixup_glibc_mutex(m);
	return real_timedlock(m, ts);
}

int pthread_mutex_unlock(pthread_mutex_t *m)
{
	static int (*real_unlock)(pthread_mutex_t *);
	if (!real_unlock) {
		real_unlock = dlsym(RTLD_NEXT, "pthread_mutex_unlock");
	}

#ifdef __LP64__
	if (m) {
		volatile int *w = (volatile int *)m;
		int saved = w[GCOMPAT_SAVED_TID_IDX];

		if (__builtin_expect(saved != 0, 0) &&
		    (w[0] & 3) == PTHREAD_MUTEX_RECURSIVE &&
		    w[MUSL_COUNT_IDX] == 0 &&
		    saved == (int)syscall(SYS_gettid) &&
		    __sync_bool_compare_and_swap(&w[GCOMPAT_SAVED_TID_IDX], saved, 0)) {
			__sync_fetch_and_sub(&w[GLIBC_OWNER_IDX], saved);
		}
	}
#endif
	return real_unlock(m);
}

int pthread_mutexattr_settype(pthread_mutexattr_t *attr, int type)
{
	static int (*real_settype)(pthread_mutexattr_t *, int);
	if (!real_settype) {
		real_settype = dlsym(RTLD_NEXT, "pthread_mutexattr_settype");
	}

	/* Map glibc PTHREAD_MUTEX_ADAPTIVE_NP (3) to PTHREAD_MUTEX_NORMAL */
	if (type == 3) {
		type = PTHREAD_MUTEX_NORMAL;
	}

	return real_settype(attr, type);
}
