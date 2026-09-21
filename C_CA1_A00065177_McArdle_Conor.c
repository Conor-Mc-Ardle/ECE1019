#include <stdio.h>

void electrical_power_calculator(double Voltage, double Current)
{
    double Power = (Voltage * Current);
printf("%-9s:  %6.2f V\n%-9s:  %6.2f A\n%-9s:  %6.2f W\n\n", "Voltage", Voltage, "Current", Current, "Power", Power);
}

void analog_to_digital_converter(int ADC_Digital)
{
    if (ADC_Digital < 0 || ADC_Digital > 4095) {
        printf("Error: Digital Value must be between 0 and 4095.\n\n");
        return;
    }

    double delta_V = 3.3 / 4096;
    double lower_bound = ADC_Digital * delta_V;
    double upper_bound = (ADC_Digital + 1) * delta_V;

    printf("ADC code : %d\n", ADC_Digital);
    printf("Voltage range : %.6f V <= Vin < %.6f V\n\n", lower_bound, upper_bound);
}

void Status_register_decode() {
    unsigned char status = 0xB5;
    printf("Status register  : 0x%X\n", status);
    printf("Sensor Fault     : %1i\n", (status & (1 << 7)) >> 7);
    printf("Over-temperature : %1i\n", (status & (1 << 6)) >> 6);
    printf("Data ready       : %1i\n", (status & (1 << 5)) >> 5);
    printf("Battery low      : %1i\n", (status & (1 << 4)) >> 4);

    char last_4_set_0 = 0xF;
    printf("Range            : %1i\n\n", (status & last_4_set_0));

}

void instrument_readout_display () {
    double voltage = 2.735;
    double current = 0.418;
    int channel = 3;

printf("+----------------------+\n"
       "|    SENSOR MONITOR    |\n"
       "|    INPUT \\ ADC       |\n"
       "|                      |\n"
       "| Channel: %-8d    |\n"
       "| Voltage: %-8.3f V  |\n"
       "| Current: %-8.3f A  |\n"
       "+----------------------+\n", 
    channel, voltage, current);
}

void svg_level_indicator (int percent) {
    if (percent < 0 || percent > 100) {
        printf("Error: Value must be between 0 and 100.\n\n");
        return;
    }
    int percent_value = percent * 2.5;
    FILE *file = fopen("svg_level_indicator.svg","w");

    fprintf(file, "<svg width=\"750\" height=\"375\" xmlns=\"http://www.w3.org/2000/svg\">\n");
    fprintf(file, "<rect x=\"125\" y=\"10\" width=\"500\" height=\"200\" fill=\"darkgray\" stroke=\"black\"/>\n");
    fprintf(file ,"<text x=\"300\" y=\"60\" font-size=\"32\" fill=\"black\" >Signal Level</text>\n" );
    fprintf(file, "<rect x=\"254\" y=\"94\" width= \"252\" height=\"22\" rx=\"10\" ry=\"10\" fill=\"darkgrey\" stroke-width=\"3\" stroke=\"black\"/>\n");
    fprintf(file, "<rect x=\"255\" y=\"95\" width= \"%d\" height=\"20\" rx=\"10\" ry=\"10\" fill=\"green\" stroke-width=\"3\" stroke=\"black\" />\n", percent_value);
    fprintf(file ,"<text x=\"355\" y=\"155\" font-size=\"26\" fill=\"black\" >%d %%</text>\n", percent );
    fprintf(file, "</svg>\n");

    fclose(file);
}


int main()
{
    electrical_power_calculator(12,1.25);
    analog_to_digital_converter(2745);
    analog_to_digital_converter(5000);
    Status_register_decode();
    instrument_readout_display();
    svg_level_indicator (75);
}

