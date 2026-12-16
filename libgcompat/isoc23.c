#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

long __isoc23_strtol(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtol(nptr, endptr, base);
}

unsigned long __isoc23_strtoul(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtoul(nptr, endptr, base);
}

long long __isoc23_strtoll(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtoll(nptr, endptr, base);
}

unsigned long long __isoc23_strtoull(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtoull(nptr, endptr, base);
}

intmax_t __isoc23_strtoimax(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtoimax(nptr, endptr, base);
}

uintmax_t __isoc23_strtoumax(const char *restrict nptr, char **restrict endptr, int base)
{
	return strtoumax(nptr, endptr, base);
}

long __isoc23_wcstol(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstol(nptr, endptr, base);
}

unsigned long __isoc23_wcstoul(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstoul(nptr, endptr, base);
}

long long __isoc23_wcstoll(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstoll(nptr, endptr, base);
}

unsigned long long __isoc23_wcstoull(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstoull(nptr, endptr, base);
}

intmax_t __isoc23_wcstoimax(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstoimax(nptr, endptr, base);
}

uintmax_t __isoc23_wcstoumax(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base)
{
	return wcstoumax(nptr, endptr, base);
}

int __isoc23_vscanf(const char *restrict fmt, va_list ap)
{
	return vscanf(fmt, ap);
}

int __isoc23_vfscanf(FILE *restrict stream, const char *restrict fmt, va_list ap)
{
	return vfscanf(stream, fmt, ap);
}

int __isoc23_vsscanf(const char *restrict str, const char *restrict fmt, va_list ap)
{
	return vsscanf(str, fmt, ap);
}

int __isoc23_scanf(const char *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vscanf(fmt, ap);
	va_end(ap);
	return r;
}

int __isoc23_fscanf(FILE *restrict stream, const char *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vfscanf(stream, fmt, ap);
	va_end(ap);
	return r;
}

int __isoc23_sscanf(const char *restrict str, const char *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vsscanf(str, fmt, ap);
	va_end(ap);
	return r;
}

int __isoc23_vwscanf(const wchar_t *restrict fmt, va_list ap)
{
	return vwscanf(fmt, ap);
}

int __isoc23_vfwscanf(FILE *restrict stream, const wchar_t *restrict fmt, va_list ap)
{
	return vfwscanf(stream, fmt, ap);
}

int __isoc23_vswscanf(const wchar_t *restrict str, const wchar_t *restrict fmt, va_list ap)
{
	return vswscanf(str, fmt, ap);
}

int __isoc23_wscanf(const wchar_t *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vwscanf(fmt, ap);
	va_end(ap);
	return r;
}

int __isoc23_fwscanf(FILE *restrict stream, const wchar_t *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vfwscanf(stream, fmt, ap);
	va_end(ap);
	return r;
}

int __isoc23_swscanf(const wchar_t *restrict str, const wchar_t *restrict fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	int r = vswscanf(str, fmt, ap);
	va_end(ap);
	return r;
}

#if defined(__clang__) && defined(__SIZEOF_FLOAT128__)
typedef __float128 gcompat_f128;
#define HAVE_GCOMPAT_F128 1
#elif !defined(__clang__) && defined(__FLT128_MANT_DIG__)
__extension__ typedef _Float128 gcompat_f128;
#define HAVE_GCOMPAT_F128 1
#endif

#ifdef HAVE_GCOMPAT_F128
gcompat_f128 strtof128(const char *restrict nptr, char **restrict endptr)
{
	return (gcompat_f128)strtold(nptr, endptr);
}

int strfromf128(char *restrict str, size_t n, const char *restrict format,
                gcompat_f128 fp)
{
	size_t len = strlen(format);
	if (len >= 2 && len < 62) {
		char lfmt[64];
		memcpy(lfmt, format, len - 1);
		lfmt[len - 1] = 'L';
		lfmt[len] = format[len - 1];
		lfmt[len + 1] = '\0';
		return snprintf(str, n, lfmt, (long double)fp);
	}
	return snprintf(str, n, format, (double)fp);
}
#endif
