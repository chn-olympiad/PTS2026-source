#include<bits/stdc++.h>
#include "starmap.h"
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fst first
#define snd second
typedef long long ll;
using namespace std;
int const N=500+10;
int _id=0;
void init(int c, int t) {
	_id=c;
}
int deg[N],e[N][N],n,m,k,p,cp=0;
int f[N];
vector<int> vt[N];
void calc(vector<int> _vt){
	for(int i=0;i<k;i++){
		for(int j=i+1;j<k;j++){
			int u=_vt[i],v=_vt[j];
			if(e[u][v]) deg[u]--,deg[v]--;
			else deg[u]++,deg[v]++;
			e[u][v]^=1,e[v][u]^=1;
		}
	}
	// invert(_vt);
}
int vis[N],flg=0;
void dfs(int x,int cnt,int sum){
	// printf("%d %d %d\n",x,cnt,sum);
	if(flg) return;
	if(cnt==k){
		if(k*(k-1)/2-sum>sum){
			flg=1;
			vt[++cp].resize(k);
			for(int i=1,j=-1;i<=n;i++){
				if(vis[i]){
					vt[cp][++j]=i;
					// printf("%d ",i);
				}
			}
			// printf("\n");
			calc(vt[cp]);
			flg=1;
		}
		return;
	}
	if(x>n) return;
	dfs(x+1,cnt,sum);
	int dt=0;
	for(int i=1;i<x;i++){
		if(vis[i]&&e[i][x]) dt++;
	}
	if(k*(k-1)/2-sum-dt>sum+dt){
		vis[x]=1;
		dfs(x+1,cnt+1,sum+dt);
		vis[x]=0;
	}
}
void sub2solve(){
	while(1){
		flg=0;
		dfs(1,0,0);
		if(!flg) break;
	}
	int ans=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			ans+=e[i][j];
		}
	}
	report(ans);
	for(int i=1;i<=cp;i++){
		invert(vt[i]);
	}
}
void sub3solve(){
	vt[0].resize(3);
	int ans=0;
	for(int i=1;i<=n;i++){
		ans+=n-1-(n-1-deg[i])%(k-1);
	}
	// printf("%d\n",ans/2);
	report(ans/2);
	for(int i=1;i<=n;i++){
		int x=1,y=2;
		while(n-1-deg[i]>=2){
			while(e[x][i]==1||x==i) ++x;
			y=x+1;
			while(e[y][i]==1||y==i) ++y;
			vt[0][0]=i,vt[0][1]=x,vt[0][2]=y;
			calc(vt[0]);
			invert(vt[0]);
		}
	}
}
void dij(){
	for(int i=0;i<n;i++){
		f[i]=i,vis[i]=0;
	}
	for(int i=0;i<n;i++){
		int mx=-1,p=-1;
		for(int j=0;j<n;j++){
			if(!vis[j]&&f[j]>mx) p=j,mx=f[p];
		}
		if(p==-1) break;
		// printf("???%d\n",p);
		vis[p]=1;
		for(int j=0;j<n;j++){
			int o=0;
			for(int x=0;x<=j&&x<k;x++){
				int y=k-1-x;
				// if(p==11&&j==0) printf("x=%d y=%d %d\n",x,y,f[p]);
				if(x<=j&&y<=n-1-j&&j-x+y==p){
					o=1;
				}
			}
			if(o){
				f[j]=max(f[j],f[p]);
			}
		}
	}
	// printf("k=%d\n",k);
	// for(int i=0;i<n;i++) printf("i=%d f=%d\n",i,f[i]);
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u,std::vector<int> _v) {
	n=_n,m=_m,k=_k,p=_p,cp=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			e[i][j]=0;
		}
		deg[i]=0,vis[i]=0;
	}
	for(int i=0;i<m;i++){
		int u=_u[i],v=_v[i];
		e[u][v]=e[v][u]=1;
		deg[u]++,deg[v]++;	
	}
	if(k==3){
		sub3solve();
		return;
	}
	else if(n<=8){
		sub2solve();
		return;
	}
	dij();
	int ans=0;
	for(int i=1;i<=n;i++){
		ans+=f[deg[i]];
	}
	// printf("%d\n",ans/2);
	report(ans/2);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
