#ifndef __BITOPS_H__
#define __BITOPS_H__

/*
 * bitops.h
 *
 * 参数ptr必须要允许非对齐内存访问
 * 数据格式: 小端格式
 * 单片机一定也是小端格式
 *
 */

#include <stdint.h>
#include <string.h>

// 从 ptr 指向的字节流里，直接读出一个 _type 类型的数据
#define __GET_VALUE_TEMPATE(_nick, _type) \
static inline _type get_##_nick(uint8_t *ptr) { \
    return *(_type *)ptr; \
}

// 从 ptr 指向的字节流里，读出一个 _type 类型的数据，并把 ptr 增加 sizeof(_type)
#define __GET_VALUE_INC_TEMPATE(_nick, _type) \
static inline _type get_##_nick##_inc(uint8_t **ptr) { \
    uint8_t *p = *ptr; \
    *ptr += sizeof(uint32_t); \
    return get_##_nick(p); \
}

// 把一个 _type 数据写到 ptr 指向的字节流里
#define __PUT_VALUE_TEMPATE(_nick, _type) \
static inline void put_##_nick(uint8_t *ptr, _type data) { \
    *(_type *)ptr = data; \
}

// 把一个 _type 数据写到 ptr 指向的字节流里，并把 ptr 增加 sizeof(_type)
#define __PUT_VALUE_INC_TEMPATE(_nick, _type) \
static inline void put_##_nick##_inc(uint8_t **ptr, _type data) { \
    uint8_t *p = *ptr; \
    *ptr += sizeof(_type); \
    put_##_nick(p, data); \
}

#define __VALUE_OPERATION_TEMPATE(_micro) \
_micro(i8, int8_t) \
_micro(u8, uint8_t) \
_micro(i16, int16_t) \
_micro(u16, uint16_t) \
_micro(i32, int32_t) \
_micro(u32, uint32_t) \
_micro(i64, int64_t) \
_micro(u64, uint64_t) \
_micro(float, float) \
_micro(double, double)

__VALUE_OPERATION_TEMPATE(__GET_VALUE_TEMPATE)
__VALUE_OPERATION_TEMPATE(__GET_VALUE_INC_TEMPATE)
__VALUE_OPERATION_TEMPATE(__PUT_VALUE_TEMPATE)
__VALUE_OPERATION_TEMPATE(__PUT_VALUE_INC_TEMPATE)

// 从 ptr 拷贝 length 个字节到 data
static inline void get_bytes(const uint8_t *ptr, uint8_t *data, uint32_t length)
{
    memcpy(data, ptr, length);
}

// 从 ptr 拷贝 length 个字节到 data，并把 ptr 增加 length
static inline void get_bytes_inc(const uint8_t **ptr, uint8_t *data, uint32_t length)
{
    memcpy(data, *ptr, length);
    *ptr += length;
}

// 把 data 里 length 个字节写到 ptr 指向的字节流里
static inline void put_bytes(uint8_t *ptr, const uint8_t *data, uint32_t length)
{
    if (data == NULL || length == 0)
        return;

    memcpy(ptr, data, length);
}

// 把 data 里 length 个字节写到 ptr 指向的字节流里，并把 ptr 增加 length
static inline void put_bytes_inc(uint8_t **ptr, const uint8_t *data, uint32_t length)
{
    if (data == NULL || length == 0)
        return;

    memcpy(*ptr, data, length);
    *ptr += length;
}

#endif /* __BITOPS_H__ */

