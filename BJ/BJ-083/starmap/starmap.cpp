#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N=500+10;
int testcase,mp[N][N];
void init(int c,int t){testcase=c;}void report(int c);void invert(std::vector<int> s);
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
    for(int i=0;i<m;i++)mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    int w=n*(n-1)/2-m;
    //cout<<"???"<<w<<endl;
    report(n*(n-1)/2);
}
