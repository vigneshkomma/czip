#include "deflate.h"
#include "lz77.h"
#include "huffman.h"
#include <stdlib.h> //malloc, free
#include <string.h> //memcpy
#include <stdint.h> //uint8_t, size_t

// =============
// Internal functions
// =============

static DeflateResult stream_init(DeflateStream *stream)
{
    if(!stream)
        return DEFLATE_ERR_INPUT;
    
    stream->in_pos = 0;
    stream->out_pos = 0;
    return DEFLATE_OK;

}

static DeflateResult deflate_compress_block(DeflateStream *stream)
{
    if(!stream || !stream->in_buf || !stream->out_buf)
        return DEFLATE_ERR_INPUT;
    //allocate token buffer (worst case: every byte is a literal)
    size_t max_tokens = stream->in_len;
    LZ77Token *tokens = malloc(max_tokens * sizeof(LZ77Token));
    if(!tokens)
        return DEFLATE_ERR_NOMEM;
    
    //run lz77
    size_t token_count = lz77_compress(stream->in_buf, stream->in_len, tokens, max_tokens);

    //serialize tokens into output buffer 
    for(size_t i = 0; i < token_count; i++)
    {
        LZ77Token *t = &tokens[i];

        if(stream->out_pos >= stream->out_len)
        {
            free(tokens);
            return DEFLATE_ERR_OVERFLOW;
        }

        if(t->type == LZ77_LITERAL)
        {
            if(stream->out_pos + 2 > stream->out_len)
            {
                free(tokens);
                return DEFLATE_ERR_OVERFLOW;
            }

            stream->out_buf[stream->out_pos++] = 0; //flag for literal
            stream->out_buf[stream->out_pos++] = (uint8_t)(t->data.literal);
        }
        else
        {
            if(stream->out_pos + 5 > stream->out_len)
            {
                free(tokens);
                return DEFLATE_ERR_OVERFLOW;
            }

            stream->out_buf[stream->out_pos++] = 1; //flag for match



            //store length and distance as big-endian
            //length is stored as 2 bytes, length is stored as 2 bytes
            stream->out_buf[stream->out_pos++] = (t->data.match.length >> 8) & 0xFF;
            stream->out_buf[stream->out_pos++] = t->data.match.length & 0xFF;
            //distance is stored as 2 bytes
            stream->out_buf[stream->out_pos++] = (t->data.match.distance >> 8) & 0xFF;
            stream->out_buf[stream->out_pos++] = t->data.match.distance & 0xFF;
        }
    }
    free(tokens);
    return DEFLATE_OK;
}

static DeflateResult deflate_decompress_block(DeflateStream *stream);

// =============
// API
// =============

DeflateResult deflate_compress(DeflateStream *stream)
{
    if(!stream || !stream->in_buf)
        return DEFLATE_ERR_INPUT;
    
    DeflateResult res;

    res = stream_init(stream);
    if(res != DEFLATE_OK)
        return res;
    
    res = deflate_compress_block(stream);
    if(res != DEFLATE_OK)
     return res;
    
    return DEFLATE_OK;
}

DeflateResult deflate_decompress(DeflateStream *stream)
{
    if(!stream || !stream->in_buf)
        return DEFLATE_ERR_INPUT;

    DeflateResult res;

    res = stream_init(stream);
    if(res != DEFLATE_OK)
        return res;

    res = deflate_decompress_block(stream);
    if(res != DEFLATE_OK)
        return res;

    return DEFLATE_OK;
}
