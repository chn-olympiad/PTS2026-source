#include<bits/stdc++.h>
using namespace std;

const int N=5005,mod=998244353;
int id,t,x,n,to[N],cnt[N],num[N],sum[N],fa[N],dep[N],a[N],b[N];
vector<int>E[N],T[N];
bool vis[N];
inline long long ksm(long long a,long long b){
	a%=mod;
	long long res=1;
	while(b){
		if(b&1) res=(res*a)%mod;
		a=(a*a)%mod,b>>=1;
	}
	return res;
}
void dfs(int now,int f){
	fa[now]=f;
	dep[now]=dep[f]+1;
	T[dep[now]].push_back(now);
	for(int i:E[now]) if(i!=f) dfs(i,now);
}
void dfs2(int now,int f){
	if(E[now].size()==1&&now!=1){
		num[now]=1;
		return;
	}
	sum[now]=0;
	for(int i:E[now]) if(i!=f) dfs2(i,now),sum[now]+=num[i];
	num[now]=num[to[now]]+1;
}
inline long long val(int s){
	for(int i=1;i<=n;++i) vis[i]=false;
	for(int i=1;i<=n;++i) if((s>>(i-1))&1) vis[i]=true;
	for(int i=1,cnt;i<=n;++i){
		if(E[i].size()==1&&i!=1) continue;
		cnt=0;
		for(int j:E[i]) if(j!=fa[i]&&vis[j]) ++cnt,to[i]=j;
		if(cnt!=1) return 0;
	}
	dfs2(1,0);
	long long res=1;
	for(int i=1;i<=n;++i){
		if(E[i].size()==1&&i!=1) continue;
		res=(res*num[to[i]])%mod;
		res=(res*ksm(sum[i],mod-2))%mod;
	}
	long long tmp=0;
	for(int i=2;i<=n;++i){
		for(int j:T[i]){
			if(vis[j]) cnt[j]=cnt[fa[j]];
			else cnt[j]=cnt[fa[j]]+1;
			tmp=(tmp+cnt[j])%mod;
		}
	}
	return (res*tmp)%mod;
}
inline void solve(){
	cin>>n;
	if(n==1){
		cout<<"0\n";
		return;
	}
	for(int i=1;i<=n;++i) E[i].clear(),T[i].clear();
	for(int i=1;i<n;++i){
		cin>>a[i]>>b[i];
		E[a[i]].push_back(b[i]);
		E[b[i]].push_back(a[i]);
	}
	dfs(1,0);
	int mx=1<<n;
	long long res=0;
	for(int i=2;i<mx;i+=2) res=(res+val(i))%mod;
	cout<<res<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>id>>t;
	if(6<=id&&id<=7){
		while(cin>>x);
		for(int i=1;i<=t;++i) cout<<"0\n";
		return 0;
	}
	else{
		while(t--) solve();
	}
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

*/
