/*
 * Copyright (c) 2017 William Pitcock <nenolod@dereferenced.org>
 * Copyright (c) 2018 Samuel Holland <samuel@sholland.org>
 * Copyright (c) 2026 Emy <info@emy.sh>
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * This software is provided 'as is' and without any warranty, express or
 * implied.  In no event shall the authors be liable for any damages arising
 * from the use of this software.
 *
 * Freestanding zero-relocation ELF interpreter stub.
 * Linked without libc/rcrt1 so static_init_tls() never inspects the target
 * executable's AT_PHDR/PT_TLS when invoked by the kernel as PT_INTERP.
 */

#include <stddef.h>
#include <stdint.h>
#include <sys/syscall.h>

#ifndef AT_FDCWD
#define AT_FDCWD (-100)
#endif

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

#ifndef LIBGCOMPAT
#error LIBGCOMPAT must be defined
#endif

#ifndef LINKER
#error LINKER must be defined
#endif

#ifndef LOADER
#error LOADER must be defined
#endif

#if defined(__x86_64__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	xor %rbp, %rbp\n"
	"	mov %rsp, %rdi\n"
	"	and $-16, %rsp\n"
	"	call _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	long ret;
	register long r10 __asm__("r10") = a4;
	__asm__ volatile("syscall"
	                 : "=a"(ret)
	                 : "a"(n), "D"(a1), "S"(a2), "d"(a3), "r"(r10)
	                 : "rcx", "r11", "memory");
	return ret;
}

#elif defined(__aarch64__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	mov x29, #0\n"
	"	mov x30, #0\n"
	"	mov x0, sp\n"
	"	and sp, x0, #-16\n"
	"	b _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	register long x8 __asm__("x8") = n;
	register long x0 __asm__("x0") = a1;
	register long x1 __asm__("x1") = a2;
	register long x2 __asm__("x2") = a3;
	register long x3 __asm__("x3") = a4;
	__asm__ volatile("svc 0"
	                 : "=r"(x0)
	                 : "r"(x8), "0"(x0), "r"(x1), "r"(x2), "r"(x3)
	                 : "memory", "cc");
	return x0;
}

#elif defined(__i386__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	xor %ebp, %ebp\n"
	"	mov %esp, %eax\n"
	"	and $-16, %esp\n"
	"	sub $12, %esp\n"
	"	push %eax\n"
	"	call _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	long ret;
	__asm__ volatile("xchg %%ebx, %2; int $0x80; xchg %%ebx, %2"
	                 : "=a"(ret)
	                 : "a"(n), "r"(a1), "c"(a2), "d"(a3), "S"(a4)
	                 : "memory");
	return ret;
}

#elif defined(__arm__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	mov fp, #0\n"
	"	mov lr, #0\n"
	"	mov r0, sp\n"
	"	bic sp, r0, #15\n"
	"	bl _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	register long r7 __asm__("r7") = n;
	register long r0 __asm__("r0") = a1;
	register long r1 __asm__("r1") = a2;
	register long r2 __asm__("r2") = a3;
	register long r3 __asm__("r3") = a4;
	__asm__ volatile("svc 0"
	                 : "=r"(r0)
	                 : "r"(r7), "0"(r0), "r"(r1), "r"(r2), "r"(r3)
	                 : "memory");
	return r0;
}

#elif defined(__powerpc64__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	addis 2, 12, .TOC.-_start@ha\n"
	"	addi 2, 2, .TOC.-_start@l\n"
	"	mr 3, 1\n"
	"	clrrdi 1, 1, 4\n"
	"	li 0, 0\n"
	"	stdu 0, -32(1)\n"
	"	mtlr 0\n"
	"	bl _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	register long r0 __asm__("r0") = n;
	register long r3 __asm__("r3") = a1;
	register long r4 __asm__("r4") = a2;
	register long r5 __asm__("r5") = a3;
	register long r6 __asm__("r6") = a4;
	__asm__ volatile("sc; bns+ 1f; neg %0, %0; 1:"
	                 : "+r"(r3), "+r"(r0), "+r"(r4), "+r"(r5), "+r"(r6)
	                 :
	                 : "memory", "cr0", "r7", "r8", "r9", "r10", "r11", "r12", "ctr");
	return r3;
}

#elif defined(__powerpc__)
__asm__(
	".text\n"
	".global _start\n"
	".type _start, %function\n"
	"_start:\n"
	"	mr 3, 1\n"
	"	clrrwi 1, 1, 4\n"
	"	li 0, 0\n"
	"	stwu 1, -16(1)\n"
	"	mtlr 0\n"
	"	stw 0, 0(1)\n"
	"	bl _start_c\n"
);

static inline long sys4(long n, long a1, long a2, long a3, long a4)
{
	register long r0 __asm__("r0") = n;
	register long r3 __asm__("r3") = a1;
	register long r4 __asm__("r4") = a2;
	register long r5 __asm__("r5") = a3;
	register long r6 __asm__("r6") = a4;
	__asm__ volatile("sc; bns+ 1f; neg %0, %0; 1:"
	                 : "+r"(r3), "+r"(r0), "+r"(r4), "+r"(r5), "+r"(r6)
	                 :
	                 : "memory", "cr0", "r7", "r8", "r9", "r10", "r11", "r12", "ctr");
	return r3;
}
#else
#error Unsupported architecture for gcompat loader
#endif

static size_t s_len(const char *s)
{
	size_t n = 0;
	while (s[n]) {
		n++;
	}

	return n;
}

static size_t s_copy(char *dst, const char *src, size_t max)
{
	size_t i = 0;
	if (!max) {
		return 0;
	}

	while (i + 1 < max && src[i]) {
		dst[i] = src[i];
		i++;
	}
	
	dst[i] = '\0';
	return i;
}

static int s_has_prefix(const char *s, const char *pfx)
{
	while (*pfx) {
		if (*s++ != *pfx++) {
			return 0;
		}
	}

	return 1;
}

static int s_contains(const char *haystack, const char *needle)
{
	size_t nlen = s_len(needle);
	if (!nlen) {
		return 1;
	}

	for (size_t i = 0; haystack[i]; i++) {
		size_t j = 0;
		while (j < nlen && haystack[i + j] == needle[j]) {
			j++;
		}

		if (j == nlen) {
			return 1;
		}
	}

	return 0;
}

static void write_err(const char *msg)
{
	sys4(SYS_write, 2, (long)msg, (long)s_len(msg), 0);
}

static void die(int code)
{
	sys4(SYS_exit_group, code, 0, 0, 0);
	while (1) {
		sys4(SYS_exit, code, 0, 0, 0);
	}
}

__attribute__((visibility("hidden")))
void _start_c(long *p)
{
	int argc = (int)p[0];
	char **argv = (char **)(p + 1);
	char **envp = argv + argc + 1;

	char preload[PATH_MAX];
	char target[PATH_MAX];
	char opt_loader[] = LOADER;
	char opt_argv0[] = "--argv0";
	char opt_preload[] = "--preload";
	char opt_dash[] = "--";
	char proc_exe[] = "/proc/self/exe";
	char linker[] = LINKER;

	size_t pos = s_copy(preload, LIBGCOMPAT " ", sizeof(preload));
	for (char **e = envp; *e; e++) {
		if (s_has_prefix(*e, "LD_PRELOAD=")) {
			const char *val = *e + 11;
			size_t vlen = s_len(val);

			if (pos + vlen >= sizeof(preload)) {
				write_err("gcompat loader: LD_PRELOAD too long\n");
				die(1);
			}
			
			s_copy(preload + pos, val, sizeof(preload) - pos);
			break;
		}
	}

	long len = sys4(SYS_readlinkat, AT_FDCWD, (long)proc_exe,
	                (long)target, (long)(sizeof(target) - 1));

	if (len <= 0 || (size_t)len >= sizeof(target)) {
		write_err("gcompat loader: readlink(/proc/self/exe) failed\n");
		die(1);
	}
	target[len] = '\0';

	if (s_contains(target, opt_loader)) {
		write_err("This is the gcompat ELF interpreter stub.\n"
		          "You are not meant to run this directly.\n");
		die(1);
	}

	char *new_argv[argc + 8];
	new_argv[0] = opt_loader;
	new_argv[1] = opt_argv0;
	new_argv[2] = (argc > 0 && argv[0]) ? argv[0] : target;
	new_argv[3] = opt_preload;
	new_argv[4] = preload;
	new_argv[5] = opt_dash;
	new_argv[6] = target;

	for (int i = 1; i < argc; i++) {
		new_argv[6 + i] = argv[i];
	}
	
	new_argv[6 + argc] = NULL;

#ifdef GCOMPAT_LIBPATH
	int envc = 0;
	while (envp[envc]) envc++;
	char *new_envp[envc + 2];
	char libpath_env[PATH_MAX];
	int out = 0;
	int found_ldpath = 0;

	for (int i = 0; i < envc; i++) {
		if (!found_ldpath && s_has_prefix(envp[i], "LD_LIBRARY_PATH=")) {
			found_ldpath = 1;
			size_t lp = s_copy(libpath_env, envp[i], sizeof(libpath_env));
			if (lp > 16 && lp + 1 < sizeof(libpath_env)) {
				libpath_env[lp++] = ':';
				libpath_env[lp] = '\0';
			}
			s_copy(libpath_env + lp, GCOMPAT_LIBPATH, sizeof(libpath_env) - lp);
			new_envp[out++] = libpath_env;
		} else {
			new_envp[out++] = envp[i];
		}
	}
	if (!found_ldpath) {
		s_copy(libpath_env, "LD_LIBRARY_PATH=" GCOMPAT_LIBPATH, sizeof(libpath_env));
		new_envp[out++] = libpath_env;
	}
	new_envp[out] = NULL;

	sys4(SYS_execve, (long)linker, (long)new_argv, (long)new_envp, 0);
#else
	sys4(SYS_execve, (long)linker, (long)new_argv, (long)envp, 0);
#endif
	write_err("gcompat loader: execve failed\n");
	die(127);
}
