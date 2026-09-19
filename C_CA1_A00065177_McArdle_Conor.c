#include <stdio.h>

void electrical_power_calculator(double Voltage, double Current)
{
    double Power = (Voltage * Current);
printf("%-9s:  %6.2f V\n%-9s:  %6.2f A\n%-9s:  %6.2f W", "Voltage", Voltage, "Current", Current, "Power", Power);
}

int main()
{
    electrical_power_calculator(12,1.25);
}

