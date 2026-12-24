// RC5 receiver input pin configuration

#define RC5_PIN  ((IO0PIN >> TSOP_PIN) & 1) // Reads the TSOP receiver pin state.
                                           // Shifts the selected pin bit to bit position 0.
                                           // '& 1' extracts only that bit (0 or 1).

#define RC5_T   1778                       // Full RC5 bit duration in microseconds (1778 us).

#define RC5_H   889                        // Half RC5 bit duration in microseconds (889 us).
                                           // Used for half-bit timing during signal decoding.

#define RC5_Q   444                        // Quarter RC5 bit duration in microseconds (444 us).
                                           // Used for timing and edge detection.

#define STEP_US 20                         // Polling interval in microseconds while waiting for a signal edge.

#define TSOP_PIN 20                        // TSOP infrared receiver output is connected to P0.20.