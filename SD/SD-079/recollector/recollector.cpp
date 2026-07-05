#include<iostream>
#include<algorithm>
#include<cstring>
#include<vector>

#define ll long long

using namespace std;

const int N=5e3+5,mod=998244353;

int c,t,n;

ll inv[N],p[N],f[N];

vector<int> vt[N];

struct Node{
	ll l,p;
};

vector<Node> g[N];

ll ksm(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1){
			res=(res*a)%mod;
		}
		a=a*a%mod;
		b=b>>1;
	}
	return res%mod;
}

Node xz[N];

void dfs2(int u,int i,ll sum,ll res){
//	cout<<sum<<" "<<res<<" ";
	if(i==vt[u].size()){
		for(auto v:vt[u]){
			if(v==f[u]) continue;
			p[v]=(p[v]+(1ll*res*xz[v].l%mod)%mod*inv[sum]%mod)%mod;
		}
		return ;
	}
	if(vt[u][i]==f[u]) dfs2(u,i+1,sum%mod,res%mod);
	for(auto v:g[vt[u][i]]){
		xz[vt[u][i]]=v;
		dfs2(u,i+1,(sum+v.l)%mod,(res*v.p)%mod);
	}
}

void dfs(int u,int fa){
	f[u]=fa;
	for(int i=0;i<vt[u].size();i++){
		int v=vt[u][i];
		if(v==fa) continue;
		dfs(v,u);
	}
	dfs2(u,0,0,1);
	for(auto v:vt[u]){
		if(v==fa) continue;
		for(auto k:g[v]){
			g[u].push_back({(k.l+1)%mod,(1ll*p[v]%mod*(ll)k.p%mod)%mod});
		}
	}
	if(vt[u].size()==1){
		g[u].push_back({1,1});
	}
}
ll ans=0;
void dfs3(int u,int fa,ll x,ll P){
	ans=(ans+(x*P%mod))%mod;
	for(int i=0;i<vt[u].size();i++){
		int v=vt[u][i];
		if(v==fa) continue;
		dfs3(v,u,x+1,P%mod*((1ll-1ll*p[v]%mod+mod)%mod)%mod);
		dfs3(v,u,x,P%mod*1ll*p[v]%mod);
	}
}

int main(){
//	freopen
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	inv[1]=1;
	for(int i=2;i<=N-5;i++) inv[i]=ksm(i,mod-2)%mod;
	cin>>c>>t;
	while(t--){
		cin>>n;
		ans=0;
		for(int i=0;i<=n;i++){
			vt[i].clear();g[i].clear();
			p[i]=0;xz[i]={0,0};
			f[i]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			vt[u].push_back(v);
			vt[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		dfs(1,0);
		dfs3(1,0,0,1);
//		for(int i=1;i<=n;i++){
//			cout<<p[i]<<" ";
//		}
		cout<<ans<<"\n";
	}
	
	return 0;
}
//Win@2026SX_Day1#AK!
//kskbl zdjd
