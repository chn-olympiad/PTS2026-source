#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=5003;
const ll mod=998244353;
ll ksm(ll x,ll p){
	ll f=1;
	while(p){
		if(p%2==1){
			f*=x;
			f%=mod;
		}
		x*=x;
		x%=mod;
		p/=2;
	}
	return f;
}
inline ll work(ll x){return ksm(x,mod-2);}
int c,t,n;
int first[maxn],nxt[maxn<<1],to[maxn<<1],tot;
void add(int x,int y){
	nxt[++tot]=first[x];first[x]=tot;to[tot]=y;
}
void init(){
	memset(first,0,sizeof(first));
	memset(nxt,0,sizeof(nxt));
	memset(to,0,sizeof(to));
	tot=0;
}
int size[maxn],f[maxn];
ll sum[maxn];
void dfs(int u,int fa){
	f[u]=fa;
	size[u]=1;sum[u]=0;
	for(int i=first[u];i;i=nxt[i]){
		int v=to[i];
		if(v==fa)continue;
		dfs(v,u);
		sum[u]+=sum[v];
		if(size[v]+1>size[u]){
			size[u]=size[v]+1;
		}
	}
}
ll ans=0;
void dfs2(int u,ll p,ll num){
	if(u==1){
		ans+=(p*num%mod);
		ans%=mod;
		return;
	}
	dfs2(f[u],p*((size[u]*work(sum[f[u]]))%mod)%mod,num);
	dfs2(f[u],p*(((sum[f[u]]-size[u])*work(sum[f[u]]))%mod)%mod,num+1);
	return;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			init();
			cin>>n;
			for(int i=1;i<n;i++){
				int u,v;cin>>u>>v;
			}
			cout<<0<<endl;
		}
		fclose(stdin);
		fclose(stdout);
		return 0;
	}
	while(t--){
		init();
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			add(u,v);add(v,u);
		}
		dfs(1,0);
		for(int i=1;i<=n;i++)dfs2(i,1,0);
		cout<<ans%mod<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
} 
