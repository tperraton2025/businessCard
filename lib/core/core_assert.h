#ifndef CORE_ASSERT_H
#define CORE_ASSERT_H

#include <stdint.h>

#define assert(expr) coreAssert((int32_t)(expr), __FILE__, __LINE__)

void coreAssert(int32_t expr, char *file, uint32_t line);

#endif