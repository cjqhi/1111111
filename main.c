/*
 * AC Circuit Power Analyzer
 * =========================
 * A small C program for analyzing single-phase AC circuit measurements.
 * Given the measured total voltage U, resistor voltage UR, inductor voltage UL,
 * current I and active power P, it computes:
 *
 *   - Power factor          cos(phi) = P / (U * I)
 *   - Phase angle           phi = acos(cos(phi))
 *   - Impedance             Z = U / I
 *   - Resistance            R = P / I^2
 *   - Reactance             X = sqrt(Z^2 - R^2)
 *   - Reactive power        Q = sqrt(S^2 - P^2)   (S = U * I)
 *   - Theoretical voltage   U_calc = sqrt(UR^2 + UL^2)
 *   - Relative error        |U_calc - U| / U * 100%
 *
 * This tool was written to support the "AC circuit power measurement" lab
 * (figure 10-2) where a 220 V / 25 W incandescent lamp is used as the load.
 *
 * Build:   gcc main.c -o acpower -lm
 * Run:     ./acpower
 *
 * Licensed under the MIT License.
 */

#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

/* ------------------------------------------------------------------ */
/* Data model                                                          */
/* ------------------------------------------------------------------ */

typedef struct {
    double U;    /* total voltage,   volts   */
    double UR;   /* resistor voltage, volts  */
    double UL;   /* inductor voltage, volts  */
    double I;    /* current,          amps   */
    double P;    /* active power,     watts  */
} Measurement;

typedef struct {
    double power_factor;   /* cos(phi)             */
    double phase_angle;    /* radians              */
    double impedance;      /* ohms                 */
    double resistance;     /* ohms                 */
    double reactance;      /* ohms                 */
    double apparent;       /* VA                   */
    double reactive;       /* var                  */
    double voltage_calc;   /* sqrt(UR^2 + UL^2)    */
    double error_pct;      /* percent              */
} Result;

/* ------------------------------------------------------------------ */
/* Core calculation                                                    */
/* ------------------------------------------------------------------ */

int analyze(const Measurement *m, Result *r)
{
    if (m == NULL || r == NULL) {
        return -1;                       /* null pointer */
    }
    if (m->U <= 0.0 || m->I <= 0.0) {
        return -2;                       /* invalid voltage or current */
    }

    double S = m->U * m->I;              /* apparent power */
    double pf = m->P / S;                /* power factor  */

    /* Clamp power factor into the physically valid range [-1, 1]. */
    if (pf > 1.0) pf = 1.0;
    if (pf < -1.0) pf = -1.0;
    if (pf < 0.0) pf = -pf;              /* use magnitude */

    double Z = m->U / m->I;
    double R_sq = (m->P) / (m->I * m->I) * (m->P) / (m->I * m->I);
    double X_sq = Z * Z - R_sq;
    if (X_sq < 0.0) X_sq = 0.0;          /* avoid negative sqrt */

    double Ucalc = sqrt(m->UR * m->UR + m->UL * m->UL);
    double err = fabs(Ucalc - m->U) / m->U * 100.0;

    r->power_factor = pf;
    r->phase_angle  = acos(pf);
    r->impedance    = Z;
    r->resistance   = m->P / (m->I * m->I);
    r->reactance    = sqrt(X_sq);
    r->apparent     = S;
    r->reactive     = sqrt(S * S - m->P * m->P);
    r->voltage_calc = Ucalc;
    r->error_pct    = err;

    return 0;
}

/* ------------------------------------------------------------------ */
/* I/O helpers                                                         */
/* ------------------------------------------------------------------ */

static int read_double(const char *prompt, double *out)
{
    printf("%s", prompt);
    if (scanf("%lf", out) != 1) {
        /* discard the invalid line so the program does not loop forever */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        return -1;
    }
    return 0;
}

static void print_report(const Measurement *m, const Result *r)
{
    printf("\n+-------------------------------+\n");
    printf("|        ANALYSIS RESULT        |\n");
    printf("+-------------------------------+\n");
    printf("  Power factor  cos(phi) : %8.4f\n", r->power_factor);
    printf("  Phase angle       phi  : %8.2f deg\n", r->phase_angle * 180.0 / PI);
    printf("  Impedance            Z  : %8.3f ohm\n", r->impedance);
    printf("  Resistance           R  : %8.3f ohm\n", r->resistance);
    printf("  Reactance            X  : %8.3f ohm\n", r->reactance);
    printf("  Apparent power       S  : %8.3f VA\n", r->apparent);
    printf("  Reactive power       Q  : %8.3f var\n", r->reactive);
    printf("  Calculated voltage Uc  : %8.3f V\n", r->voltage_calc);
    printf("  Relative error        : %8.3f %%\n", r->error_pct);
    printf("+-------------------------------+\n");
}

/* ------------------------------------------------------------------ */
/* Entry point                                                         */
/* ------------------------------------------------------------------ */

int main(void)
{
    Measurement m;
    Result r;

    printf("AC Circuit Power Analyzer v1.0\n");
    printf("==============================\n");
    printf("Enter the measured values of the AC circuit.\n\n");

    if (read_double("Total voltage   U   (V) : ", &m.U) != 0 ||
        read_double("Resistor volt.  UR  (V) : ", &m.UR) != 0 ||
        read_double("Inductor volt.  UL  (V) : ", &m.UL) != 0 ||
        read_double("Current         I   (A) : ", &m.I) != 0 ||
        read_double("Active power    P   (W) : ", &m.P) != 0) {
        printf("Input error. Please restart the program.\n");
        return 1;
    }

    int status = analyze(&m, &r);
    if (status != 0) {
        printf("Invalid data: voltage and current must be positive.\n");
        return 2;
    }

    print_report(&m, &r);
    return 0;
}
