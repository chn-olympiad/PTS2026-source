#include<bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Fol(i,a,b) for(int i=b;i>=a;i--)
#define bug(a) cout<<" ( "<<#a<<" : "<<a<<" ) ";
#define bugln(a) cout<<" ( "<<#a<<" : "<<a<<" )\n";
#define bugg cout<<" --Debug ";
#define buggln cout<<" --Debug\n";
#define PII pair<int,int>
#define eb emplace_back
#define pb push_back
#include "starmap.h"
using namespace std;

const int M=1e6+10,ha=998244353;

int C,T;

void init(int c, int t){
    C=c,T=t;
}

void starmap(int n, int m, int k, int p,
              std::vector<int> u,
              std::vector<int> v){
    report(n*(n-1)/2);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
