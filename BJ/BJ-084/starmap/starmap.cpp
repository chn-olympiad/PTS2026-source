#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    int full=n*(n-1)/2;
    report(full-min((full-m)%k,k-((full-m)%k)));
}
