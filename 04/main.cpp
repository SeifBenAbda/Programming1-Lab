#include "p4.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
#include <math.h>
#include <chrono>
#include <thread>
#include <cctype>
#include "Timer.h"
using std::cout;
using std::endl;


//Modified on 6.01.2022

bool isSorted(const vector<int> & v){

    bool result = true ;
    unsigned long i =0 ;
    std::random_device rd;
    std::mt19937 mt(rd());
    std::uniform_int_distribution<int> random(1, 1e2);
    {
        Timer t("Sorting ");
        vector<int> v ;
        for (int i = 0; i < 10000; i++)
        {
              v.push_back(random(mt)) ;
        }
    do{
        //cout<<v[i]<<"|"<<v[i+1]<<endl ;
        if(v[i]>v[i+1]){
            result = false ;
        }
        i++ ;

    }while(result!=false && i<v.size()-1) ;

    }
    return result ;
}

//Aufgabe 1.2
void fillVector(vector<int> & v2){
      std::random_device rd;
      std::mt19937 mt(rd());
      std::uniform_int_distribution<int> random(1, 1e2);

      {
        Timer t("Generating random numbers"); // Creating a "timer" Object starts
                                              // the timer

        for (unsigned long i = 0; i < v2.size(); i++)
        {
          v2[i] = random(mt) ;
          //cout<<v2[i]<<endl ;
        }

      }
}

//Aufgabe 1.3
void changePos(int *xp, int *yp)
{
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}


void bubbleSort(){
    unsigned long i, j;
    std::random_device rd;
    std::mt19937 mt(rd());
    std::uniform_int_distribution<int> random(1, 1e4);
    {
        Timer t("Bubble Sorting ");
        vector<int> v ;
        for (int i = 0; i < 10000; i++)
        {
              v.push_back(random(mt)) ;
        }
        for (i = 0; i < v.size()-1; i++)

        // Last i elements are already in place
        for (j = 0; j < v.size()-i-1; j++)
            if (v[j] > v[j+1])
                changePos(&v[j], &v[j+1]);
    }
}

//Aufgabe 1.4
void insertionSort(vector<int> &v){
    int j;
    int myelement ;


        for (unsigned int i = 1; i < v.size(); i++)
        {
            myelement = v[i]; // 5 = v[1]
            j = i - 1; //0 -> 3 mit 5

            while (j >= 0 && v[j] > myelement)
            {
                v[j + 1] = v[j];
                j = j - 1; // -1
            }
            v[j + 1] = myelement;
        }

}


//Method returns the big number in a Vector of numbers
double getMax(vector<int> &v){


        int max = v[0] ;
        for(unsigned long i=1;i<v.size();i++){
                if (v[i]>max) max = v[i] ;
        }
         return max ;



}


//Bucket Sort
void bucketSort(){

    cout<<"-----------BUCKET SORT ------------"<<endl ;

      std::random_device rd;
      std::mt19937 mt(rd());
      std::uniform_int_distribution<int> random(1, 1e4);


//    cout<<"MY DEVIDER IS "<<devider<<endl ;

    {
        Timer t("Bucket Sorting without Printing Values ");

        vector<int> v ;
        for (int i = 0; i < 10000; i++)
        {
              v.push_back(random(mt)) ;
        }
        //Search for a divider that helps to put the elements of the Vector in each Bucket
        const int bucketsNumber = 10 ;
        vector<int> b[bucketsNumber] ;
        double max = getMax(v) ; //returns the highest number in the Vector
        double n = (max+1)/bucketsNumber ;
    //    cout<<n<<endl ;
        double devider =ceil(n) ;



        for(unsigned int i = 0 ; i< v.size() ; i++ ){
            int indexBucket = floor(v[i] / devider) ;
            b[indexBucket].push_back(v[i]) ;
        }
        //Sort each bucket from Insertion method Aufgabe 1.4
        for (unsigned long i = 0; i < bucketsNumber; i++){
            if(b[i].size()>0) insertionSort(b[i]) ;
        }


        int f = 0 ;
        for (unsigned int i = 0; i < bucketsNumber; i++){
                for (unsigned int j = 0; j < b[i].size(); j++){
                   v[f++] = b[i].at(j) ;
                }
        }

        //TEST OUTPUT AFTER SORTING
        /*for(unsigned int i= 0 ; i<v.size();i++){
            cout<<v[i]<<" | " ;
        }*/
    }
        cout<<endl ;

        cout<<"-----------END BUCKEZ SORT ------------"<<endl ;


}
int f = 0 ;
//2.2 2.2 Rekursive Variante des Bucket Sort
void bucketSort_Rek(vector<int> &va , unsigned int k ){
    //Search for a divider that helps to put the elements of the Vector in each Bucket



         const long bucketsNumber = 10 ;
        vector<int> bx[bucketsNumber] ;
        double max = getMax(va) ; //returns the highest number in the Vector
        double n = (max+1)/bucketsNumber ;
        double devider =ceil(n) ;


        {
            Timer t("Rekursive bucket sort time"); // Creating a "timer" Object starts
                                                  // the timer
        for(unsigned int i = 0 ; i< va.size() ; i++ ){
            int indexBucket = floor(va[i] / devider) ;
            bx[indexBucket].push_back(va[i]) ;
        }


        //Sort each bucket from Insertion method Aufgabe 1.4
        {
                Timer t("rekursive bucket sorting") ;
        for (unsigned long i = 0; i < bucketsNumber; i++){
            unsigned int bucketSize = bx[i].size() ;
            if(bucketSize<k){
                if(bx[i].size()>0){
                    insertionSort(bx[i]) ;
                    for (unsigned int j = 0; j < bucketSize; j++){
                        va[f++] = bx[i][j] ;
                    }
                }

            }else{
               bucketSort_Rek(bx[i],k) ;
            }
        }
      }


}

        //TEST OUTPUT AFTER SORTING
        /*for(unsigned int i= 0 ; i<20;i++){
            cout<<va[i]<<" | " ;
             cout<<endl ;
        }*/


}



// Palindrome
bool isPalindrome( const string &p ){
    cout<<"------PALINDROME AUFGABE : ----------"<<endl ;
    string copie = p;
    bool palindrome = true ;
    cout<<copie<<endl ;

    {
        Timer t("Palindrome function ");
        do{
            if( toupper(copie.at(0)) == toupper(copie.at(copie.length()-1))){
                copie = copie.substr(1,copie.length()-2) ;
                cout<<"NEW COPIE : "<<copie<<endl ;
                cout<<"LENGTH : "<<copie.length()<<endl ;
            }else if(copie[0]==' '){
                copie.erase(0) ;            }
            else{
                palindrome = false ;
            }
        }while(copie.length()!=0 && copie.length()!=1 && palindrome!=false ) ;
    }
    cout<<"------ENDE PALINDROME AUFGABE : ----------"<<endl ;
    return palindrome ;
}


//Aufgabe 1.6
//Beispiel "ANNA" "TST" "BCBE"

//Pseudocode :
//Method : bool Palindromsuche()
//Input : string
//Output : true oder false

//Ich mache eine Kopie von meinem Wort
//Vergleich immer Erste buchstabe mit Letzte Buchstabe vom dem kopierten Wort
//1. Fall : Sind Gleich -> Ich lösche erste und Letzte Buchstabe von dem kopierten Wort und die Method lauft weiter

//2.Fall : Sind nicht Gleich  -> die Method stoppt und liefert False Zuruck

//3. Fall : Nur eine Buchstabe steht im Wort ->die Method True zurucklifert

//Method liefert True wenn :
// -Wort ist leer oder eine Buchstabe bleibt übrig
int main()
{


    //Sorting
    std::vector<int> v1 = {1, 2, 3, 4, 5};
    isSorted(v1)?cout<<"Mein Vektor ist Sorted"<<endl : cout<<"Mein Vektor ist nicht Sorted"<<endl ;
    //END Sorting


    vector<int> vx = {22,45,12,8,10,6,72,81,33,18,50,5,14} ;
    bucketSort() ;
    //Note i use a string variable to prove if i am in Normal mode or recursive mode


    vector<int> va ;
    std::random_device rd;
     std::mt19937 mt(rd());
     std::uniform_int_distribution<int> random(1, 1e4);
        for (int i = 0; i < 100; i++)
        {
          va.push_back(random(mt)) ;
        }
    bucketSort_Rek(va,2) ;

    //std::sorting methode
    {
            Timer t("std :: sort") ;
            vector<int> vx ;
            int x = 10000 ;
            std::random_device rd;
            std::mt19937 mt(rd());
            std::uniform_int_distribution<int> random(1, x);
            for (int i = 0; i < x; i++)
            {
                  vx.push_back(random(mt)) ;
            }
            std::sort(vx.begin(), vx.end());
    }

  //Palindrome Test :
  string const x = " ANNa" ;
  isPalindrome(x)==true ? cout<<x<<" ist Palindrome "<<endl : cout<<x<<" ist nicht Palindrome"<<endl  ;
  //Ende Palindrome Test






  return 0;
}
