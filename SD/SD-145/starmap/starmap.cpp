#include "starmap.h"
#include<bits/stdc++.h>
#define vc vector
using namespace std;
void init(int c, int t) {
    return;
}
const int N = 505;
int id[N];
bool e[N][N];
vc<int> ov[N*N];
void rv(int u,int v){
	id[u]+=2*e[u][v]-1;
	id[v]+=2*e[u][v]-1;
	e[u][v]^=1;e[v][u]^=1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i = 1;i<=n;i++)id[i] = n-1;
    memset(e,0,sizeof(e));
    for(int i = 0;i<m;i++){
    	e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    	id[u[i]]--;id[v[i]]--;
	}
    if(k==2){
    	report(n*(n-1)/2);
    	for(int i = 1;i<n;i++)
    		for(int j = i+1;j<=n;j++)
    			if(!e[i][j])invert(vc<int>({i,j}));
	}else if(k==3){
		int p,ac = 0;
		while(1){
			p = 0;
			for(int i = 1;i<=n;i++)
				if(id[i]>=2){
					p = i;
					break;
				}
			if(!p)break;
			int u = 0,v = 0;
			for(int i = 1;i<=n;i++)
				if(i!=p&&!e[p][i]){
					u = i;
					break;
				}
			for(int i = u+1;i<=n;i++){
				if(i!=p&&!e[p][i]){
					v = i;
					break;
				}
			}
//			cerr << p << ' ' << u << ' ' << v << "\n";
			ov[++ac] = {p,u,v};
			rv(u,v);rv(p,u);rv(p,v);
		}
		int ans = 0;
		for(int i = 1;i<n;i++)
    		for(int j = i+1;j<=n;j++)
    			ans+=e[i][j];
    	report(ans);
//    	cerr << ans << "?\n";
		while(ac)invert(ov[ac--]);
	}
}
