/*
** FREE PROJECT, 2026
** KRONKNET
** File description:
** Private logger definition
*/
#ifndef KRONKNET_LOGGER_H
    #define KRONKNET_LOGGER_H
    #include <stdbool.h>
    #include <stdio.h>
    #include "gnet/macros/types.h"

typedef struct gnet_logger_data_s {

    FILE *out;
    bool log_level;

} gnLoggerData;

void gnLogger_log(gnLoggerData *data, gnLogLevel _type, const char *_file, int _line, const char * restrict _fmt, ...);

#ifndef KNDEBUG
    #define gnTrace(data, fmt, ...) gnLogger_log(&data, gnLogTrace, NULL, 0, fmt, ##__VA_ARGS__)
    #define gnDebug(data, fmt, ...) gnLogger_log(&data, gnLogDebug, NULL, 0, fmt, ##__VA_ARGS__)
    #define gnInfo(data, fmt, ...) gnLogger_log(&data, gnLogInfo,  NULL, 0, fmt, ##__VA_ARGS__)
    #define gnWarn(data, fmt, ...) gnLogger_log(&data, gnLogWarn,  NULL, 0, fmt, ##__VA_ARGS__)
    #define gnError(data, fmt, ...) gnLogger_log(&data, gnLogError, NULL, 0, fmt, ##__VA_ARGS__)
    #define gnFatal(data, fmt, ...) gnLogger_log(&data, gnLogFatal, NULL, 0, fmt, ##__VA_ARGS__)
#else
    #define gnTrace(data, fmt, ...) gnLogger_log(&data, gnLogTrace, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define gnDebug(data, fmt, ...) gnLogger_log(&data, gnLogDebug, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define gnInfo(data, fmt, ...) gnLogger_log(&data, gnLogInfo,  __FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define gnWarn(data, fmt, ...) gnLogger_log(&data, gnLogWarn,  __FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define gnError(data, fmt, ...) gnLogger_log(&data, gnLogError, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define gnFatal(data, fmt, ...) gnLogger_log(&data, gnLogFatal, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#endif /* KNDEBUG */

#endif /* KRONKNET_LOGGER_H */
