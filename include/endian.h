#ifndef ENDIAN_H_
#define ENDIAN_H_

#include <stdint.h>

#ifdef _MSC_VER
#include <intrin.h>
#endif /* _MSC_VER */

/* --- Detect endianness at compile-time --- */
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
#define IS_LITTLE_ENDIAN (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#elif defined(_WIN32)
#define IS_LITTLE_ENDIAN 1
#else
#include <endian.h>
#define IS_LITTLE_ENDIAN (__BYTE_ORDER == __LITTLE_ENDIAN)
#endif

/* Set up for C function definitions, even when using C++ */
#ifdef __cplusplus
extern "C" {
#endif

    /* --- 16-bit swap --- */
    static inline uint16_t swap16(uint16_t n)
    {
#if (defined(__GNUC__) && (__GNUC__ >= 4)) || defined(__clang__)
        return __builtin_bswap16(n);
#elif defined(_MSC_VER)
    return _byteswap_ushort(n);
#else
    return (uint16_t)((n >> 8) | (n << 8));
#endif
    }

    /* --- 32-bit swap --- */
    static inline uint32_t swap32(uint32_t n)
    {
#if (defined(__GNUC__) && (__GNUC__ >= 4)) || defined(__clang__)
        return __builtin_bswap32(n);
#elif defined(_MSC_VER)
    return _byteswap_ulong(n);
#else
    return ((n >> 24) & 0x000000ffU) | ((n >> 8) & 0x0000ff00U)
           | ((n << 8) & 0x00ff0000U) | ((n << 24) & 0xff000000U);
#endif
    }

    /* --- 64-bit swap --- */
    static inline uint64_t swap64(uint64_t n)
    {
#if (defined(__GNUC__) && (__GNUC__ >= 4)) || defined(__clang__)
        return __builtin_bswap64(n);
#elif defined(_MSC_VER)
    return _byteswap_uint64(n);
#else
    return ((n >> 56) & 0x00000000000000ffULL)
           | ((n >> 40) & 0x000000000000ff00ULL)
           | ((n >> 24) & 0x0000000000ff0000ULL)
           | ((n >> 8) & 0x00000000ff000000ULL)
           | ((n << 8) & 0x000000ff00000000ULL)
           | ((n << 24) & 0x0000ff0000000000ULL)
           | ((n << 40) & 0x00ff000000000000ULL)
           | ((n << 56) & 0xff00000000000000ULL);
#endif
    }

/* --- Endianness-aware macros --- */
#if IS_LITTLE_ENDIAN
/* Host is little-endian */
#define le8(x) (x)
#define le16(x) (x)
#define le32(x) (x)
#define le64(x) (x)
#define be8(x) (x)
#define be16(x) swap16(x)
#define be32(x) swap32(x)
#define be64(x) swap64(x)
#else
/* Host is big-endian */
#define le8(x) (x)
#define le16(x) swap16(x)
#define le32(x) swap32(x)
#define le64(x) swap64(x)
#define be8(x) (x)
#define be16(x) (x)
#define be32(x) (x)
#define be64(x) (x)
#endif

/* Ends C function definitions when using C++ */
#ifdef __cplusplus
}
#endif

#endif /* ENDIAN_H_ */
