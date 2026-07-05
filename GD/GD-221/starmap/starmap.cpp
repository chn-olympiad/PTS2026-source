#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

#define LL long long

const int N=5e2+5;
const int M=5e3+5;

LL ans;
bool E[N][N];

void init(int c,int t){
	return ;
}

void report(int c);

void invert(vector<int> s);

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	vector<int> mp;
	mp.clear();
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			E[i][j]=0;
		}
	}
	for(int i=0;i<m;i++){
		if(u[i]>v[i])swap(u[i],v[i]);
		E[u[i]][v[i]]=1;
	}
	if(k==2){
		report(min(n*(n-1)/2,m+p));
		for(int i=1;i<=n&&p;i++){
			for(int j=i+1;j<=n&&p;j++){
				if(!E[i][j]){
					mp.clear();
					mp.push_back(i);
					mp.push_back(j);
					invert(mp);--p;
				}
			}
		}
		return ;
	}
	ans=n*(n-1)/2;
	if(!(k&1)){
		if((m&1)!=(ans&1)){
			ans--;
		}
		report(ans);
	}
	else{
		report(ans-(k/2+1));
	}
	return ;
}
