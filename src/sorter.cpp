#include "sorter.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cmath>
#include "timer.h"
using namespace std;

//sorter functions
void Sorter::fill(int count, string file_name){
    ///open da file and put the contents into vec
    ifstream f(file_name);
    string l;
    vec.clear();
    for(;static_cast<int>(vec.size())<count && getline(f,l);){
        vec.push_back(l);
    }
    f.close();
}
void Sorter::print(ostream & out){
    for(auto c: vec){
        out<<c<<" ";
    }
}

bool Sorter::verify_sorted(){
    //here i looop from 0-size-1 and then check if the prev elem is greater than the next eleme if then return false
    for(int i=0;i<static_cast<int>(vec.size()) -1;++i){
        string current = vec[i];
        string next = vec[i+1];
        if(current>next){
            return false;
        }
    }
    return true;
}

//INSERTION SROTER FUNCTIONS
void InsertionSorter::insertionsort(vector<string>& vec, int low, int high){
    //sort each element as you are going throught he list
    for(int i=low;i<=high;++i){

        string previous = vec[i];
        int hole=i;
        //chec if da next is less than prev, if it is swap and copy up
        for(;hole>low && vec[hole-1]>previous ;hole--){
            vec[hole] = vec[hole-1];
        }
        
        //copy up
        vec[hole] = previous;
    }
    
    
}
void InsertionSorter::sort(){
    //js call helper funciton her
    insertionsort(vec,0,vec.size()-1);
}

//QUICK SORT FUNCITONS
string QuickSorter::select_pivot(vector<string>& vec, int low, int high){
    //use the three rule
    int mid_point = (low+high) /2;

    string one = vec[low];
    string two = vec[mid_point];
    string three= vec[high];
    //get the median of these
    if(one>two){
        swap(vec[low],vec[mid_point]);
        one = vec[low];
        two = vec[mid_point];
    }
    if(one>three){
        swap(vec[low],vec[high]);
        one = vec[low];
        three = vec[high];
    }
    if(two>three){
        swap(vec[mid_point],vec[high]);
        two = vec[mid_point];
        three = vec[high];
    }
    return vec[high];
}
int QuickSorter::partition(vector<string>& vec, int low, int high){
    string pivot = select_pivot(vec,low,high);
    int upper = high;
    int lower = low;
    //so basically loop and move so lower stuff on ledft higher stuff on right
    while(true){
        while(vec[lower]<pivot){
            lower++;
        }
        while(vec[upper]>pivot){
            upper--;
        }
        //ok so basic we move below and above to find an elemenet that needs to be swapped so paritions are in correct order
        if(lower<upper){
            swap(vec[lower], vec[upper]);

        }
        else{
            break;
        }
    }
    return lower;
}
void QuickSorter::quicksort(vector<string>& vec, int low, int high){
    //recursive func
    if(high>low){
        //make sort of left and right of paritions
        int piv = partition(vec,low,high);
        quicksort(vec,low,piv-1);
        quicksort(vec,piv+1,high);
    }
}
void QuickSorter::sort(){
    quicksort(vec,0,vec.size()-1);
}

//heap sorter funciton
//take largest element and put it in list over and over
void HeapSorter::heapify(vector<string>& vec, int high, int root){
    //gets largest element and makes it index 0
    int roots = root;
    int left_child = 2*root +1; //(root is 0 then left child should be 2(0)+1 = 1)
    int right_child =2*root+2; //same mumbo jumbo here except its 2 not 1
    //NOW WE CHECK IF THE ROOT IS GREATER THEN THE LEFT AND RIGHT IF NOT SWAP
    if(left_child<high && vec[left_child]>vec[roots]){
        roots = left_child;
    }
    if(right_child< high && vec[right_child]>vec[roots]){
        roots = right_child;
    }
    if (roots!=root){
        swap(vec[root], vec[roots]);
        heapify(vec,high,roots);
    }
    
}
void HeapSorter::heapsort(vector<string>& vec, int low, int high){
    //swapps last unsorted elem with the largest
        //here build da max heap den replace the sindex 0 with the size 
    int vec_size = vec.size();
    for(int i = (high-low+high)/2-1;i>=0;--i){//max the heap to get largest elem
        heapify(vec,vec_size,i);
    }
    for (int k=vec_size-1; k>0;--k){
        swap(vec[0], vec[k]);
        heapify(vec,k,0);
    }
}

void HeapSorter::sort(){
    heapsort(vec, 0, vec.size()-1);
}


//intro sort
void helper_for_intro(vector<string>& vec, int low,int high, int dept){
    if (high-low<=12){
        InsertionSorter::insertionsort(vec,low,high);
        return;
    }
    if(dept==0){
        HeapSorter::heapsort(vec,low,high);
        return;
    }

    int piv = QuickSorter::partition(vec,low,high);
    helper_for_intro(vec,low,piv-1,dept-1);
    helper_for_intro(vec,piv+1,high, dept-1);
}
void IntroSorter::introsort(vector<string>& vec, int low, int high){
    //quicksort if recursion too much then heapsort
    int dept = 2*log(high-low +1);
    //call da helper
    helper_for_intro(vec,low,high,dept);
}
void IntroSorter::sort(){
    introsort(vec,0,vec.size()-1);
}

//stl sorter
void STLSorter::sort(){
    //use auto to get starting and ending points den call the stl srot function
    auto starting_point = vec.begin();
    auto ending_point = vec.end();
    std::sort(starting_point, ending_point);
}

//stable sorter
void StableSorter::sort(){
    auto starting_point = vec.begin();
    auto ending_point = vec.end();
    std::stable_sort(starting_point, ending_point);
}

//shell sorter ED discussion abou this not inplemented so understand the code and put it inot here
void ShellSorter::gapInsertionSort(vector<string> & avector, int start, int gap){
    int sz =avector.size();
    for(int i=start+gap; i<sz; i+=gap){
        string currentvalue=avector[i];
        int position=i;
        while(position>=gap && avector[position-gap]>currentvalue){
            avector[position] =avector[position-gap];
            position-=gap;
        }
        avector[position]=currentvalue;
    }
}
void ShellSorter::shellSort(vector<string> & avector){
    int subvectorcount = avector.size()/2;
    while(subvectorcount>0){
        for (int startposition=0; startposition<subvectorcount; startposition++){
            gapInsertionSort(avector,startposition,subvectorcount);
            subvectorcount = subvectorcount/2;
        }
    }
}
void ShellSorter::sort(){
    shellSort(vec);
}

ostream & operator << (ostream & out, Sorter & L){
    L.print(out);
    return out;
}
void error(string word, string msg){
    cout<<"Error - "<<msg<<word<<endl;
}
void measure_partition(int k, string file_name, Sorter & L){
    Timer t; //EDIT THIS
    double eTime;
    ifstream in(file_name);
    int limit = k *NWORDS /10;
    
    //double checl
    vector<string> push_str;
    for (string word; (in>>word)&&limit>0; --limit){
        push_str.push_back(word);
    }
    L.fill(push_str.size(),file_name);
    t.start();
    L.sort();
    t.elapsedUserTime(eTime);
    in.close();
    cout<<"\t\tS = " <<eTime<<endl;
}
void measure_partitions(string file_name, Sorter & L){
    cout<<L.name<<endl;
    for(int K=1;K<=10;++K){
        cout<<"\tK = "<<K<<endl;
        measure_partition(K, file_name, L);
        // if(!L.is_empty()){
        //     error(L.name, "is not empty");
        // }
    }
}
void measure_sorters(string input_file){
    InsertionSorter insrt;
    QuickSorter qck;
    HeapSorter hep;
    IntroSorter intr;
    STLSorter stll;
    StableSorter stbl;
    ShellSorter shll;
    measure_partitions(input_file,insrt);
    measure_partitions(input_file,qck);
    measure_partitions(input_file,hep);
    measure_partitions(input_file,intr);
    measure_partitions(input_file,stll);
    measure_partitions(input_file,stbl);
    measure_partitions(input_file,shll);





}