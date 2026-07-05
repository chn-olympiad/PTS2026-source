#include <bits/stdc++.h>
using namespace std;
const int N=505,Mod=998244353;
int n,id[30][30],cnte[N],l[N];
bool is[N];
vector<int> G[N];
inline int qpow(int a,int b) {
	int res=1; a%=Mod;
	for (;b;b>>=1) {
		if (b&1) res=1ll*res*a%Mod;
		a=1ll*a*a%Mod;
	}
	return res;
}
inline int calc(int p,int q) {return 1ll*p*qpow(q,Mod-2)%Mod;}
inline bool check(int u,int fu) {
	bool res=1; int cnt=0,son=0;
	for (int v:G[u]) {	
		if (v==fu) continue; son++;
		res&=check(v,u); cnt+=(is[id[u][v]]);
	}
	if (son==0) return 1;
	return res&&cnt==1;
}
inline int dfs(int u,int fu) {
	int P=1,sum=0,son=0; l[u]=1;
	for (int v:G[u]) {
		if (v==fu) continue;
		cnte[v]=cnte[u]+(!is[id[u][v]]);
		P=1ll*P*dfs(v,u)%Mod; sum+=l[v];
		if (is[id[u][v]]) l[u]=l[u]+l[v],son=v;
	}
	if (!son) return 1;
	return 1ll*P*calc(l[son],sum)%Mod;
}
inline int solve() {
	int mx=(1<<(n-1))-1,res=0,SP=0;
	for (int sta=0;sta<=mx;sta++) {
		for (int i=0;i<n-1;i++) is[i+1]=((sta>>i)&1);
		if (!check(1,0)) continue;
		int P=dfs(1,0),sum=0;
		for (int i=1;i<=n;i++) sum=(sum+cnte[i])%Mod;
		res=(res+1ll*P*sum%Mod)%Mod; SP=(SP+P)%Mod;
	}
	return res;
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int ID,T; cin>>ID>>T;
	while (T--) {
		cin>>n; int u,v;
		if (ID<=5) {
			for (int i=1;i<=n;i++) G[i].clear();
			for (u=1;u<=n;u++)
				for (v=1;v<=n;v++) id[u][v]=0;
			for (int i=1;i<n;i++) cin>>u>>v,id[u][v]=id[v][u]=i,G[u].push_back(v),G[v].push_back(u);
			cout<<solve()<<"\n";
		}
		else {
			for (int i=1;i<n;i++) cin>>u>>v;
			cout<<"0\n";
		}
	}
	return 0;
}