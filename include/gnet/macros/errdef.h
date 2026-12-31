/*
** FREE PROJECT, 2026
** GNET
** File description:
** Error codes and utility macros.
*/
#ifndef GNET_ERRDEF_H
    #define GNET_ERRDEF_H

    // FIXME: Change the names of codes ? "evt" is not really accurate
    #define GNEVTOK     0  //!< Everythink is OK
    #define GNEVTERR    1  //!< Generic error
    #define GNEVTMEM    2  //!< Memory error (allocation failed ...)
    #define GNEVTKICK   3  //!< Error caused by a client -> kicking the client is needed
    #define GNEVTNET    4  //!< Network error
    #define GNEVTARGS   5  //!< Args error (bad arguments, not enough arguments ...)

    // FIXME: Either remove this macro or use it in the gnet
    #define GN_PANIC(msg) \
    do { \
        fprintf(stderr, "%s:%d: FATAL ERROR: %s\n", __FILE__, __LINE__, msg); \
        abort(); \
    } while (0)

#endif /* GNET_ERRDEF_H */
