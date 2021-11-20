#include <iostream>

using namespace std;

int main()
{
    double n ;
    double high ;
    double low  ;
    double sum = 0 ;
    double average ;
    int numbers = 0 ;
    do{
        cout<<"Geben Sie einen Zahl : " ;
        cin>>n ;
        if(high<n && n>0){
            high = n ;
        }
        if(low > n  && n>0){
            low = n ;
        }
        sum = sum + n ;
        numbers++ ;
    }while(n>0) ;
    average = sum / numbers ;
    cout<<"High Number : "<<high<<endl ;
    cout<<"Low Number : "<<low<<endl ;
    cout<<"Sum of Numbers : "<<sum<<endl ;
    cout<<"Average of the Numbers : "<<average<<endl ;

}
