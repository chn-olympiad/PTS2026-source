#include "starmap.h"
#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);i++)
#define for2(i,a,b) for(int i=(a);i<(b);i++)
#define for3(i,a,b) for(int i=(a);i>=(b);i--)
#define for4(i,a) for(auto i:(a))
#define pii pair<int,int>
#define ll long long
#define puba push_back
using namespace std;

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    if(k%2==(n*(n-1)/2-m)%2) report(n*(n-1)/2);
    else report(n*(n-1)/2-1);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

0 1
4 2 2 20
1 2
2 3
*/