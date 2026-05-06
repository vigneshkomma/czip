#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdint.h>
#include <stddef.h>

//===============
// Constants
//===============

#define HUFFMAN_MAX_SYMBOLS 286 //literal length (0-285)
#define HUFFMAN_MAX_DISTANCE 30 //distance codes

//===============
// Structures
//===============

typedef struct
{
    uint16_t code; //bit pattern
    uint8_t length;//no of bits
}HuffmanCode;


typedef struct HuffmanNode
{
    uint32_t freq;
    int symbol;

    struct HuffmanNode *left;
    struct HuffmanNode *right;
}HuffmanNode;


//===============
// API
//===============


//Build frequency table

void huffman_build_frequency(const uint16_t *symbols, size_t count, uint32_t *freq, size_t max_symbols);

//Build Huffman tree

HuffmanNode* huffman_build_tree(uint32_t *freq, size_t max_symbols);

//Generate codes from tree

void huffman_generate_codes(HuffmanNode* root, HuffmanCode* codes, uint16_t code, uint8_t length);

//free tree memory
void huffman_free_tree(HuffmanNode* root);

//Encode symbols into bit stream
size_t huffman_encode(const uint16_t* symbols, size_t count, HuffmanCode* codes, uint8_t *out_buf, size_t out_size);




















#endif