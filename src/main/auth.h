#ifndef AUTH_H
#define AUTH_H

void auth_init();                          // loads PIN hash from NVS
bool auth_check_pin(const char* input);    // returns true if PIN matches

#endif