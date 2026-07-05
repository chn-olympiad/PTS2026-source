#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	int gs=n*(n-1)/2;
    report((gs-m)/k*k+m);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
