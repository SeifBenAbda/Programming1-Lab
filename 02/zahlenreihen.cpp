//#include<iostream>
//#include<string>
//#include <sstream>
//using namespace std ;


//int get_highest_num(string results){
//    //auto hNumb = results.substr(0,results.find(',')) ; // here i supposed that the highest is the first one
//    // I compare every number to the other numbers
//    //If there is a higher number , hNumb variable change
//    //500,8,5
//    int myLastNumber ;
//    int highNumber ;
//    int currentNUmber ;
//    string exResults = results ;
//    stringstream intValue(exResults.substr(0,results.find(',')));
//    intValue>>highNumber ;
//    while(results !=exResults.substr(exResults.find_last_of(',')+1,exResults.length())){
//        string myNumber ;
//         myNumber = results.substr(0,results.find(',')) ;
//         results = results.substr(results.find(',')+1,results.length()) ;
//         stringstream intValue(myNumber);
//         intValue>>currentNUmber ;
//          if(highNumber<currentNUmber){
//              highNumber = currentNUmber ;
//          }
//    }
//    stringstream intValuex(results);
//    intValuex>>myLastNumber ;
//    if(highNumber<myLastNumber){
//        highNumber = myLastNumber ;
//    }
//    return highNumber ;
//}
//int get_lowest_num(string results){

//    //auto hNumb = results.substr(0,results.find(',')) ; // here i supposed that the highest is the first one
//    // I compare every number to the other numbers
//    //If there is a higher number , hNumb variable change
//    //500,8,5
//    int myLastNumber ;
//    int lowNumber ;
//    int currentNUmber ;
//    string exResults = results ;
//    stringstream intValue(exResults.substr(0,results.find(',')));
//    intValue>>lowNumber ;
//    while(results !=exResults.substr(exResults.find_last_of(',')+1,exResults.length())){
//        string myNumber ;
//         myNumber = results.substr(0,results.find(',')) ;
//         results = results.substr(results.find(',')+1,results.length()) ;
//         stringstream intValue(myNumber);
//         intValue>>currentNUmber ;
//          if(lowNumber>currentNUmber){
//              lowNumber = currentNUmber ;
//          }
//    }
//    stringstream intValuex(results);
//    intValuex>>myLastNumber ;
//    if(lowNumber>myLastNumber){
//        lowNumber = myLastNumber ;
//    }
//    return lowNumber ;
//}
//int get_sum_numbers(string results){

//    int myLastNumber ;
//    int sum  = 0;
//    int currentNUmber ;
//    string exResults = results ;
//    while(results !=exResults.substr(exResults.find_last_of(',')+1,exResults.length())){
//        string myNumber ;
//         myNumber = results.substr(0,results.find(',')) ;
//         results = results.substr(results.find(',')+1,results.length()) ;
//         stringstream intValue(myNumber);
//         intValue>>currentNUmber ;
//         sum = sum + currentNUmber ;
//    }
//    stringstream intValuex(results);
//    intValuex>>myLastNumber ;
//    sum = sum +myLastNumber ;
//    return sum ;
//}
//double get_average_num(string results){

//    double myLastNumber ;
//    double average =0 ;
//    double currentNUmber ;
//    string exResults = results ;
//    int numberOfEelements = 0 ;
//    while(results !=exResults.substr(exResults.find_last_of(',')+1,exResults.length())){
//        string myNumber ;
//         myNumber = results.substr(0,results.find(',')) ;
//         results = results.substr(results.find(',')+1,results.length()) ;
//         stringstream intValue(myNumber);
//         intValue>>currentNUmber ;
//         average = average + currentNUmber ;

//          numberOfEelements++ ;
//    }
//    numberOfEelements++ ;
//    stringstream intValuex(results);
//    intValuex>>myLastNumber ;
//    average = average +myLastNumber ;
//    average = average / numberOfEelements ;
//    return  average;
//}


//int main(){
//    int theNumber ;
//    string results="" ;
//    bool firstTry = true ;
//    int i = 1 ;
//    do{
//        cout<<"Give a Number : " ;
//        cin>>theNumber ;
//        if(theNumber>0){
//            if(firstTry){
//                results=results+to_string(theNumber) ;
//                firstTry = false ;
//            }else{
//                results=results+","+to_string(theNumber) ;
//            }

//        }
//         i++ ;
//    }while(theNumber>0) ;


//    if(theNumber<0 && firstTry==true){
//        cout<<"User entred Negativ Number from the begging" ;
//    }

//    cout<<"high number  "<<get_highest_num(results)<<endl;
//    cout<<"low number  "<<get_lowest_num(results)<<endl;
//    cout<<"Sum : "<<get_sum_numbers(results)<<endl ;
//    cout<<"Average : "<<get_average_num(results)<<endl ;


//    return 0 ;
//}
