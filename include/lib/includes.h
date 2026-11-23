#pragma once

#define INCLUDES(array, checking, cond) ({ \
    bool result = false; \
    for (size_t i = 0; (array)[i] != NULL; ++i) { \
        __auto_type checking = (array)[i]; \
        if (cond) { \
            result = true; \
            break; \
        } \
    } \
    result; })

#define INCLUDES_I(array, checking, cond) ({ \
    bool result = false; \
    for (size_t i = 0; (array)[i] != 0; ++i) { \
        __auto_type checking = (array)[i]; \
        if (cond) { \
            result = true; \
            break; \
        } \
    } \
    result; })

#define INCLUDES_S(array, size, checking, cond) ({ \
    bool result = false; \
    for (auto i = 0; i < size; ++i) { \
        __auto_type checking = (array)[i]; \
        if (cond) { \
            result = true; \
            break; \
        } \
    } \
    result; })
