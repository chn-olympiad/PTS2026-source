#include<bits/stdc++.h>
#include "starmap.h"
#define FOR(i,l,r) for(int i = l; i<=r; i++)
#define ROF(i,r,l) for(int i = r; i>=l; i--)
#define cmax(x,y) x=max(x,y)
#define cmin(x,y) x=min(x,y)
#define all(x) (x).begin(),(x).end()
using namespace std;

void init(int c, int t) {
    return;
}
const int N=505;
int n,m,k,p,fg;
int e[N][N];
vector<vector<int> > cho;
vector<int>vc,vis;
void dfs(int x, int s){
	if(s>k)return;
	if(x==n+1){
		if(s==k){
			cho.push_back(vc);
			vis.push_back(0);
		}
		return;
	}
	dfs(x+1,s);
	vc.push_back(x);
	dfs(x+1,s+1);
	vc.pop_back(); 
}
void starmap(int Nn, int Mm, int Kk, int Pp, vector<int> u,vector<int> v) {
	n = Nn,m=Mm,k=Kk,p=Pp;
	FOR(i,1,n)FOR(j,1,n)e[i][j]=1;
	FOR(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=-1;
    m*=2;
	fg=1;
	cho.clear();
	vis.clear();
	dfs(1,0);
	while(p&&fg){
		fg=0;
		for(int i=0;i<cho.size()&&p; i++){
			if(vis[i])continue;
			int cnt=0;
			for(auto j:cho[i])for(auto k:cho[i]){
				if(j!=k)cnt+=e[j][k];
			}
			if(cnt>0){
				p--;
				fg=1;
				m+=cnt;
				vis[i]=1;
				for(auto j:cho[i])for(auto k:cho[i]){
					if(j!=k)e[j][k]*=-1;
				}
			} 
		}
	}
	report(m/2);
	for(int i = 0;i<cho.size();i++){
		if(vis[i]){
            invert(cho[i]);
        }
	}
}
