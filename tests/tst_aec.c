/* This is a test for the NCEPLIBS-g2c project. This test is for
 * the AEC compression functions.
 *
 * Eric Engle 10/18/23
 */

#include "grib2_int.h"
#include <stdio.h>
#include <stdlib.h>

#define DATA_LEN 4
#define PACKED_LEN 80
#define EPSILON .0001

/* The following is determined from summing the libaec constants
 *     AEC_DATA_SIGNED | AEC_DATA_PREPROCESS | AEC_DATA_MSB
 * Here we use the value so we don't have to include libaec.h. */
#define CCSDS_FLAGS 13

/* AEC_DATA_3BYTE | AEC_DATA_PREPROCESS | AEC_DATA_MSB, the flags
 * ecCodes writes by default, and the same without AEC_DATA_3BYTE. */
#define CCSDS_FLAGS_3BYTE 14
#define CCSDS_FLAGS_4BYTE 12

/* Number of values in the 17 to 24 bit test. */
#define NDPTS_24BIT 64

int
main()
{
    printf("Testing AEC Compression functions...\n");
    printf("Testing enc_aec() and dec_aec() calls...");
    {
        unsigned char data[4] = {1, 2, 3, 4};
        unsigned char cout[200];
        g2int nbits = 32;
        g2int datalen;
        g2int *aeclen;
        g2int ccsds_flags;
        g2int ccsds_block_size;
        g2int ccsds_rsi;
        unsigned char *databuf;
        unsigned char *aecbuf;

        int i, ret;

        databuf = data;
        aecbuf = cout;

        datalen = sizeof(data) / sizeof(data[0]);
        aeclen = (g2int *)(sizeof(cout) / sizeof(cout[0]));

        /* Set AEC parameters. */
        ccsds_flags = CCSDS_FLAGS;
        ccsds_block_size = 16;
        ccsds_rsi = 128;

        /* Encode some data. */
        ret = enc_aec(databuf, datalen, nbits, ccsds_flags, ccsds_block_size,
                      ccsds_rsi, aecbuf, aeclen);
        if (ret < 0)
            return G2C_ERROR;

        /* Now decode it. */
        ret = dec_aec(aecbuf, (g2int)aeclen, nbits, ccsds_flags, ccsds_block_size,
                      ccsds_rsi, cout, datalen);
        if (ret < 0)
        {
            return G2C_ERROR;
        }

        for (i = 0; i < datalen; i++)
            //printf("%g %g\n",cout[i], data[i]);
            if (cout[i] != data[i])
                return G2C_ERROR;
    }
    printf("ok!\n");
    printf("Testing aecpack()/aecunpack() calls...");
    {
        g2int width = 2, height = 2;
        g2int ndpts = DATA_LEN, len = PACKED_LEN;
        float fld[DATA_LEN] = {1.0, 2.0, 3.0, 4.0};
        float fld_in[DATA_LEN];
        unsigned char cpack[PACKED_LEN];
        g2int lcpack;
        g2int idrstmpl[8] = {0, 1, 1, 0, 0, 0, 16, 128};
        int i, ret;

        idrstmpl[5] = CCSDS_FLAGS;

        /* Pack the data. */
        aecpack(fld, width, height, idrstmpl, cpack, &lcpack);

        /* Unpack the data. */
        ret = aecunpack(cpack, len, idrstmpl, ndpts, fld_in);
        if (ret < 0)
            return G2C_ERROR;

        for (i = 0; i < DATA_LEN; i++)
        {
            //printf("%g %g\n",fld[i], fld_in[i]);
            if (abs(fld[i] - fld_in[i]) >= EPSILON)
                return G2C_ERROR;
        }
    }
    printf("ok!\n");
    printf("Testing g2c_aecpackd()/g2c_aecunpackd() calls with constant data...");
    {
        size_t height = 2, width = 2;
        size_t ndpts = DATA_LEN, len = PACKED_LEN;
        double fld[DATA_LEN] = {1.0, 1.0, 1.0, 1.0};
        double fld_in[DATA_LEN];
        unsigned char cpack[PACKED_LEN];
        size_t lcpack;
        g2int idrstmpl[8] = {0, 1, 1, 0, 0, 0, 16, 128};
        int i, ret;

        idrstmpl[5] = CCSDS_FLAGS;

        /* Pack the data. */
        g2c_aecpackd(fld, width, height, (int *)idrstmpl, cpack, &lcpack);

        /* Unpack the data. */
        ret = g2c_aecunpackd(cpack, len, (int *)idrstmpl, ndpts, fld_in);
        if (ret < 0)
            return G2C_ERROR;

        for (i = 0; i < DATA_LEN; i++)
        {
            /* printf("%g %g\n", fld[i], fld_in[i]); */
            if (abs(fld[i] - fld_in[i]) >= EPSILON)
                return G2C_ERROR;
        }
    }
    printf("ok!\n");
    printf("Testing g2c_aecpackd()/g2c_aecunpackd() calls with data...");
    {
        size_t height = 2, width = 2;
        size_t ndpts = DATA_LEN, len = PACKED_LEN;
        double fld[DATA_LEN] = {1.0, 2.0, 3.0, 4.0};
        double fld_in[DATA_LEN];
        unsigned char cpack[PACKED_LEN];
        size_t lcpack;
        g2int idrstmpl[8] = {0, 1, 1, 0, 0, 0, 16, 128};
        int i, ret;

        idrstmpl[5] = CCSDS_FLAGS;

        /* Pack the data. */
        g2c_aecpackd(fld, width, height, (int *)idrstmpl, cpack, &lcpack);

        /* Unpack the data. */
        ret = g2c_aecunpackd(cpack, len, (int *)idrstmpl, ndpts, fld_in);
        if (ret < 0)
            return G2C_ERROR;

        for (i = 0; i < DATA_LEN; i++)
        {
            /* printf("%g %g\n", fld[i], fld_in[i]); */
            if (abs(fld[i] - fld_in[i]) >= EPSILON)
                return G2C_ERROR;
        }
    }
    printf("ok!\n");
    printf("Testing g2c_enc_aec()/g2c_dec_aec() call...");
    {
        unsigned char data[4] = {1, 2, 3, 4};
        unsigned char cout[200];
        int nbits = 32;
        int datalen = 4;
        int aeclen = 200;
        int ccsds_flags;
        int ccsds_block_size;
        int ccsds_rsi;
        unsigned char *databuf;
        unsigned char *aecbuf;

        int i, ret;

        databuf = data;
        aecbuf = cout;

        ccsds_flags = CCSDS_FLAGS;
        ccsds_block_size = 16;
        ccsds_rsi = 128;

        /* Encode some data. */
        ret = g2c_enc_aec(databuf, datalen, nbits, ccsds_flags, ccsds_block_size,
                          ccsds_rsi, aecbuf, &aeclen);
        if (ret < 0)
            return G2C_ERROR;

        /* Now decode it. */
        ret = g2c_dec_aec(aecbuf, aeclen, nbits, ccsds_flags, ccsds_block_size,
                          ccsds_rsi, cout, datalen);
        if (ret < 0)
            return G2C_ERROR;

        for (i = 0; i < datalen; i++)
            if (cout[i] != data[i])
                return G2C_ERROR;
    }
    printf("ok!\n");
    printf("Testing aecunpack()/g2c_aecunpackd() with 17 and 24 bit data...");
    {
        /* libaec stores 17 to 24 bit samples in 4 bytes, or in 3
         * bytes when AEC_DATA_3BYTE is set. ecCodes sets that flag
         * by default, so GRIB2 messages it writes with more than 16
         * bits per value rely on the decoder honoring it. See
         * https://github.com/NOAA-EMC/NCEPLIBS-g2c/issues/617. */
        int flags_list[2] = {CCSDS_FLAGS_3BYTE, CCSDS_FLAGS_4BYTE};
        int nbits_list[2] = {17, 24};
        int f, n;

        for (f = 0; f < 2; f++)
        {
            for (n = 0; n < 2; n++)
            {
                int flags = flags_list[f];
                int nbits = nbits_list[n];
                int nbytes = (flags == CCSDS_FLAGS_3BYTE) ? 3 : 4;
                g2int maxval = (1L << nbits) - 1;
                unsigned char data[NDPTS_24BIT * 4];
                unsigned char aecbuf[NDPTS_24BIT * 4 + 64];
                int aeclen = sizeof(aecbuf);
                g2int ival[NDPTS_24BIT];
                float ffld[NDPTS_24BIT];
                double dfld[NDPTS_24BIT];
                g2int idrstmpl[8] = {0, 0, 0, 0, 0, 0, 32, 128};
                int idrstmpl4[8];
                int i, b, ret;

                /* Make values that use all nbits, and store each one
                 * big-endian in nbytes, as libaec expects with
                 * AEC_DATA_MSB. */
                for (i = 0; i < NDPTS_24BIT; i++)
                {
                    ival[i] = (i == NDPTS_24BIT - 1) ? maxval : ((g2int)i * 262147) & maxval;
                    for (b = 0; b < nbytes; b++)
                        data[nbytes * i + b] = (ival[i] >> (8 * (nbytes - 1 - b))) & 0xff;
                }

                /* AEC encode the samples. */
                ret = g2c_enc_aec(data, nbytes * NDPTS_24BIT, nbits, flags, 32, 128,
                                  aecbuf, &aeclen);
                if (ret <= 0)
                    return G2C_ERROR;
                aeclen = ret;

                /* With a reference value of 0 and binary and decimal
                 * scale factors of 0, the unpacked values equal the
                 * original integers. */
                idrstmpl[3] = nbits;
                idrstmpl[5] = flags;

                /* Unpack with the original API into floats. */
                ret = aecunpack(aecbuf, aeclen, idrstmpl, NDPTS_24BIT, ffld);
                if (ret)
                    return G2C_ERROR;
                for (i = 0; i < NDPTS_24BIT; i++)
                    if (ffld[i] != (float)ival[i])
                        return G2C_ERROR;

                /* Unpack with the g2c_ API into doubles. */
                for (i = 0; i < 8; i++)
                    idrstmpl4[i] = (int)idrstmpl[i];
                ret = g2c_aecunpackd(aecbuf, aeclen, idrstmpl4, NDPTS_24BIT, dfld);
                if (ret)
                    return G2C_ERROR;
                for (i = 0; i < NDPTS_24BIT; i++)
                    if (dfld[i] != (double)ival[i])
                        return G2C_ERROR;
            }
        }
    }
    printf("ok!\n");
    printf("SUCCESS!\n");
    return 0;
}
