#include "../include/lz77.h"


size_t lz77_compress(const uint8_t *input, size_t input_len, LZ77Token *output, size_t max_tokens)
{
    size_t pos = 0;
    size_t token_count = 0;

    while(pos<input_len)
    {
        if(token_count >= max_tokens)
        {
            return token_count;
        }
        size_t window_start = (pos > DEFLATE_WINDOW_SIZE) ? pos - DEFLATE_WINDOW_SIZE : 0;
        
        size_t best_length = 0;
        size_t best_distance = 0;

        lz77_find_match(input,input_len, pos, window_start, &best_length, &best_distance);

        if(best_length >= DEFLATE_MIN_MATCH)
        {
            output[token_count].type = LZ77_MATCH;
            output[token_count].data.match.length = (uint16_t)best_length;
            output[token_count].data.match.distance = (uint16_t)best_distance;
            
            token_count++;
            pos += best_length;
        }
        else
        {
            output[token_count].type = LZ77_LITERAL;
            output[token_count].data.literal = input[pos];
            
            token_count++;
            pos += 1;
        }
    }
    return token_count;
}

size_t lz77_find_match(const uint8_t *data,size_t input_len, size_t pos, size_t window_start, size_t *best_length, size_t *best_distance)
{
    *best_length = 0;
    *best_distance = 0;

    //no match possible if pos is 0
    if(pos == 0)
        return 0;
    
    for(size_t i = pos; i-- > window_start;)
    {
        size_t match_pos = i;
        size_t length = 0;

        if(data[match_pos] == data[pos])
            continue;
        
        while(length<DEFLATE_MAX_MATCH && (pos + length)<input_len && (match_pos + length)<input_len && data[match_pos + length] == data[pos + length])
        {
            length++;
        }
        if(length > *best_length)
        {
            *best_length = length;
            *best_distance = pos - match_pos;

            if(*best_length == DEFLATE_MAX_MATCH)
                break;
            
            
        }
    }
    if(*best_length < DEFLATE_MIN_MATCH)
    {
        *best_length = 0;
        *best_distance = 0;
    }

    return *best_length;
}