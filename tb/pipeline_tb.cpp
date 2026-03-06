#include "Vpipeline.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

int main() {

    Verilated::traceEverOn(true);

    Vpipeline* top = new Vpipeline;

    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("waves/pipeline.vcd");

    for(int i=0;i<20;i++)
    {
        top->clk = 0;
        top->eval();
        tfp->dump(i*2);

        top->clk = 1;
        top->in_data = i;
        top->eval();
        tfp->dump(i*2+1);
    }

    tfp->close();
    delete top;
}