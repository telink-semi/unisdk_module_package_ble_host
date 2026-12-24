#pragma once

#ifndef offsetof
#define offsetof(type, member) ((size_t) &(((type*) NULL)->member))
#endif

#ifndef container_of
#define container_of(ptr, type, member) ({          \
    __typeof(((type *)0)->member) *__mptr = (ptr); \
    (type *)((char *)__mptr - offsetof(type, member)); \
})
#endif

#define ARRAY_SIZE(a)          (sizeof(a) / sizeof(*a))

#define U16_TO_BYTES(n)        ((uint8_t)(n)), ((uint8_t)((n) >> 8))
#define U24_TO_BYTES(n)        ((uint8_t)(n)), ((uint8_t)((n) >> 8)), ((uint8_t)((n) >> 16))
#define U32_TO_BYTES(n)        ((uint8_t)(n)), ((uint8_t)((n) >> 8)), ((uint8_t)((n) >> 16)), ((uint8_t)((n) >> 24))

#define BYTE_TO_UINT8(n, p)     (n) = *(const uint8_t *)(p)
#define BYTE_TO_UINT16(n, p)    (n) = ((uint16_t)(p)[0] + ((uint16_t)(p)[1] << 8))
#define BYTE_TO_UINT24(n, p)    (n) = ((uint32_t)(p)[0] + ((uint32_t)(p)[1] << 8) + ((uint32_t)(p)[2] << 16))
#define BYTE_TO_UINT32(n, p)    (n) = ((uint32_t)(p)[0] + ((uint32_t)(p)[1] << 8) + ((uint32_t)(p)[2] << 16) + ((uint32_t)(p)[3] << 24))
#define BYTE_TO_UINT40(n, p)    (n) = ((uint64_t)(p)[0] + ((uint64_t)(p)[1] << 8) + ((uint64_t)(p)[2] << 16) + ((uint64_t)(p)[3] << 24) + ((uint64_t)(p)[4] << 32))
#define BYTE_TO_UINT48(n, p)    (n) = ((uint64_t)(p)[0] + ((uint64_t)(p)[1] << 8) + ((uint64_t)(p)[2] << 16) + ((uint64_t)(p)[3] << 24) + ((uint64_t)(p)[4] << 32)) + ((uint64_t)(p)[5] << 40)
#define BYTE_TO_UINT64(n, p)    (n) = ((uint64_t)(p)[0] + ((uint64_t)(p)[1] << 8) + ((uint64_t)(p)[2] << 16) + ((uint64_t)(p)[3] << 24) + ((uint64_t)(p)[4] << 32) + ((uint64_t)(p)[5] << 40) + ((uint64_t)(p)[6] << 48) + ((uint64_t)(p)[7] << 56))

#define STREAM_TO_U8(n, p)      \
    do{                         \
        BYTE_TO_UINT8(n, p);    \
        p++;                    \
    }while(0)

#define STREAM_TO_U16(n, p)     \
    do{                         \
        BYTE_TO_UINT16(n, p);   \
        p += 2;                 \
    }while(0)

#define STREAM_TO_U24(n, p)     \
    do{                         \
        BYTE_TO_UINT24(n, p);   \
        p += 3;                 \
    }while(0) 

#define STREAM_TO_U32(n, p)     \
    do{                         \
        BYTE_TO_UINT32(n, p);   \
        p += 4;                 \
    }while(0)

#define STREAM_TO_U40(n, p)     \
    do{                         \
        BYTE_TO_UINT40(n, p);   \
        p += 5;                 \
    }while(0)

#define STREAM_TO_U64(n, p)     \
    do{                         \
        BYTE_TO_UINT64(n, p);   \
        p += 8;                 \
    }while(0)

#define STREAM_TO_STR(n, p, l)  \
    do{                         \
        memcpy(n, p, l);        \
        p += l;                 \
    }while(0)

#define U8_TO_STREAM(p, n)      \
    do{                         \
        *(p)++ = (uint8_t)(n);  \
    }while(0)


#define U16_TO_STREAM(p, n)     \
    do{                         \
        *((uint16_t *)(p)) = (n);  \
        p += 2;                 \
    }while(0)

#define U24_TO_STREAM(p, n)       \
    do{                         \
        U16_TO_STREAM(p, n);     \
        U8_TO_STREAM(p, (n) >> 16); \
    } while (0)

#define U32_TO_STREAM(p, n)       \
    do{                         \
        *((uint32_t *)(p)) = (n);  \
        p += 4;                 \
    }while(0)

#define U40_TO_STREAM(p, n)       \
    do{                         \
        U32_TO_STREAM(p, n);     \
        U8_TO_STREAM(p, (n) >> 32); \
    } while (0)

#define U48_TO_STREAM(p, n)       \
    do{                         \
        U32_TO_STREAM(p, n);     \
        U16_TO_STREAM(p, (n) >> 32); \
    } while (0)

#define U64_TO_STREAM(p, n)       \
    do{                         \
        *((uint64_t *)(p)) = (n);  \
        p += 8;                 \
    }while(0)

#define STR_TO_STREAM(p, n, l) \
    {                          \
        memcpy(p, n, l);       \
        p += l;                \
    }

bool is_number(const char *str, uint32_t *number);

bool is_hex_number(const char *str, uint32_t *number);

const char *addr_to_str(const uint8_t *addr);

const char *hex_to_str(const void *buf, uint32_t len);

bool str_to_hex(const char *str, uint8_t *out, uint8_t out_len);

#ifndef IS_ENABLED
#define _XXXX1                               _YYYY,

#define Z_IS_ENABLED3(ignore_this, val, ...) val

#define Z_IS_ENABLED2(one_or_two_args)       Z_IS_ENABLED3(one_or_two_args 1, 0)

#define Z_IS_ENABLED1(config_macro)          Z_IS_ENABLED2(_XXXX##config_macro)

#define IS_ENABLED(config_macro)             Z_IS_ENABLED1(config_macro)
#endif

#define BIT(i)                              (1<<(i))

/* Internal helper */
#define BLE_COUNT_ARGS_IMPL( \
     _0, \
     _1,  _2,  _3,  _4,  _5,  _6,  _7,  _8, \
     _9, _10, _11, _12, _13, _14, _15, _16, N, ...) N

/* Public macro */
#define BLE_COUNT_ARGS(...) \
    BLE_COUNT_ARGS_IMPL(, ##__VA_ARGS__, \
        16,15,14,13,12,11,10,9, \
         8, 7, 6, 5, 4, 3, 2, 1, 0)
