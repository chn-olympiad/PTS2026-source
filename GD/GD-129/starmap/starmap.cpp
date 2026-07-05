#include "starmap.h"
#include<bits/stdc++.h>
#define Pr pair<int,int>
#define fi first
#define se second
#define ll long long
#define ull unsigned ll
#define pb emplace_back
using namespace std;
const int N=505;
int C,T;
void init(int c, int t) {
    C=c,T=t;
	srand(N*c);
	return;
}
int res;
int d[N][N];
vector<vector<int>>op;
void Output()
{
	report(res);
	for(auto x:op) invert(x);
}
void Work(vector<int>Q)
{
	op.pb(Q);
	for(int i=0;i<Q.size();i++)
		for(int j=0;j<i;j++)
			d[Q[i]][Q[j]]^=1,d[Q[j]][Q[i]]^=1;
}
void solve1(int n)
{
	for(int i=1;i<n;i++)
		for(int j=1;j<i;j++)
			if(!d[i][j])
				Work(vector<int>{i,j,n});
	int Last=0;
	for(int i=1;i<n;i++)
	{
		if(d[n][i]) continue;
		if(!Last) Last=i;
		else Work(vector<int>{Last,i,n}),Last=0;
	}
}
int Z[N];
void solve2(int n,int k,int p)
{
	for(int i=1;i<=n;i++) Z[i]=i;
	int Lim=1000,tim=0;
	vector<int>P(k);
	while(tim<Lim&&p)
	{
		random_shuffle(Z+1,Z+1+n);
		for(int i=0;i<k;i++) P[i]=Z[i+1];
		
		int w=0;
		for(int i=0;i<k;i++)
			for(int j=0;j<i;j++)
				if(d[P[i]][P[j]]) w--;
				else w++;
				
		if(w<0) tim++;
		else tim=0,Work(P),p--;
	}
}
void calc(int n)
{
	for(int i=1;i<=n;i++)
		for(int j=1;j<i;j++)
			if(d[i][j]) res++;
}
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v) 
{	
	res=0;
	memset(d,0,sizeof d);
	for(int i=0;i<m;i++) d[u[i]][v[i]]=d[v[i]][u[i]]=1;
	res=0;
	op.clear();
	if(k==3) solve1(n),calc(n);
	else solve2(n,k,p),calc(n);
	Output();
}
