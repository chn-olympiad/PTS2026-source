#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;

int cas;

void init(int c,int t){
	cas=c;
	return;
}
int a[105][105],vis[N];
vector<int> solve(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			a[i][j]=query(i,j);
		}
	}
	vector<int> p(n);
	for(int i=0;i<n;i++)p[i]=i;
	do{
		bool fl=1;
		for(int i=0;i<n&&fl;i++){
			for(int j=0;j<=n;j++)vis[j]=0;
			int m=0;
			for(int j=i;j<n;j++){
				vis[p[j]]=1;
				while(vis[m])m++;
				if(a[i][j]!=m){fl=0;break;}
			}
		}
		if(fl)return p;
	}while(next_permutation(p.begin(),p.end()));
	return p;
}

int b[N];

vector<int> solveA(int n){
	for(int i=0;i<n;i++)b[i]=query(0,i);
	vector<int> p(n);
	int m=n-1;
	p[0]=0;
	for(int i=0;i<n;i++)vis[i]=0;
	for(int i=n-2;i>=0;i--){
		if(b[i]<b[i+1]){
			p[i+1]=b[i],vis[b[i]]=1;
			// i+1 -> b[i]
		}else{
			while(vis[m])m--;
			p[i+1]=m;
			vis[m]=1;
		}
	}
	return p;
}
vector<int> perm(int n){
	if(n<=10){
		return solve(n);
	}
	if(cas==9||cas==10)return solveA(n);
}



/*
0 1
6
4 2 3 5 0 1



g++ D:\GD-288\perm\grader.cpp D:\GD-288\perm\perm.cpp -o D:\GD-288\perm\perm -std=gnu++14 -O2 -static

*/
