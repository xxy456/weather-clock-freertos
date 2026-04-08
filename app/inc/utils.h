#ifndef __UTILS_H__
#define __UTILS_H__

#include "bitops.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0])) // 计算数组元素个数

// (type *)0 : 把地址0当作type的结构体指针  访问成员((test_t *)0)->b : 地址 0 + 偏移(member)  &取地址 (size_t)转换为整数
#define offset_of(type, member) ((size_t)&((type *)0)->member) // 计算结构体成员在结构体中的偏移量
#define container_of(ptr, type, member) ({          \
    const typeof(((type *)0)->member) *__mptr = (ptr); \
    (type *)((char *)__mptr - offset_of(type, member)); })

#endif /* __UTILS_H__ */
