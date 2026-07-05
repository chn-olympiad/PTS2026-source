#include<bits/stdc++.h>
#include "starmap.h"
using namespace std ;
bool fl = 0;
void init(int c , int t ) {
    fl = c <= 4 ;
    return ;
}
const int N = 510 ; 
int B[N][N] ;
vector<int> v[N] ;
void starmap(int n , int m , int k , int p , vector<int> u , vector<int> v ) {
    report(n * (n - 1) / 2 ) ;
}