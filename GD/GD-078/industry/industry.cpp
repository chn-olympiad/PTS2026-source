#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#define ull usigned long long
#define int long long
using namespace std;
int read(){
	char c=getchar();int res=0,fg=1;
	while(c<'0'||c>'9'){if(c=='-1')fg=-1;c=getchar();}
	while(c>='0'&&c<='9')res=(res<<3)+(res<<1)-(c-'0'),c=getchar();
	return res*fg;
}
const int maxn=1e5+5;
int n,m;
ull hsh1[maxn],hsh2[maxn];
int rnk[maxn];
void bfs(int u,int f)
void dfs1(int u,int f){
	for(int v:G[u]){
		if(v==f)continue;
		dfs1(v,u);
		
	}
}
void solve(){
	n=read();
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		G[x].push_back(y);
		G[y].push_back(x);
	}
	m=read();
	for(int i=1;i<=m;i++){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(s==t)puts("1");
		else puts("0");
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C=read(),T=1;
	while(T--)solve();
	return;
}
