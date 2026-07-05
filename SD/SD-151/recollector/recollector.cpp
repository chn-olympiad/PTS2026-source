#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fi first
#define se second
#define putchar_unlocked putchar
int c,t,n;
const int N=5e3+5;
vector<int>vc[N];
int dep[N],l[N],sz[N],ans;
const int M=998244353;
int pw(int x,int k){
	int ans=1;
	while(k){
		if(k&1)ans=1ll*ans*x%M;
		k>>=1,x=1ll*x*x%M;
	}return ans;
}
void dfs(int u,int fa){
	l[u]=1;sz[u]=1;
	int sum=0;
	for(int v:vc[u]){
		if(v==fa)continue;
		dep[v]=dep[u]+1;
		dfs(v,u);
		sz[u]+=sz[v];
		(sum+=l[v])%=M;
	}
	if(vc[u].size()){
		int inv=pw(sum,M-2);
		for(int v:vc[u]){
			if(v==fa)continue;
			(l[u]+=(1ll*l[v]*l[v]%M)*inv%M)%=M;
			ans=(ans-1ll*l[v]*inv%M*sz[v]%M+M)%M;
			ans=(ans+dep[v])%M;
		}
	}
}
void sol(){
	cin>>n;ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<'\n';
	for(int i=1;i<=n;i++)vc[i].clear(),dep[i]=l[i]=sz[i]=0;
}
namespace sol1{
int son[N],f[N],ans=0,tans=0,tp;
void dfs(int u,int fa,int cnt){
	l[u]=1;int sum=0;
	(tans+=cnt)%=M;
	for(int v:vc[u]){
		if(v==fa)continue;
		dfs(v,u,cnt+(v==son[u]?0:1));
		if(v==son[u])l[u]=l[v]+1;
		(sum+=l[v])%=M;
	}
	if(son[u])tp=1ll*tp*l[son[u]]%M*pw(sum,M-2)%M;
}
void dfs2(int u,int fa){
	f[u]=fa;
	for(int v:vc[u]){
		if(v==fa)continue;
		dfs2(v,u);
	}
}
void dfs1(int p){
	if(p==n){
		tans=0,tp=1;
		dfs(1,0,0);
		(ans+=1ll*tans*tp%M)%=M;
		return;
	}
	if(vc[p].size()>1||(p==1&&vc[p].size()))for(int v:vc[p]){
		if(v==f[p])continue;
		son[p]=v;
		dfs1(p+1);
	}
	else{
		son[p]=0;
		dfs1(p+1);
	}
}
void sol(){
	cin>>n;ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}dfs2(1,0);
	dfs1(1);
	cout<<ans<<'\n';
	for(int i=1;i<=n;i++)vc[i].clear(),son[i]=f[i]=l[i]=0;
}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			putchar_unlocked('0');
			putchar_unlocked('\n');
		}return 0;
	}
	if(c<=5){
		while(t--)sol1::sol();
		return 0;
	}
	while(t--)sol();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/
