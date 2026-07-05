#include<bits/stdc++.h>
#define fi first
#define se second
#define int long long
#define mod 998244353
using namespace std;
typedef pair<int,int> pii;
struct Edge{
	int u,v,nxt;
}a[10005];
int n,c,t,ct,head[5005],p[5005],dep[5005],pp[10005],fa[5005],si[5005];//p yezijiedian,pp bian
vector<int>o[5005];
void add(int u,int v){
	a[++ct]={u,v,head[u]};
	head[u]=ct;
}
int po(int a,int b){
	if(b==1)return a;
	if(b==0)return 1;
	int d=po(a,b>>1);
	return d*d%mod*po(a,b&1)%mod;
}
vector<pii>k;int ans=1;
void dfs(int u,int i){
//	cout<<u<<' '<<i<<'\n';
	if(!i){
		int r=head[u],tt=0;
		for(auto y:k)tt+=y.se;
		for(auto y:k){
			if(a[r].v==fa[u])r=a[r].nxt;
			pp[r]+=ans*y.se%mod*po(tt,mod-2)%mod;
			pp[r]%=mod;
			r=a[r].nxt;
		}
		return;
	}
	int v=a[i].v;
	if(v==fa[u])return dfs(u,a[i].nxt);
	for(auto j:o[v]){
		k.push_back({j,dep[j]-dep[v]+1});
//		if(u==2)cout<<v<<' '<<j<<' '<<ans<<' '<<p[j]<<'\n';
		(ans*=p[j])%=mod;
		dfs(u,a[i].nxt);
		(ans*=po(p[j],mod-2))%=mod;
		k.pop_back();
	}

}
void dfs1(int u,int f){
	dep[u]=dep[f]+1;fa[u]=f;si[u]=1;
	if(a[head[u]].v==fa[u]&&a[head[u]].nxt==0)o[u].push_back(u),p[u]=1;
	for(int i=head[u];i;i=a[i].nxt){
		int v=a[i].v;
		if(v==f)continue;
		dfs1(v,u);si[u]+=si[v];
		for(auto h:o[v])o[u].push_back(h);
	}
}
void calc(int u){
	for(int i=head[u];i;i=a[i].nxt){
		int v=a[i].v;
		if(v==fa[u])continue;
		calc(v);
	}
	ans=1;dfs(u,head[u]);//int r=head[u];
	for(int i=head[u];i;i=a[i].nxt){
		int v=a[i].v;
		if(v==fa[u])continue;
		for(auto h:o[v])(p[h]*=pp[i])%=mod;
	}
}int res=0;
void solve(){
	cin>>n;ct=res=0;
	for(int i=1;i<=n;i++)o[i].clear(),head[i]=0;
	memset(pp,0,sizeof pp);
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v),add(v,u);
	}
	dfs1(1,0);
	calc(1);
	for(int i=1;i<=ct;i++){
	//	cerr<<i<<' '<<a[i].u<<' '<<a[i].v<<' '<<pp[i]<<'\n';
		if(!pp[i])continue;
		int v=a[i].v;
		pp[i]=((1-pp[i])%mod+mod)%mod;
		(res+=si[v]*pp[i]%mod)%=mod;

	}
	cout<<res<<'\n';
}
signed main(){
	//cerr<<18*po(5,mod-2)%mod;
	ios::sync_with_stdio(0),cin.tie(nullptr);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	k.push_back({0,0});
	cin>>c>>t;
	while(t--)solve();
}
/*0 1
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
*/
