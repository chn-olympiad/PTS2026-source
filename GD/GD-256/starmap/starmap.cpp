#include<bits/stdc++.h>//12pts
#include "starmap.h"
using namespace std;
int te;
void init(int c,int t) {
    te=c;
	return;
}
int ru[505],p[505][505];
void starmap(int n,int m,int k,int q,vector<int>u,vector<int>v) {
	for(int j=0;j<m;j++)p[u[j]][v[j]]=p[v[j]][u[j]]=1;
	if(te>=5&&te<=7){
		int anss=0,mxk=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<m;j++)if(u[j]!=i&&v[j]!=i)ru[u[j]]++,ru[v[j]]++;
			int ans=0;
			for(int j=1;j<=n;j++){
				if(i==j)continue;
				ans+=(p[i][j]+n-2-ru[j])&1;
			}
			if(ans>=anss)anss=ans,mxk=i;
			for(int j=0;j<m;j++)if(u[j]!=i&&v[j]!=i)ru[u[j]]--,ru[v[j]]--;
		}
		report(anss+(n-1-anss)/2+(n-1)*(n-2)/2);
		for(int i=1;i<=n;i++){
			if(i==mxk)continue;
			for(int j=i+1;j<=n;j++){
				if(j==mxk)continue;
//				cout<<i<<" "<<j<<" "<<mxk<<'\n'; 
				if(!p[i][j])invert(vector<int>{i,j,mxk});
			}
		}
		int lst=0;
		for(int j=0;j<m;j++)if(u[j]!=mxk&&v[j]!=mxk)ru[u[j]]++,ru[v[j]]++;
		for(int i=1;i<=n;i++){
			if(i==mxk)continue;
			if(!((p[i][mxk]+n-2-ru[i])&1)){
				if(!lst)lst=i;
				else /*cout<<lst<<" "<<i<<" "<<mxk<<"\n",*/invert(vector<int>{lst,i,mxk}),lst=0;
			}
		}
		for(int j=0;j<m;j++)if(u[j]!=mxk&&v[j]!=mxk)ru[u[j]]--,ru[v[j]]--;
		for(int i=0;i<m;i++)p[u[i]][v[i]]=p[v[i]][u[i]]=0;
	}
}
/*
5 1
6 0 3 15 
*/
