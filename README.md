# FPGA Learning Workflow (Verilog + C++ Testbench + Waveforms)

This guide shows a **repeatable workflow** to:

1. Write a **Verilog module**
2. Write a **C++ testbench**
3. **Compile with Verilator**
4. **Run simulation**
5. **View waveforms in GTKWave**

This works on **Ubuntu 24 Linux** and does **not require an FPGA card**.

---

# 1. Install Required Tools

Run once.

```bash
sudo apt update
sudo apt install -y build-essential verilator gtkwave git
```

Check installation:

```bash
verilator --version
gtkwave --version
```

---

# 2. Create FPGA Workspace

Project structure:

```
fpga-lab/
├── rtl/        # Verilog modules
├── tb/         # C++ testbenches
├── sim/        # verilator generated files
└── waves/      # waveform outputs
```

---

# 3. Create First Verilog Module

Create file:

```bash
nano rtl/pipeline.v
```

Write:

```verilog
module pipeline(
    input clk,
    input [31:0] in_data,
    output reg [31:0] out_data
);

always @(posedge clk)
begin
    out_data <= in_data;
end

endmodule
```

Save and exit.

---

# 4. Create C++ Testbench

Create file:

```bash
nano tb/tb_pipeline.cpp
```

Write:

```cpp
#include "Vpipeline.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

int main() {

    Verilated::traceEverOn(true);

    Vpipeline* top = new Vpipeline;

    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);

    tfp->open("waves/pipeline.vcd");

    for(int i = 0; i < 20; i++)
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

    return 0;
}
```

Save and exit.

---

# 5. Compile Verilog With Verilator

Run from project root:

```bash
verilator --cc rtl/pipeline.v \
--exe tb/tb_pipeline.cpp \
--trace \
--Mdir sim
```

This generates simulation code inside:

```
sim/
```

---

# 6. Build the Simulator

```bash
make -C sim -f Vpipeline.mk
```

This creates the executable:

```
sim/Vpipeline
```

---

# 7. Run Simulation

```bash
./sim/Vpipeline
```

This generates waveform file:

```
waves/pipeline.vcd
```

---

# 8. View Waveforms

Open waveform viewer:

```bash
gtkwave waves/pipeline.vcd
```

Inside GTKWave add signals:

```
clk
in_data
out_data
```

You will see signal changes across clock cycles.

---

# 9. Typical Learning Loop

Follow this workflow for every FPGA concept.

```
Write Verilog
     ↓
Write C++ testbench
     ↓
Compile with Verilator
     ↓
Run simulation
     ↓
Inspect waveform
     ↓
Fix / modify design
```

---

# 10. Example Modules To Practice

Create separate Verilog modules for:

### Basic Logic

```
adder
comparator
multiplexer
```

### Sequential Logic

```
register
counter
shift register
```

### FPGA Concepts

```
FIFO
state machine
pipeline stages
packet parser
```

---

# 11. Useful Debug Commands

Check project structure:

```bash
tree
```

Clean simulation files:

```bash
rm -rf sim/*
```

List waveforms:

```bash
ls waves
```

---

# 12. Re-running Simulation After Changes

If you modify Verilog or testbench:

```
1. Delete old build
2. Re-run verilator
3. Rebuild simulator
4. Run again
```

Commands:

```bash
rm -rf sim/*

verilator --cc rtl/pipeline.v \
--exe tb/tb_pipeline.cpp \
--trace \
--Mdir sim

make -C sim -f Vpipeline.mk

./sim/Vpipeline
```

---

# 13. Result

You now have a **local FPGA development workflow**:

```
Verilog RTL
     ↓
Verilator
     ↓
C++ Simulator
     ↓
Run simulation
     ↓
Generate VCD waveform
     ↓
GTKWave debugging
```

This is the **standard workflow used in FPGA development and hardware verification**.
