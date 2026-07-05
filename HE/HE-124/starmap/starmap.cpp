#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
using uns=unsigned;
using ll=long long;
const int MXN=505;
void init(int c,int t){
    return;
}
bool g[MXN][MXN];
vector<int>s;
vector<vector<int>>opt;
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	opt.clear();
	memset(g,0,sizeof(g[0])*(n+1));
	for(int i=0;i<m;i++){
		g[u[i]][v[i]]=g[v[i]][u[i]]=true;
	}
	if(n<=18){
		for(uns st=0;st<(1<<n);st++){
			if(__builtin_popcount(st)!=k)continue;
			s.clear();
			for(int i=1;i<=n;i++){
				if(st&(1<<(i-1)))s.push_back(i);
			}
			int cnt=0;
			for(int i=1;i<k;i++)
				for(int j=0;j<i;j++){
					cnt+=g[s[i]][s[j]];
				}
			if(cnt*4<k*(k-1)){
				opt.push_back(s);
				for(int i=1;i<k;i++){
					for(int j=0;j<i;j++){
						g[s[i]][s[j]]=!g[s[i]][s[j]];
						g[s[j]][s[i]]=!g[s[j]][s[i]];
					}
				}
				st=0;
			}
		}
		int cnt=0;
		for(int i=2;i<=n;i++){
			for(int j=1;j<i;j++){
				cnt+=g[i][j];
			}
		}
			
		report(cnt);
		for(const auto &vec:opt)invert(vec);
		return;
	}
    report(n*(n-1)/2);
    return;
}
