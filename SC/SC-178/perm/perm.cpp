#include "perm.h"
#include<bits/stdc++.h>
#define ls l-1
#define rs r-1
using namespace std;
const int N=3e2+5;
void init(int c, int t) {
	return;
}
int f[N],up[N],down[N],bj[N][N],vis[N],M;
bool flag=0;
bool dis[N]; 
bool check(){
	for(int l=1;l<=M;l++){
		int minn=0;
		memset(dis,0,sizeof dis);
		dis[f[l]]=1;
		for(int r=l+1;r<=M;r++){
			dis[f[r]]=1;
			while(dis[minn]==1) ++minn;
			if(bj[l][r]!=minn&&(l!=1&&r!=M)){
//				cout<<l<<' '<<r<<' '<<minn<<' '<<dis[minn]<<' '<<bj[l][r]<<'\n'; 
				return 0;
			}
		}
	}
	return 1;
}
void dfs(int x) {
	if(flag) return ;
	if(x==M+1) {
		flag=check();
		return ;
	}
	if(x==1||x==M) dfs(x+1);
	for(int i=up[x];i<=down[x];i++){
		if(i!=f[1]&&i!=f[M]&&!vis[i]) {
			vis[i]=1;
			f[x]=i;
			dfs(x+1);
			if(flag) return ;
			vis[i]=0;
		}
	}
}
std::vector<int> perm(int n) {
	M=n;
	f[n]=query(0,n-2);
	f[1]=query(1,n-1);
	for(int i=1;i<=n;i++){
		down[i]=n-1;up[i]=0;
	}
	for(int l=1;l<=n;l++){
		for(int r=l+1;r<=n;r++){
			bj[l][r]=query(ls,rs);
//			cout<<l<<' '<<r<<' '<<bj[l][r]<<'\n';
			if(bj[l][r-1]==bj[l][r]) {
				up[r]=max(up[r],bj[l][r]+1);
//				up[r]=max(up[r],up[r-1]);
//				down[r]=min(down[r],down[r-1]);
				
			}else {
				up[r]=max(up[r],bj[l][r-1]);
				down[r]=min(down[r],bj[l][r]);
//				down[r]=min(down[r],down[r-1]);
			}
		}
	}
	flag=0;memset(vis,0,sizeof vis);
	dfs(2);
	vector<int> e;
	for(int i=1;i<=n;i++)
		e.push_back(f[i]);
	return e;
}