#pragma once

#define likely_impl(expr, expect_value) ( __builtin_expect( (expr), expect_value ) )

#define likely(expr) ( likely_impl(expr, true) )
#define unlikely(expr) ( likely_impl(expr, false) )
