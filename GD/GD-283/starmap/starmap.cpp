#include<bits/stdc++.h>
#include"starmap.h"
//#define int long long
using namespace std;
const int MAXN=505,mod=998244353,inf=0x3f3f3f3f;
typedef long long ll;
typedef pair<int,int> pir;
int id,T,d[MAXN];
bool e[MAXN][MAXN];
void init(int c,int t){
	id=c,T=t;
}
vector<vector<int> > op;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	vector<vector<int> >().swap(op);
	for(int i=1;i<=n;i++){
		d[i]=0;
		for(int j=1;j<=n;j++)
			e[i][j]=0;
	}
	for(int i=0;i<m;i++){
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
		++d[u[i]];
		++d[v[i]];
	}
	vector<int> vk;
	for(int i=1;i<=k;i++)
		vk.emplace_back(i);
	report(n*(n-1)>>1);
	for(int c=1;c<=p;c++)
		invert(vk);
}
