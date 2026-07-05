#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e3+10,mod=998244353;
ll n,a[N],len[N],m[N],z[N],sum[N],f[N],mm[N],zz[N];
vector<int>g[N],son[N];
inline ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=(res*a)%mod;
		a=(a*a)%mod;
		b>>=1;
	}
	return res%mod;
}
inline void dfs1(int x,int fa){
	int maxn=-1,ch=0;
	for(int u:g[x]){
		if(u==fa)continue;
		f[u]=x;
		if((int)g[u].size()-1>maxn)ch=u,maxn=g[u].size()-1;
		dfs1(u,x);
	}
	if(ch)son[x].push_back(ch);
	if(ch)for(int u:g[x])if((int)g[u].size()-1==maxn&&ch!=u)son[x].push_back(u);
}
inline void dfs2(int x,int fa){
	for(int u:g[x]){
		if(u==fa)continue;
		dfs2(u,x);
	}
	for(int u:son[x])
		len[x]=max(len[x],len[u]+1);
}
inline void dfs3(int x,int fa){
	for(int u:g[x]){
		if(u==fa)continue;
		sum[x]+=len[u];
	}
	for(int u:g[x]){
		if(u==fa)continue;
		m[u]=sum[x];
		z[u]=len[u];
		dfs3(u,x);
	}
}
inline void dfs4(int id,int x,int qing,ll mu,ll zi){
	if(x==1){
		if(!qing)return;
		zi*=qing;
		zz[id]*=mu;
		zz[id]+=zi*mm[id];
		mm[id]*=mu;
		int gcd=__gcd(mm[id],zz[id]);
		mm[id]/=gcd;zz[id]/=gcd;
		return;
	}
	int gcd1=__gcd(m[x]*mu,z[x]*zi),gcd2=__gcd(m[x]*mu,(sum[f[x]]-z[x])*zi);
	dfs4(id,f[x],qing,m[x]*mu/gcd1,z[x]*zi/gcd1);
	dfs4(id,f[x],qing+1,m[x]*mu/gcd2,(sum[f[x]]-z[x])*zi/gcd2);
}
inline void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		g[i].clear();
		son[i].clear();
		len[i]=mm[i]=1;
		m[i]=z[i]=sum[i]=f[i]=zz[i]=0;
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,0);
	dfs3(1,0);
	for(int i=1;i<=n;i++){
		int tmp=i;
		dfs4(i,tmp,0,1,1);
	}
	ll ansm=1,ansz=0;
	for(int i=1;i<=n;i++){
		ansz*=mm[i];
		ansz+=zz[i]*ansm;
		ansm*=mm[i];
		int gcd=__gcd(ansm,ansz);
		ansm/=gcd;ansz/=gcd;
	}
//	cout<<ansz<<"/"<<ansm<<"\n";
	cout<<ansz*ksm(ansm,mod-2)%mod<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id,T;cin>>id>>T;
	while(T--)solve();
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



0 1
5
1 2
1 3
2 4
2 5
*/
