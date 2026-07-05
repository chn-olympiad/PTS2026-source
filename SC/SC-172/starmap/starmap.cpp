#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
const int N=520,M=2400;
int n,m,k,p,c,ans,a[N];
bool e[N][N],use[N];
vector<int>ret;
void init(int c,int t){
	::c=c;
}
bool choose(int x,bool b){
	if(x==k){
		int s=0;
		for(int i=0;i<k;i++){
			for(int j=i+1;j<k;j++){
				if(e[a[i]][a[j]])s--;
				else s++;
			}
		}
		if(s>0){
			if(b){
				ret.clear();
				for(int i=0;i<k;i++)ret.emplace_back(a[i]);
				invert(ret);
			}
			for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++)e[a[i]][a[j]]=e[a[j]][a[i]]=e[a[i]][a[j]]^1;
			}
			ans+=s;
			return 1;
		}
		return 0;
	}
	for(int i=1;i<=n;i++){
		if(!use[i]){
			a[x]=i,use[i]=1;
			if(choose(x+1,b))return (use[i]=0)^1;
			use[i]=0;
		}
	}
	return 0;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	::n=n,::m=m,::k=k,::p=p,ans=m;
	memset(e,0,sizeof e);
	for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	if(m==2){
		report(min(n*(n-1)/2,ans+p));
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!e[i][j])invert(vector<int>{i,j});
			}
		}
		return;
	}
	for(int i=0;i<p;i++){
		if(!choose(0,0))break;
	}
	report(ans);
	memset(e,0,sizeof e);
	for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	for(int i=0;i<p;i++){
		if(!choose(0,1))break;
	}
}