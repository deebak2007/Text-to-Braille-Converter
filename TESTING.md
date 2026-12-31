# Testing Checklist

## Before powering
- [ ] Confirm signal pins and keypad row/column wiring.
- [ ] Confirm servo supply polarity and common ground.
- [ ] Ensure external servo +5V is not connected to Arduino 5V while Arduino is USB-powered.
- [ ] Check that all tactile rods move freely and do not bind.
- [ ] Confirm LCD I2C address is 0x27 (change source if your module uses another address).

## Functional tests
- [ ] LCD displays the startup message.
- [ ] Key 1 selects A and raises dot 1.
- [ ] Key 2 selects B and raises dots 1 and 2.
- [ ] Key 5 selects E and raises dots 1 and 5.
- [ ] Key D selects N and raises dots 1, 3, 4 and 5.
- [ ] A shared dot remains raised when it is active in consecutive letters.
- [ ] The pattern remains until another mapped key is pressed.

Record only tests actually performed; do not claim unmeasured performance or user validation.
