#include <iostream>
#include<string>
using namespace std;

bool isPrim(int devider){
    //Diese Metod rückgibt ob devider is Primzahl oder nicht
    //Primzahl : Devided only by 1 and itself
    bool result = true ;
    for(int i = 2 ; i<devider/2;i++){
        if(devider % i ==0){
            result = false ;
            break ;
        }else{
            continue ;
        }
    }
    return result ;
}


void checkDeviders(int myNumber){
    int myDevider = 2  ;
    string myFinalResult =to_string(myNumber)+" = ";
    bool firstOPeration = true ;
    while(myDevider <= myNumber){
        if(isPrim(myDevider) && myNumber % myDevider == 0){
            myNumber = myNumber / myDevider ;
            if(firstOPeration){
                myFinalResult = myFinalResult+to_string(myDevider) ;
            }else{
                myFinalResult = myFinalResult+" . "+to_string(myDevider) ;
            }
            firstOPeration=false ;
        }else{
            myDevider++ ;
        }
    }
    cout<<myFinalResult<<endl ;
}

int main()
{
    //Ich habe hier for schleife benutzt für die 3 zahlen beispiel (Primfaktorzerlegung Programm)
    for(int i=0;i<3;i++){
        int myNumber ;
        cout<<"Geben SIe ein Zahl : ";
        cin>>myNumber ;
        //check if our Number is Already Prime or equal to 1
        if(isPrim(myNumber) || myNumber==1){
            myNumber==1?
                        cout<<"1 = "<<myNumber<<endl :
                        cout<<myNumber<<" = "<<myNumber<<endl ;
        }else{
            checkDeviders(myNumber);
        }
    }
    return 0;
}
