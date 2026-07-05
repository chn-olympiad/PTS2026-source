#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
#define MAXN 300005

#include "starmap.h"
int C,T;
void init(int c,int t){
	C=c,T=t;
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(k==2){
		report(n*(n-1)/2);
		vector<vector<int> >bl(n+1,vector<int>(n+1,0));
		for(int i=0;i<m;i++)bl[u[i]][v[i]]=bl[v[i]][u[i]]=1;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!bl[i][j])invert(vector<int>{i,j});
	}
	report(n*(n-1)/2);
}