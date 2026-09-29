#ifndef CORE_ASSERT_H
#define CORE_ASSERT_H

#define assert(expr) coreAssert((int)(expr), __FILE__, __LINE__)

void coreAssert(int expr, char *file, unsigned int line);

#endif