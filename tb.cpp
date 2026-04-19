#include <systemc>
#include "aes.h"
#include <stdio.h>

using namespace std;
using namespace sc_core;
using namespace sc_dt;

int sc_main(int argc, char *argv[])
{
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> start, rst;
    sc_signal<bool> done;
    sc_signal<sc_uint<8>> state_in[4][4];
    sc_signal<sc_uint<8>> key_in[4][4];
    sc_signal<sc_uint<8>> state_out[4][4];
	
  sc_trace_file *tf = sc_create_vcd_trace_file("dump.vcd");

  // Trace scalar signals
  sc_trace(tf, clk, "clk");
  sc_trace(tf, start, "start");
  sc_trace(tf, rst, "rst");
  sc_trace(tf, done, "done");

  // Trace 2D arrays (flatten with names)
  for (int i = 0; i < 4; i++)
  {
      for (int j = 0; j < 4; j++)
      {
          std::string s_in = "state_in_" + std::to_string(i) + "_" + std::to_string(j);
          std::string k_in = "key_in_" + std::to_string(i) + "_" + std::to_string(j);
          std::string s_out = "state_out_" + std::to_string(i) + "_" + std::to_string(j);

          sc_trace(tf, state_in[i][j], s_in);
          sc_trace(tf, key_in[i][j], k_in);
          sc_trace(tf, state_out[i][j], s_out);
      }
  }
  
    aes dut("aes");
    dut.clk(clk);
    dut.start(start);
    dut.rst(rst);
    dut.done(done);

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            dut.state_in[i][j](state_in[i][j]);
            dut.key_in[i][j](key_in[i][j]);
            dut.state_out[i][j](state_out[i][j]);
        }
    }

    int state[4][4]={{0x54,0x4F,0x4E,0x20},{0x77,0x6E,0x69,0x54},{0x6F,0x65,0x6E,0x77},{0x20,0x20,0x65,0x6F}};
    int key[4][4]={{0x54,0x73,0x20,0x67},{0x68,0x20,0x4B,0x20},{0x61,0x6D,0x75,0x46},{0x74,0x79,0x6E,0x75}};

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            state_in[i][j] = state[i][j];
            key_in[i][j] = key[i][j];
        }
    }

    start = 0;
    rst = 1;
    sc_start(5, SC_NS);

    rst = 0;
    sc_start(5, SC_NS);

    start = 1;

    while (done.read() == 0)
        sc_start(1, SC_NS);
	
    sc_start(5, SC_NS);
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
            cout << hex <<state_out[j][i].read() << " ";
        cout << endl;
    }
  
  	sc_close_vcd_trace_file(tf);
    return 0;
}