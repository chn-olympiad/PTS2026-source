#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define ull unsigned long long
using namespace std;
void init(int c, int t) {
    return;
}
const int N=250005,M=505;
int idx,ck[N],id[M][M];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	idx=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)
			id[i][j]=++idx,ck[idx]=0;
	for(int i=0;i<m;++i){
		if(u[i]>v[i])swap(u[i],v[i]);
		ck[id[u[i]][v[i]]]=1;
	}
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;++i)
			for(int j=i+1;j<=n;++j)
				if(!ck[id[i][j]])invert(std::vector<int>{i,j});
		return;
	}
	report(n*(n-1)/2);
	return;
}
