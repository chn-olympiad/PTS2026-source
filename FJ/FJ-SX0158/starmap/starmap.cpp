#include<bits/stdc++.h>
#include "starmap.h"
#define int long long
using namespace std;
const int maxn=1e5+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
void init(int c,int t);
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    report(n*(n-1)/2-(((n*(n-1)/2)&1)!=m&1)&&((k*(k-1)/2)%2==0));
}