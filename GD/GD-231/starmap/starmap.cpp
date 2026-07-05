#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
void init(int c,int t){}
bool b[505][505];
vector<int>tmp;
vector<vector<int>>V,ans;
void dfs(int n,int x,int len){
	if(x>len)return V.pb(tmp);
	fo(i,tmp.size()?tmp.back()+1:1,n)tmp.pb(i),dfs(n,x+1,len),tmp.pop_back();
}
inline int gcnt(vector<int>x,bool ty){
	int ret=0;
	fo(i,0,x.size()-2)fo(j,i+1,x.size()-1){
		ret+=!b[x[i]][x[j]];
		if(ty)b[x[i]][x[j]]^=1;
	}
	return ret;
}
inline bool cmp(vector<int>x,vector<int>y){return gcnt(x,0)>gcnt(y,0);}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	memset(b,0,sizeof b);
	fo(i,0,m-1)b[u[i]][v[i]]=b[v[i]][u[i]]=1;
	tmp.clear(),V.clear(),dfs(n,1,k),ans.clear();
	fo(i,1,p){
//		sort(V.begin(),V.end(),cmp);
		vector<int>mx=V[0];
		fo(j,1,V.size()-1)if(cmp(V[j],mx))mx=V[j];
		if(gcnt(mx,0)>k*(k-1)/4)gcnt(mx,1),ans.pb(mx);
		else break;
	}
	int ret=0;
	fo(i,1,n-1)fo(j,i+1,n)ret+=b[i][j];
	report(ret);
	for(auto i:ans)invert(i);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
