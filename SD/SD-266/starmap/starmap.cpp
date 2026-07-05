#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=5050;
void init(int c,int t){
    return;
}
vector<int> edge[N],ans;
inline void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=0;i<m;i++){
		edge[u[i]].push_back(v[i]);
		edge[v[i]].push_back(u[i]);
	}
	report(n*(n-1)/2);
	int id=1;
	for(int i=1;i<=n*(n-1)/2;i++){
		ans.clear();
		for(int j=1;j<=k;j++) ans.push_back(id%n+1),id++;
		invert(ans);
	}
}
