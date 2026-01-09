#include <iostream>
#include "CppTimerCallbackInterface.h"


//*************************** ADC *********************************//
#include "Analog.h"

float RP1  = 10000;
float RP2  = 20000;
float RSHUNT  = 150;

float sensore_pressione = 0;
float sensore_livello = 0;
//***********************************************************************//



using namespace std;


class Callback1 : public CppTimerCallbackInterface::Runnable {
    void run() {


        float sensore_pressione_volt_in = 0;
        float sensore_livello_volt_in = 0;

        sensore_pressione_volt_in = read_ADvalue_ch1((char*)"in_voltage2");
        sensore_livello_volt_in = read_ADvalue_ch1((char*)"in_voltage6");

        float sensore_pressione_volt = 0;
        float sensore_livello_volt = 0;

        sensore_pressione_volt = sensore_pressione_volt_in * ((RP1 + RP2)/RP2);
        sensore_livello_volt = sensore_livello_volt_in * ((RP1 + RP2)/RP2);

        float sensore_pressione_current = 0;
        float sensore_livello_current = 0;

        sensore_pressione_current = sensore_pressione_volt / RSHUNT;
        sensore_livello_current = sensore_livello_volt / RSHUNT;


        printf("ANALOG CHANNEL SPV[%f]SLV[%f] SPC[%f]SLC[%f] SP[%f]SL[%f]\r\n",
               sensore_pressione_volt,sensore_livello_volt,
               sensore_pressione_current,sensore_livello_current,
               sensore_pressione,sensore_livello);
    }
};




int main()
{


    cout << "START Analog Test Bench " << endl;


    float sensore_pressione_volt_in = 0;
    float sensore_livello_volt_in = 0;
    float sensore_pressione_volt = 0;
    float sensore_livello_volt = 0;
    float sensore_pressione_current = 0;
    float sensore_livello_current = 0;





    while(1)
    {


        sensore_pressione_volt_in = read_ADvalue_ch1((char*)"in_voltage2");
        sensore_livello_volt_in = read_ADvalue_ch1((char*)"in_voltage6");

        sensore_pressione_volt = sensore_pressione_volt_in * ((RP1 + RP2)/RP2);
        sensore_livello_volt = sensore_livello_volt_in * ((RP1 + RP2)/RP2);

        sensore_pressione_current = sensore_pressione_volt / RSHUNT;
        sensore_livello_current = sensore_livello_volt / RSHUNT;


        printf("ANALOG CHANNEL SPV[%f]SLV[%f] SPC[%f]SLC[%f] SP[%f]SL[%f]\r\n",
               sensore_pressione_volt,sensore_livello_volt,
               sensore_pressione_current,sensore_livello_current,
               sensore_pressione,sensore_livello);



        std::this_thread::sleep_for(std::chrono::seconds(2));
    }




//    CppTimerCallbackInterface demoTimer1;
//    Callback1 callback1;
//    demoTimer1.registerEventRunnable(callback1);
//    demoTimer1.startns(1000000000);






//    while(1)
//    {

//        std::this_thread::sleep_for(std::chrono::seconds(2));
//    }
    return 0;
}
