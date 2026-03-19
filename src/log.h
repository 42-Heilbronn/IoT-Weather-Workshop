
#ifndef LOG
    #define LOG(level, msg, ...) Serial.printf("[" level "] " msg "\n" , ##__VA_ARGS__)
#endif
