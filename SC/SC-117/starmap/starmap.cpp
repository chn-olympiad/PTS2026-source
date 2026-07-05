#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;using ll=long long;
void init(int c,int t){}
inline int calc(int n,int k,int r){return (n-1-r)/(k-1)*(k-1)+r;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int &x:u)x--;
	for(int &x:v)x--;
	if(k==2){
		vector<vector<int> > e(n);
		for(int i=0;i<n;i++)e[i].resize(n,0);
		for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
		report(n*(n-1)/2);
		for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(!e[i][j])invert(vector<int>{i+1,j+1});
	}
	else if(k==3){
		int ans=0;
		vector<int> deg(n,0);
		for(int x:u)deg[x]++;
		for(int x:v)deg[x]++;
		for(int i=0;i<n;i++)ans+=max(calc(n,k,deg[i]%(k-1)),calc(n,k,(k-1)-(deg[i]%(k-1))));
		report(ans/2);
		vector<vector<int> > e(n);
		for(int i=0;i<n;i++)e[i].resize(n,0);
		for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
		for(int i=0;i<n;i++){
			int lst=-1;
			for(int j=0;j<n;j++)if(i!=j&&!e[i][j]){
				if(lst==-1)lst=j;
				else invert(vector<int>{i+1,lst+1,j+1}),e[i][lst]^=1,e[lst][i]^=1,
					e[i][j]^=1,e[j][i]^=1,e[lst][j]^=1,e[j][lst]^=1,lst=-1;
			}
		}
	}
	else if(n<=8){
		//
	}
}
/*
g++ -o starmap starmap.cpp grader.cpp -std=c++14 -O2
./starmap < starmap.in > starmap.out

g++ -o starmap starmap.cpp grader.cpp -std=c++14 -O2
./starmap < starmap1.in > starmap1.out
./starmap < starmap2.in > starmap2.out
./starmap < starmap3.in > starmap3.out
./starmap < starmap4.in > starmap4.out
./starmap < starmap5.in > starmap5.out
./starmap < starmap6.in > starmap6.out
./starmap < starmap7.in > starmap7.out
./starmap < starmap8.in > starmap8.out

*/