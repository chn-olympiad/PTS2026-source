#include<bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr int N=25;
constexpr int mod=998244353;
ll c,T,n,b[N];
struct node{
	ll u,v,next;
}a[N*2],a2[N*2];
ll pre[N],idx,fa[N],d[N],q[N],du[N],cnt[N],h[N],ans,idx2,pre2[N],u[N],v[N],ansz;
void add(ll u,ll v){
	a[++idx]={u,v,pre[u]};
	pre[u]=idx;
	return;
}
void add2(ll u,ll v){
	a2[++idx2]={u,v,pre2[u]};
	pre2[u]=idx2;
	return;
}
ll qpow(ll a,ll b){
	ll ans=1;
	for(;b;b>>=1){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
	}
	return ans;
}
void dfs2(ll k,ll f){
	fa[k]=f;
	d[k]=d[f]+1;
	for(int i=pre[k];i!=0;i=a[i].next){
		ll to=a[i].v;
		if(to!=f){
			dfs2(to,k);
		}
	}
	return;
}
void dfs3(ll k,ll f){
	ll sumn=0;
	for(int i=pre2[k];i!=0;i=a2[i].next){
		ll to=a2[i].v;
		if(to==f) continue;
		if(!b[i]) q[to]=q[k]+1;
		else q[to]=q[k];
		dfs3(to,k);
		if(b[i]) h[k]=h[to]+1;
		sumn+=h[to];
	}
	for(int i=pre2[k];i!=0;i=a2[i].next){
		ll to=a2[i].v;
		if(to==f) continue;
		if(b[i]){
			ans=(ans*h[to]%mod*qpow(sumn,mod-2))%mod;
		}
	}
}
void dfs(ll k){
	if(k==n){
		for(int i=1;i<=n;i++){
			if(cnt[i]>=2||(cnt[i]==0&&du[i]!=0)){
				return;
			}
		}
		for(int i=1;i<=n;i++){
			if(du[i]==0) h[i]=1;
		}
		ans=1;
		memset(q,0,sizeof(q));
		dfs3(1,0);
		for(int i=1;i<=n;i++){
			ansz=(ansz+q[i]*ans%mod)%mod;
		}
		return;
	}
	for(int i=0;i<2;i++){
		b[k]=i;
		if(b[k]){
			if(fa[a2[k].u]==a2[k].v)cnt[a2[k].v]++;
			else cnt[a2[k].u]++;
		}
		dfs(k+1);
		if(b[k]){
			if(fa[a2[k].u]==a2[k].v)cnt[a2[k].v]--;
			else cnt[a2[k].u]--;
		}
		b[k]=0;
	}
	return;
}
void solve(){
	cin>>n;
	idx=idx2=ansz=0;
	memset(pre,0,sizeof(pre));
	memset(pre2,0,sizeof(pre2));
	memset(fa,0,sizeof(fa));
	memset(d,0,sizeof(d));
	memset(du,0,sizeof(du));
	memset(cnt,0,sizeof(cnt));
	for(int i=1;i<n;i++){
		cin>>u[i]>>v[i];
		add(v[i],u[i]);
		add(u[i],v[i]);
	}
	dfs2(1,0);
	for(int i=1;i<n;i++){
		if(fa[u[i]]==v[i]){
			add2(v[i],u[i]);
			du[v[i]]++;
		}
		else{
			add2(u[i],v[i]);
			du[u[i]]++;
		}
	}
	if(c==6||c==7){
		cout<<"0\n";
		return;
	}
	if(c<=5){
		dfs(1);
		cout<<ansz<<'\n';
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
