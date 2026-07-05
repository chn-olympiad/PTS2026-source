#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;
const int maxn=505+10;
int f[505][505];
void init(int c, int t) {
    return;
}
struct edge{
	int to,nxt;
}e[2*maxn];
int head[maxn],edgenum;
void add_edge(int u,int v){
	e[++edgenum].nxt=head[u];
	e[edgenum].to=v;
	head[u]=edgenum;
}

int c1[maxn],c2[maxn],c3[maxn];
int ans,cnt;

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=0;i<m;i++){
    	int x=u[i],y=v[i];
    	add_edge(x,y),add_edge(y,x);
    	f[x][y]=f[y][x]=1;
	}
	ans=0,cnt=0;
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!f[i][j]) invert(vector<int>{i,j});
			}
		}
		return;
	}
	if(k==3){
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				for(int k=j+1;k<=n;k++){
					int s=f[i][j]+f[i][k]+f[j][k];
					if(s<3-s){
						c1[++cnt]=i,c2[cnt]=j,c3[cnt]=k;
						f[i][j]^=1,f[i][k]^=1,f[j][k]^=1;
						ans+=3-s;
					}
					else ans+=s;
				}
			}
		}
		report(ans);
		for(int i=1;i<=cnt;i++){
			invert(vector<int>{c1[i],c2[i],c3[i]});
		}
	}
}
