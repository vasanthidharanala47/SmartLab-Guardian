// Write 8 bits (1 byte) at the specified starting bit position
#define WRITEBYTE(WORD,STARTBIT,BYTE)\
        WORD=((WORD&~(0XFF<<STARTBIT))|(BYTE<<STARTBIT))
// Read a single bit from the specified bit position
// Returns either 0 or 1
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)
// Set the specified bit to 1
// Other bits remain unchanged
#define SETBIT(WORD,BIT) WORD|=(1<<BIT)
// Write 4 bits (1 nibble) at the specified starting bit position
#define WRITENIBBLE(WORD,STARTBIT,NIBBLE)\
        WORD=((WORD&~(0XF<<STARTBIT))|(NIBBLE<<STARTBIT))
// Read 4 bits (one nibble) from the specified starting bit position
#define READNIBBLE(WORD,STARTBIT) ((WORD>>STARTBIT)&0XF)


