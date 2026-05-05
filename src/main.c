#include <stdio.h> //fopen, fread, fwrite, fclose, fprintf, perror
#include <stdlib.h> //malloc, free, exit
#include <stdint.h> //uint8_t, size_t
#include <string.h> //strcmp (for parsing mode argument)
#include <stdbool.h> //bool for flags
#include "../include/deflate.h" //deflate_compress, deflate_decompress, DeflateResult


void print_usage()
{
    fprintf(stderr, "Usage: CZIP <mode> <input_file> \n");
    fprintf(stderr, "Modes:\n");
    fprintf(stderr, "  -c, --compress   Compress the input file\n");
    fprintf(stderr, "  -d, --decompress Decompress the input file\n");
}

int read_file(const char *filename, DeflateStream *stream)
{  
        FILE *file = fopen(filename, "rb");
        if(!file)
        {
            perror("Failed to open the file");
            return EXIT_FAILURE;
        }
        fseek(file, 0, SEEK_END);
        long size = ftell(file);
        if(size < 0)
        {
            perror("ftell failed");
            fclose(file);
            return EXIT_FAILURE;
        }
        stream->in_len = (size_t)size;
        if(stream->in_len == 0)
        {
            fprintf(stderr, "Input file is empty\n");
            fclose(file);
            return EXIT_FAILURE;
        }
        fseek(file, 0, SEEK_SET);
        stream->in_buf = malloc(stream->in_len);
        if(!stream->in_buf)
        {
            perror("Failed to allocate memory for input file");
            fclose(file);
            return EXIT_FAILURE;
        }
        if(fread(stream->in_buf, 1, stream->in_len, file) != stream->in_len)
        {
            perror("Failed to read input file");
            free(stream->in_buf);
            fclose(file);
            return EXIT_FAILURE;
        }
        fclose(file);
        return EXIT_SUCCESS;
        
        
}

int write_file(const char *filename, DeflateStream *stream)
{
    FILE *file = fopen(filename,"wb");
    if(!file)
    {
        perror("Failed to open outputfile");
        return EXIT_FAILURE; 
    }
    if(fwrite(stream->out_buf,1,stream->out_pos,file) != stream->out_pos)
    {
        perror("Failed to write output file");
        fclose(file);
        return EXIT_FAILURE;
    }
    fclose(file);
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        print_usage();
        return EXIT_FAILURE;
    }

    DeflateStream stream = {0};
    stream.in_pos = 0;
    stream.out_pos = 0;
    DeflateResult res;

    //read file
    if(read_file(argv[2],&stream) != EXIT_SUCCESS)
    {
        return EXIT_FAILURE;
    }

    //allocate output buffer
    stream.out_len = stream.in_len*2;
    stream.out_buf = malloc(stream.out_len);

    if(!stream.out_buf)
    {
        perror("Failed to allocate output buffer");
        free(stream.in_buf);
        return EXIT_FAILURE;
    }

    //mode selection
    if(strcmp(argv[1],"-c") == 0 || strcmp(argv[1],"--compress") == 0)
    {
        res = deflate_compress(&stream);
    }
    else if(strcmp(argv[1],"-d") == 0 || strcmp(argv[1],"--decompress") == 0)
    {
        res = deflate_decompress(&stream);
    }
    else
    {
        print_usage();
        return EXIT_FAILURE;
    }

    if(res != DEFLATE_OK)
    {
        fprintf(stderr,"Deflate operation failed (code = %d)\n",res);
        free(stream.in_buf);
        free(stream.out_buf);
        return EXIT_FAILURE;
    }

    //write output
    if(write_file("output.bin",&stream) != EXIT_SUCCESS)
    {
        free(stream.in_buf);
        free(stream.out_buf);
        return EXIT_FAILURE;
    }

    //cleaning 
    free(stream.in_buf);
    free(stream.out_buf);


    return EXIT_SUCCESS;

}