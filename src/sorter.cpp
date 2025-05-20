#include "sorter.h"
#include <iostream>
#include <vector>

using namespace std;

//sorter functions
void Sorter::fill(int count, string file_name);
void Sorter::print(ostream & out);
bool Sorter::verify_sorted();

//INSERTION SROTER FUNCTIONS
void InsertionSorter::insertionsort(vector<string>& vec, int low, int high);
void InsertionSorter::sort() override;

//QUICK SORT FUNCITONS
string QuickSorter::select_pivot(vector<string>& vec, int low, int high);
int QuickSorter::partition(vector<string>& vec, int low, int high);
void QuickSorter::quicksort(vector<string>& vec, int low, int high);
void QuickSorter::sort() override;

//heap sorter funciton
void HeapSorter::heapify(vector<string>& vec, int high, int root);
void HeapSorter::heapsort(vector<string>& vec, int low, int high);
void HeapSorter::sort() override;


//intro sort
void IntroSorter::introsort(vector<string>& vec, int low, int high);
void IntroSorter::sort() override;

//stl sorter
void STLSorter::sort() override;

//stable sorter
void StableSorter::sort() override;

//shell sorter
void ShellSorter::gapInsertionSort(vector<string> & avector, int start, int gap);
void ShellSorter::shellSort(vector<string> & avector);
void ShellSorter::sort() override;

ostream & operator << (ostream & out, Sorter & L){
    L.print(out);
    return out;
}
void error(string word, string msg){
    cout<<"Error - "<<msg<<word<<endl;
}
void measure_partition(int k, string file_name, Sorter & L);
void measure_partitions(string file_name, Sorter & L);
void measure_sorters(string input_file);