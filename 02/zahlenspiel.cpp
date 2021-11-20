#include <iostream>
#include <ctime>
using namespace std ;

int main(){
    int max ;
    int min ;
    int userInput ;
    int numberOfTries ;
    bool guessed = false ;
    do{
        cout<<"Give the limit 1 : ";
        cin>>max ;
        cout<<"Give the limit 2  : " ;
        cin>>min ;
    }while(max<min);
    srand(time(0));
    int randNum = rand()%(max-min + 1) + min;
    cout<<randNum<<endl ;
    do{
        cout<<"Give the number of tries :" ;
        cin>>numberOfTries ;
    }while(numberOfTries<1);

    do{


        //Positive Numbers Only :
        do{
            cout<<"Guess the Number between "<<max<<" and "<<min<<" :";
            cin>>userInput ;
        }while(userInput<0) ;

        if(userInput<randNum){
            cout<<"Your number is lower then the right number :("<<endl ;
            numberOfTries-- ;
        }else if(userInput>randNum){
            cout<<"Your number is higher then the right number :("<<endl ;
            numberOfTries-- ;
        }else{
            cout<<"Congrats you got the right number !" <<endl;
            guessed = true ;
        }
    }while(numberOfTries>0 && guessed==false );
    if(numberOfTries==0){
        cout<<"Your run out of tries .. , better luck next time" ;
    }

    return 0 ;
}
