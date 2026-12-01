# AC Circuit Power Analyzer

A small C program that analyzes single-phase AC circuit measurements from the
"AC circuit power measurement" lab (figure 10-2). It computes the power factor,
phase angle, impedance components, reactive power, and the relative error of
the measured voltage against the vector sum of the component voltages.

## Features

- Power factor `cos(φ) = P / (U·I)` with safety clamping
- Phase angle `φ = acos(cos φ)`
- Impedance `Z = U / I`, resistance `R = P / I²`, reactance `X = √(Z² − R²)`
- Apparent power `S = U·I` and reactive power `Q = √(S² − P²)`
- Theoretical voltage `U_calc = √(UR² + UL²)` and relative error

## Files

| File      | Description                          |
|-----------|--------------------------------------|
| `main.c`  | Full source code (C99)               |
| `Makefile`| Optional build helper                |

## Build

Using GCC / MinGW / Clang:

```bash
gcc main.c -o acpower -lm
```

Or simply:

```bash
make
```

On Windows with MSVC:

```bat
cl main.c
```

## Run

```bash
./acpower
```

Then enter the five measured values when prompted:

```
Total voltage   U   (V) : 210.6
Resistor volt.  UR  (V) : 164.9
Inductor volt.  UL  (V) : 137.4
Current         I   (A) : 1.2
Active power    P   (W) : 180
```

The program prints a formatted analysis report with all computed quantities.

## Example output

```
+-------------------------------+
|        ANALYSIS RESULT        |
+-------------------------------+
  Power factor  cos(phi) :   0.7143
  Phase angle       phi  :    44.42 deg
  Impedance            Z  :   175.500 ohm
  Resistance           R  :   125.000 ohm
  Reactance            X  :   123.19 ohm
  Apparent power       S  :   252.720 VA
  Reactive power       Q  :   177.24 var
  Calculated voltage Uc  :   214.64 V
  Relative error        :     1.92 %
+-------------------------------+
```

## License

MIT
