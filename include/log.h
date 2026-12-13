#ifndef _LOG_H_
#define _LOG_H_
#include <Arduino.h>

String _log = "";

// Contador de escritura de logs
long int log_write_counter = 0;

// xSemaphoreHandle mutex_log_write;

// Función para escribir un mensaje en el log
void write_log(String data)
{
    String line;

    if (_log.length() < 2000)
    {
        line = (String)log_write_counter + " - " + (String)millis() + " ms - " + data + "\n";
        _log.concat(line);
    }
    else
    {
        _log.remove(0);
    }
    log_write_counter++;
}

String read_log()
{

    return _log;
}

#endif //_LOG_H_