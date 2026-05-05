#ifndef DEFLATE_H
#define DEFLATE_H

#include <stdint.h>
#include <stddef.h>

// ================
// Result codes
// ================

typedef enum{
    DEFLATE_OK = 0,
    DEFLATE_ERR_NOMEM, //malloc failed (default to 1)
    DEFLATE_ERR_INPUT, //null pointer or zero length input (default to 2)
    DEFLATE_ERR_OVERFLOW, //output buffer too small (default to 3)
    DEFLATE_ERR_CORRUPT //bad data during decompression (default to 4)
}DeflateResult;

// ================
// Constants
// ================

#define DEFLATE_MAX_MATCH 258 //maximum LZ77 match length (258, per spec)
#define DEFLATE_MIN_MATCH 3 //minimum LZ77 match length (3, per spec)
#define DEFLATE_WINDOW_SIZE 32768 //LZ77 window size (32768, per spec)

// ================
// Stream 
// ================


typedef struct{
    uint8_t *in_buf; //input buffer
    size_t in_len; //total input buffer length
    size_t in_pos; //current read position in input buffer
    uint8_t *out_buf; //pointer to output buffer (must be pre-allocated by caller)
    size_t out_len; //total output buffer length
    size_t out_pos; //current write position in output buffer
}DeflateStream;


// ================
// API
// ================

DeflateResult deflate_compress(DeflateStream *stream);                                                                                                                                                                                                                                                                   
DeflateResult deflate_decompress(DeflateStream *stream);
                                                                                                






#endif