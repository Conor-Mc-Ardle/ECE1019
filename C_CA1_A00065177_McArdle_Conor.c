#include <stdio.h>

void electrical_power_calculator(double Voltage, double Current)
{
    double Power = (Voltage * Current);
printf("%-9s:  %6.2f V\n%-9s:  %6.2f A\n%-9s:  %6.2f W", "Voltage", Voltage, "Current", Current, "Power", Power);
}

void analog_to_digital_converter(int ADC_Digital)
{
    if (ADC_Digital < 0 || ADC_Digital > 4095) {
        printf("Error: Digital Value must be between 0 and 4095.\n");
    }

    double delta_V = 3.3 / 4096;
}


int main()
{
    electrical_power_calculator(12,1.25);
}

