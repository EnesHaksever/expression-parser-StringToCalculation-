#include<iostream>
#include<string>
#include"strToCalc.h"


using namespace std;

int main(int argc,char* arcv[]){
    string calc;
    if(argc==1){
        cout << "\nSTRING TO CALCULATION PROGRAM \n\n";
        cout << "*****************************\n";
        cout << "For normal operation:(only use { \"+\" , \"-\" , \"*\" , \"/\" , \"(\" , \")\" }\n";
        cout << "Example: 3*4(3+2*(2-1))/2 \n";
        cout << "\nPlease Enter Your Calculation:";
        getline(cin,calc);
    }
    else if(argc>1){
        for(int i=1;i<argc;i++){
            calc += arcv[i];
        }
    }
    double answer=strToCalc(calc);
    cout << "Cevap: " << answer;
    if(argc==1){
    cout << "\nPress any button for close...";
    cin >> calc;
    cin.ignore();
    }
    return 0;
}