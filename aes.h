#include <systemc>

SC_MODULE(aes)
{
    sc_in<bool> clk, start, rst;
    sc_in<sc_uint<8>> state_in[4][4], key_in[4][4];
    sc_out<sc_uint<8>> state_out[4][4];
    sc_out<bool> done;
    sc_uint<8> state[4][4], roundkey[4][4];

    sc_uint<8> sbox(sc_uint<8>);
    void roundkeygen(int);
    void addRoundKey();
    void subBytes();
    void shiftRows();
    void mixColumns();
    void process();

    SC_CTOR(aes)
    {
        SC_CTHREAD(process, clk.pos());
        reset_signal_is(rst, true);
    }
};
