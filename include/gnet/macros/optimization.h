/*
** FREE PROJECT, 2026
** GNET
** File description:
** Portability macros for compiler-specific attributes.
*/

#ifndef GNET_MACROS_OPTIMIZATION_H
    #define GNET_MACROS_OPTIMIZATION_H

    // FIXME: Add Windows support when the platform is targeted.
    // #if defined(_WIN32) || defined(__CYGWIN__)
    //     #ifdef GNET_BUILD_DLL
    //         #define GN_API __declspec(dllexport)
    //     #else
    //         #define GN_API __declspec(dllimport)
    //     #endif
    #if defined(__GNUC__) && (__GNUC__ >= 4) || defined(__has_attribute) && __has_attribute(visibility)
        #define GN_API __attribute__((visibility("default")))
    #else
        #define GN_API
    #endif

    #if defined(__GNUC__) && (__GNUC__ >= 4) || defined(__has_attribute) && __has_attribute(unused)
        #define GN_UNUSED __attribute__((unused))
    #else
        #define GN_UNUSED
    #endif

    #if defined(__GNUC__) && (__GNUC__ >= 4) || defined(__has_attribute) && __has_attribute(hot)
        #define GN_HOT __attribute__((hot))
    #else
        #define GN_HOT
    #endif

    #if defined(__GNUC__) && (__GNUC__ >= 4) || defined(__has_attribute) && __has_attribute(cold)
        #define GN_COLD __attribute__((cold))
    #else
        #define GN_COLD
    #endif

#endif /* GNET_MACROS_OPTIMIZATION_H */
