#include <stdio.h>

void electrical_power_calculator(double Voltage, double Current)
{
    double Power = (Voltage * Current);
printf("%-9s:  %6.2f V\n%-9s:  %6.2f A\n%-9s:  %6.2f W", "Voltage", Voltage, "Current", Current, "Power", Power);
}

void analog_to_digital_converter(double ADC_Voltage)
{
    if (ADC_Voltage < 0 || ADC_Voltage > 4095)
}


int main()
{
    electrical_power_calculator(12,1.25);
}

