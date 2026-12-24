// RC5 remote control function.
// Takes a 32-bit value as input, typically used for RC5 control operations.
void RC5_CONTROL(u32);

// Receives and decodes an RC5 infrared signal.
// address: Pointer to store the 5-bit device address.
// command: Pointer to store the 6-bit command.
// toggle: Pointer to store the toggle bit (indicates a new key press).
unsigned char RC5_Receive(u32 *address,
                          u32 *command,
                          u32 *toggle);

// Waits until the RC5 receiver signal reaches the idle state.
static void WaitIdle(void);

// Waits for the signal to reach the specified logic level.
// lvl: Expected logic level (0 or 1).
// max_us: Maximum time to wait, in microseconds.
// Returns the detected signal level/status.
static u8 WaitEdge(u32 lvl, u32 max_us);

// Identifies the received RC5 key using its address, command and toggle values.
// address: Pointer to store the received device address.
// command: Pointer to store the received command.
// toggle: Pointer to store the received toggle bit.
// Returns a signed 32-bit result indicating the key status or result.
s32 RC5_KEY(u32 *address, u32 *command, u32 *toggle);