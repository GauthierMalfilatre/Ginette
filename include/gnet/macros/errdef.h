/*
** FREE PROJECT, 2026
** GNET
** File description:
** Error codes and utility macros.
*/
#ifndef GNET_ERRDEF_H
    #define GNET_ERRDEF_H

    #define GNEVTOK     0
    #define GNEVTERR   -1
    #define GNEVTMEM   -2
    #define GNEVTKICK  -4
    #define GNEVTNET   -8
    #define GNEVTARGS -16

    // FIXME: Either remove this macro or use it in the gnet
    #define GN_PANIC(msg) \
    do { \
        fprintf(stderr, "%s:%d: FATAL ERROR: %s\n", __FILE__, __LINE__, msg); \
        abort(); \
    } while (0)

#endif /* GNET_ERRDEF_H */
