#include <iostream>
#include<string>
#include<cmath>
using namespace std;



double kreisMethod(){
   double pi = 3.14 ;
   double radius ;
   cout<<"Geben Sie bitte Radius : " ;
   cin>>radius ;
   double result = pi * radius * radius ;
   return result ;
}

double rechteckMethod(){
    double a ;
    double b ;
    cout<<"Geben Sie bitte erste Zeite : " ;
    cin>>a ;
    cout<<"Geben Sie bitte zweite Zeite : " ;
    cin>>b ;

    return a*b ;
}


double dreieckMethod(){
    double a ;
    double b ;
    cout<<"Geben Sie bitte die hohe : " ;
    cin>>a ;
    cout<<"Geben Sie bitte die Grundseite : " ;
    cin>>b ;

    return (a*b)/2 ;
}

void myMenu(){
    cout<<"Herzlich Willkommen zum Flächenberechner! "<<endl ;
    cout<<"Von welcher geometrischen Figur soll die Fläche berechnet werden ?"<<endl ;
    cout<<"k) Kreis"<<endl ;
    cout<<"r) Rechteck"<<endl ;
    cout<<"d) Dreieck"<<endl ;
    cout<<"\n"<<endl ;
    cout<<"q) Beenden"<<endl ;

}

int main(){

    char choice ;

    do{
        myMenu() ;
        cout<<"\n"<<endl ;
        do{
            cout<<"Choice : ";
            cin>>choice ;
        }while(choice != 'k' && choice != 'r' && choice != 'd' && choice != 'q') ;

        switch (choice) {
            case 'k': cout<<kreisMethod()<<endl ;
                      cout<<"\n"<<endl ;
                      break ;
        case 'r': cout<<rechteckMethod()<<endl ;
                  cout<<"\n"<<endl ;
                  break ;
        case 'd': cout<<dreieckMethod()<<endl ;
                  cout<<"\n"<<endl ;
                  break ;
        default: cout<<""<<endl ;
        }

    }while(choice !='q') ;

    return 0 ;
}
