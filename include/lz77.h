#ifndef LZ77_H
#define LZ77_H

#include <stdint.h>
#include <stddef.h>
#include "deflate.h"

typedef enum
{
    LZ77_LITERAL,
    LZ77_MATCH
}LZ77TokenType;

typedef struct
{
    LZ77TokenType type;

    union
    {
        uint8_t literal;
        
        struct
        {
            uint16_t length; //3-258
            uint16_t distance;//1-32768
        }match;
    }data;
}LZ77Token;


size_t lz77_compress(const uint8_t *input, size_t input_len, LZ77Token *output, size_t max_tokens);

size_t lz77_find_match(const uint8_t *data, size_t input_len, size_t pos, size_t window_start, size_t *best_length, size_t *best_distance);


#endif