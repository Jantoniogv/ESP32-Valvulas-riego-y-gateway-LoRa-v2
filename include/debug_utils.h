#ifndef DEBUG_UTILS_H
#define DEBUG_UTILS_H

// Variable global para contar el número de mensajes de depuración
long int debug_counter = 0;

#undef DEBUG_PRINT

#if defined(DEBUG_PLUS)
#define DEBUG_PRINT(str)               \
    Serial.print(millis());            \
    Serial.print(": ");                \
    Serial.print(__PRETTY_FUNCTION__); \
    Serial.print(' ');                 \
    Serial.print(__FILE__);            \
    Serial.print(':');                 \
    Serial.print(__LINE__);            \
    Serial.print(' ');                 \
    Serial.println(str);

#elif defined(DEBUG)
#define DEBUG_PRINT(str) \
    Serial.println(String(++debug_counter) + " - " + String(millis()) + " ms - " + String(str));

#else
#define DEBUG_PRINT(str)
#endif

#endif // DEBUG_UTILS_H