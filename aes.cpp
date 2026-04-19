#include "aes.h"
sc_uint<8> aes::sbox(sc_uint<8> n)
{
    sc_uint<16> x;
    if (n == 0)
        x = 0;
    else
    {
        sc_uint<16> r0 = 283, r1 = n, t0 = 0, t1 = 1;
        while (r1 != 1)
        {
            int deg0 = -1, deg1 = -1;
            for (sc_uint<16> r0t = r0; r0t > 0; r0t >>= 1)
                deg0++;
            for (sc_uint<16> r1t = r1; r1t > 0; r1t >>= 1)
                deg1++;
            int shift = deg0 - deg1;
            if (shift < 0)
            {
                sc_uint<16> tmp;
                tmp = r0;
                r0 = r1;
                r1 = tmp;
                tmp = t0;
                t0 = t1;
                t1 = tmp;
                shift = -shift;
            }
            r0 ^= (r1 << shift);
            t0 ^= (t1 << shift);
        }
        x = t1 & 255;
    }
    sc_uint<8> y = 0;
    for (int i = 0; i < 8; i++)
    {
        bool bit = ((x >> i) & 1) ^ ((x >> ((i + 4) % 8)) & 1) ^ ((x >> ((i + 5) % 8)) & 1) ^ ((x >> ((i + 6) % 8)) & 1) ^ ((x >> ((i + 7) % 8)) & 1) ^ ((99 >> i) & 1);
        y |= (bit << i);
    }
    return y;
}

void aes::roundkeygen(int round)
{
    sc_uint<8> roundconst[10] = {1, 2, 4, 8, 16, 32, 64, 128, 27, 54};
    sc_uint<8> w0[4], w1[4], w2[4], w3[4];
    for (int i=0;i<4;i++) 
    {
        w0[i]=roundkey[i][0];
        w1[i]=roundkey[i][1];
        w2[i]=roundkey[i][2];
        w3[i]=roundkey[i][3];
    }

    sc_uint<8> temp = w3[0];
    w3[0] = w3[1];
    w3[1] = w3[2];
    w3[2] = w3[3];
    w3[3] = temp;

    for (int i = 0; i < 4; i++)
        w3[i] = sbox(w3[i]);
    w3[0] ^= roundconst[round];

    sc_uint<8> w4[4], w5[4], w6[4], w7[4];
    for (int i = 0; i < 4; i++)
    {
        w4[i] = w3[i] ^ w0[i];
        w5[i] = w4[i] ^ w1[i];
        w6[i] = w5[i] ^ w2[i];
        w7[i] = w6[i] ^ roundkey[i][3];
    }

    for (int i = 0; i < 4; i++)
    {
        roundkey[i][0] = w4[i];
        roundkey[i][1] = w5[i];
        roundkey[i][2] = w6[i];
        roundkey[i][3] = w7[i];
    }
}

void aes::addRoundKey()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] ^= roundkey[i][j];
}

void aes::subBytes()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] = sbox(state[i][j]);
}

void aes::shiftRows()
{
    sc_uint<8> t = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = t;

    t = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = t;

    t = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = t;

    t = state[3][0];
    state[3][0] = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = t;
}

void aes::mixColumns()
{
    sc_uint<8> A[4][4] = {{2, 3, 1, 1}, {1, 2, 3, 1}, {1, 1, 2, 3}, {3, 1, 1, 2}};
    sc_uint<8> C[4][4];
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            sc_uint<8> sum = 0;
            for (int k = 0; k < 4; k++)
            {
                sc_uint<8> res = 0;
                if (A[i][k] == 1)
                    res = state[k][j];
                else if (A[i][k] == 2)
                {
                    res = (state[k][j] << 1) & 255;
                    if (state[k][j] >= 128)
                        res ^= 0x1B;
                }
                else if (A[i][k]==3)
                {
                    sc_uint<8> res2 = (state[k][j] << 1) & 255;
                    if (state[k][j] >= 128)
                        res2 ^= 0x1B;
                    res = res2 ^ state[k][j];
                }
                sum ^= res;
            }
            C[i][j] = sum;
        }
    }
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] = C[i][j];
}

void aes::process()
{
    while (true)
    {
        wait();
        if (start.read() == 1)
        {
            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    state[i][j] = state_in[i][j].read();
                    roundkey[i][j] = key_in[i][j].read();
                }
            }
            addRoundKey();
            for (int round = 0; round < 10; round++)
            {
                wait();
                subBytes();
                shiftRows();
                if (round != 9)
                    mixColumns();
                roundkeygen(round);
                addRoundKey();
            }
            wait();
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    state_out[i][j].write(state[i][j]);
            done.write(1);
        }
    }
}