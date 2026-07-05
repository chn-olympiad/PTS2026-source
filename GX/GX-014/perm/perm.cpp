#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){
   return;
}

vector<int> perm(int n){
    int k=query(0,n-2);
    vector<int>v;
    for (int i=0; i<n; i++)v.emplace_back(i);
    return v;
}