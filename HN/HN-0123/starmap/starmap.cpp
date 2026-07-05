#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
int Case;
void init(int c,int t){Case=c;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    int c=k*(k-1)/2,t=n*(n-1)/2;
    if(c%2==0&&(t-m)&1)report(min(t-1,m+c*p));
    else report(min(t,m+c*p));
}