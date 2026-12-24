#define COUNT_ARGS_IMPL2(_1,  \
                         _2,  \
                         _3,  \
                         _4,  \
                         _5,  \
                         _6,  \
                         _7,  \
                         _8,  \
                         _9,  \
                         _10, \
                         _11, \
                         _12, \
                         _13, \
                         _14, \
                         _15, \
                         _16, \
                         _17, \
                         _18, \
                         _19, \
                         _20, \
                         N,   \
                         ...) \
    N
#define COUNT_ARGS_IMPL(args) COUNT_ARGS_IMPL2 args
#define COUNT_ARGS(...) \
    COUNT_ARGS_IMPL((__VA_ARGS__, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0))

#define MACRO_CHOOSE_HELPER2(base, count) base##count
#define MACRO_CHOOSE_HELPER1(base, count) MACRO_CHOOSE_HELPER2(base, count)
#define MACRO_CHOOSE_HELPER(base, count)  MACRO_CHOOSE_HELPER1(base, count)

#define MACRO_GLUE(x, y)                  x y
#define VARARG(base, ...)                 MACRO_GLUE(MACRO_CHOOSE_HELPER(base, COUNT_ARGS(__VA_ARGS__)), (__VA_ARGS__))