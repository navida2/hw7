#include "sorter.h"
#include <iostream>

using namespace std;

//sorter functions
void fill(int count, string file_name);
void print(ostream & out);
bool verify_sorted();

//INSERTION SROTER FUNCTIONS
static void insertionsort(vector<string>& vec, int low, int high);
void sort() override;

//QUICK SORT FUNCITONS
static string select_pivot(vector<string>& vec, int low, int high);
static int partition(vector<string>& vec, int low, int high);
static void quicksort(vector<string>& vec, int low, int high);
void sort() override;

//heap sorter funciton
static void heapify(vector<string>& vec, int high, int root);
static void heapsort(vector<string>& vec, int low, int high);
void sort() override;


//intro sort
static void introsort(vector<string>& vec, int low, int high);
void sort() override;

//stl sorter
void sort() override;

//stable sorter
void sort() override;

//shell sorter
void gapInsertionSort(vector<string> & avector, int start, int gap);
void shellSort(vector<string> & avector);
void sort() override;

ostream & operator << (ostream & out, Sorter & L);
void error(string word, string msg);
void measure_partition(int k, string file_name, Sorter & L);
void measure_partitions(string file_name, Sorter & L);
void measure_sorters(string input_file);