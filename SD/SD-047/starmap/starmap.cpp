#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
	return;
}
int tong[3005][3005];

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=0;i<u.size;i++)tong[u[i]][v[i]]=1,tong[v[i]][u[i]]=1;
	
}
