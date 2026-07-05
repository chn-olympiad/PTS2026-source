#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int op,mp[505][505];
void init(int c,int t){op=c;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	memset(mp,0,sizeof(mp));
	for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	report(n*(n-1)/2); 
}
