#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <vector>
#define LL long long
using namespace std;
int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
const int N = 5005;
const int Mod = 998244353;
void add(int &x,int y){
	x+=y;
	x-=(x>=Mod)*Mod;
}
int ksm(int x,int y){
	int res = 1;
	while(y){
		if(y&1){
			res = (LL)res*x%Mod;
		}
		y>>=1;
		x = (LL)x*x%Mod;
	}
	return res;
}
int c,T,n;
vector<int>E[N];
int g[N],f[N][N],sz[N],F[N],mn[N];
int inv[N],ans[N];
void DP(int u,int fa){
	for(int x:E[u]){
		if(x==fa){
			continue;
		}
		DP(x,u);
	}
	if(E[u].size()-(fa!=0)==0){
		f[u][1] = 1;
		sz[u] = 1;
		mn[u] = 1;
		return;
	}
	sz[u] = 0;
	for(int i=1;i<=n;i++){
		F[i] = 0;
	}
	F[0] = 1;
	int sm = 0;
	for(int x:E[u]){
		if(x==fa){
			continue;
		}
		sm+=mn[x];
		for(int a=sz[u];a>=0;a--){
			for(int b=1;b<=sz[x];b++){
				add(F[a+b],(LL)F[a]*f[x][b]%Mod);
			}
			F[a] = 0;
		}
		sz[u]+=sz[x];
//		cout<<"UX:"<<u<<" "<<x<<" "<<F[0]<<" "<<F[1]<<" "<<F[2]<<"\n";
	}
//	for(int i=1;i<=sz[u];i++){
//		cout<<"FF:"<<u<<" "<<F[i]<<"\n";
//	}
//	cout<<"U:"<<u<<" "<<F[2]<<"\n";
	for(int x:E[u]){
		if(x==fa){
			continue;
		}
		int G = ksm(f[x][mn[x]],Mod-2);
		for(int a=sm;a<=sz[u];a++){
			if(F[a]){
				F[a-mn[x]] = (LL)F[a]*G%Mod;
				for(int b=1;b<=sz[x]&&a-mn[x]+b<=sz[u];b++){
					add(F[a-mn[x]+b],Mod-(LL)F[a-mn[x]]*f[x][b]%Mod);
				}
			}
		}

		for(int a=0;a<=sz[u]-sz[x];a++){
			for(int b=1;b<=sz[x];b++){
				int res = (LL)b*inv[a+b]%Mod*f[x][b]%Mod*F[a]%Mod;
//				cout<<"UX:"<<u<<" "<<x<<" "<<a<<" "<<b<<" "<<res<<"\n";
				add(g[x],res);
				add(f[u][b+1],res);
			}
		}
		for(int a=sz[u]-sz[x];a>=0;a--){
			for(int b=1;b<=sz[x];b++){
//				cout<<"AB:"<<a<<" "<<b<<" "<<F[a]<<" "<<f[x][b]<<" "<<F[2]<<"\n";
				add(F[a+b],(LL)F[a]*f[x][b]%Mod);
//				cout<<"BB:"<<F[2]<<" "<<F[a+b]<<" "<<(LL)F[a]*f[x][b]%Mod<<"\n";
			}
//			cout<<"AA:"<<a<<" "<<F[2]<<"\n";
			F[a] = 0;
			
		}
//		cout<<"ED:"<<u<<" "<<F[0]<<" "<<F[1]<<" "<<F[2]<<"\n";
	}
	mn[u] = 0;
	sz[u]++;
//	cout<<"F:"<<u<<"\n";
	for(int i=1;i<=sz[u];i++){
		if(!mn[u]&&f[u][i]){
			mn[u] = i;
		}
//		cout<<"I:"<<i<<" "<<(LL)f[u][i]*10%Mod<<"\n";
	}
}
void dfs(int u,int fa){
	ans[u] = ans[fa];
	add(ans[u],Mod+1-g[u]);
	if(u==1){
		ans[u] = 0;
	}
//	cout<<"U:"<<u<<" "<<(LL)g[u]*20%Mod<<"\n";
	for(int x:E[u]){
		if(x==fa){
			continue;
		}
		dfs(x,u);
	}
}
void init(){
	n = read();
	for(int i=1;i<=n;i++){
		E[i].clear();
		g[i] = 0;
		for(int j=1;j<=n;j++){
			f[i][j] = 0;
		}
		inv[i] = ksm(i,Mod-2);
	}
	for(int i=1;i<n;i++){
		int u,v;
		u = read();v = read();
		E[u].push_back(v);E[v].push_back(u);
	}
	DP(1,0);
	ans[0] = 0;
	dfs(1,0);
	int res = 0;
	for(int i=1;i<=n;i++){
		add(res,ans[i]);
//		cout<<ans[i]<<" ";
	}
	cout<<res<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c = read();T = read();
	while(T--){
		init();
	}
	return 0;
}

