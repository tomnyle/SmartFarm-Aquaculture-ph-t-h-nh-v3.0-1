#ifndef RELAY_MANAGER_H
#define RELAY_MANAGER_H

#include <stdint.h>
#include "pins.h"

class RelayManager {
public:
    RelayManager();
    void begin();
    bool setRelay(uint8_t index, bool state);
    bool getRelayState(uint8_t index) const;
    void setAllRelays(bool state);
    bool toggleRelay(uint8_t index);
    void printStatus() const;

private:
    uint8_t relayMask;
};

#endif // RELAY_MANAGER_H
