#include "constants.h"

void mp3_player(void)
{
    FILE *f = fopen("/sdcard/nocturne.mp3", "rb");

    if (f == NULL)
    {
        printf("Failed to open MP3 file\n");
        return;
    }

    printf("MP3 file opened successfully\n");

    fseek(f, 0, SEEK_END);
    long size = ftell(f);

    printf("MP3 size = %ld bytes\n", size);

    rewind(f);

    unsigned char header[16];

    fread(header, 1, 16, f);

    uint32_t id3_size =
        ((header[6] & 0x7F) << 21) |
        ((header[7] & 0x7F) << 14) |
        ((header[8] & 0x7F) << 7)  |
        (header[9] & 0x7F);

    printf("ID3 tag size = %lu\n",
           (unsigned long)id3_size);

    printf("MP3 start offset = %lu\n",
           (unsigned long)(id3_size + 10));

    /* Skip ID3 tag */
    fseek(f, id3_size + 10, SEEK_SET);

    int b1;
    int b2;

    while (1)
    {
        b1 = fgetc(f);

        if (b1 == EOF)
        {
            printf("No MPEG frame found\n");
            break;
        }

        b2 = fgetc(f);

        if (b2 == EOF)
        {
            printf("No MPEG frame found\n");
            break;
        }

        /* MPEG sync word */
        if ((b1 == 0xFF) &&
            ((b2 & 0xE0) == 0xE0))
        {
            printf("Found MPEG frame sync: %02X %02X\n",
                   b1, b2);

            long frame_offset = ftell(f) - 2;

            printf("Frame offset = %ld\n",
                   frame_offset);

            unsigned char frame_header[4];

            fseek(f, frame_offset, SEEK_SET);

            fread(frame_header, 1, 4, f);

            printf("Frame Header: %02X %02X %02X %02X\n",
                   frame_header[0],
                   frame_header[1],
                   frame_header[2],
                   frame_header[3]);

            break;
        }

        /* Back up one byte and continue searching */
        fseek(f, -1, SEEK_CUR);
    }

    printf("First 16 bytes:\n");

    for (int i = 0; i < 16; i++)
    {
        printf("%02X ", header[i]);
    }

    printf("\n");

    fclose(f);

    printf("File closed\n");
}