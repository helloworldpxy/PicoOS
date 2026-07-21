/**
 * PicoOS - securec.h 最小化替代 / securec.h Minimal Replacement
 *
 * 版本/Version: v0.1
 * 开发者/Developer: helloworldpxy
 * 许可证/License: MIT
 *
 * OpenHarmony 的 securec 库提供安全的内存/字符串操作函数。
 * 这里提供最小化实现以满足 LiteOS-M 内核编译需求。
 * OpenHarmony's securec library provides safe memory/string operations.
 * This minimal implementation satisfies LiteOS-M kernel compilation needs.
 */

#ifndef _SECUREC_H
#define _SECUREC_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#define EOK 0
#define EINVAL 22
#define ERANGE 34
#define SECUREC_MEM_MAX_LEN 0x7FFFFFFF

typedef int errno_t;

/**
 * 安全的内存拷贝 / Safe memory copy
 */
static inline int memcpy_s(void *dest, size_t destMax, const void *src, size_t count) {
    if (dest == NULL || src == NULL || destMax < count) {
        return EINVAL;
    }
    memcpy(dest, src, count);
    return EOK;
}

/**
 * 安全的内存设置 / Safe memory set
 */
static inline int memset_s(void *dest, size_t destMax, int c, size_t count) {
    if (dest == NULL || destMax < count) {
        return EINVAL;
    }
    memset(dest, c, count);
    return EOK;
}

/**
 * 安全的字符串拷贝 / Safe string copy
 */
static inline int strcpy_s(char *dest, size_t destMax, const char *src) {
    if (dest == NULL || src == NULL || destMax == 0) {
        return EINVAL;
    }
    size_t len = strlen(src);
    if (len >= destMax) {
        return ERANGE;
    }
    memcpy(dest, src, len + 1);
    return EOK;
}

/**
 * 安全的字符串截断拷贝 / Safe string truncated copy
 */
static inline int strncpy_s(char *dest, size_t destMax, const char *src, size_t count) {
    if (dest == NULL || destMax == 0) {
        return EINVAL;
    }
    if (src == NULL) {
        dest[0] = '\0';
        return EINVAL;
    }
    size_t len = strlen(src);
    if (len >= destMax) {
        len = destMax - 1;
    }
    if (count < len) {
        len = count;
    }
    memcpy(dest, src, len);
    dest[len] = '\0';
    return EOK;
}

/**
 * 安全的字符串连接 / Safe string concatenation
 */
static inline int strcat_s(char *dest, size_t destMax, const char *src) {
    if (dest == NULL || src == NULL || destMax == 0) {
        return EINVAL;
    }
    size_t destLen = strlen(dest);
    size_t srcLen = strlen(src);
    if (destLen + srcLen >= destMax) {
        return ERANGE;
    }
    memcpy(dest + destLen, src, srcLen + 1);
    return EOK;
}

/**
 * 安全的字符串格式化 / Safe string formatting
 */
static inline int sprintf_s(char *dest, size_t destMax, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = vsnprintf(dest, destMax, fmt, ap);
    va_end(ap);
    return ret;
}

#endif /* _SECUREC_H */
