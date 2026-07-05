#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
vector<int>in[130000];
void init(int c,int t){
	return;
}void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(k==3){
		bool b[505][505]={};
		int gg=0,l,d=0;
		for(int i=0;i<m;i++){
			b[u[i]][v[i]]=b[v[i]][u[i]]=1;
			gg++;
		}for(int i=1;i<=n;i++){
			l=-1;
			for(int j=1;j<=n;j++){
				if(i==j)continue;
				if(!b[i][j]){
					if(l>=0){
						b[i][l]=b[i][j]=b[l][i]=b[j][i]=1;
						in[++d]={i,j,l};
						if(!b[j][l]){
							gg+=3;
							b[j][l]=b[l][j]=1;
						}else{
							gg++;
							b[j][l]=b[l][j]=0;
						}l=-1;
					}else{
						l=j;
					}
				}
			}
		}report(gg);
		for(int j=1;j<=d;j++){
			invert(in[j]);
		}
	}
}/*
0 1
6 1 3 20
1 2
*/
