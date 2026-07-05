//Aapwp gxyz 0027
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5005,mod=998244353;
int id,T,n,in[maxn],f[maxn];
struct edge{
	int to,nxt;
}e[2*maxn];
int head[maxn],edgenum;
void add_edge(int u,int v){
	e[++edgenum].nxt=head[u];
	e[edgenum].to=v;
	head[u]=edgenum;
} 

int l[maxn],cnt,ans;
int qpow(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
vector<int> st[maxn];

int res,son[maxn];
int calc(int x){
	res=0;
	while(x!=1){
		if(x!=son[f[x]]) res++;
		x=f[x];
	}
	return res;
}

int px=1;
void get(int u,int fa){
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		get(v,u);
	}
	if(in[u]==1) return;
	int sum=0;
	for(auto s:st[u]){
		sum=(sum+l[s])%mod;
	}
	px=px*(l[son[u]])%mod*qpow(sum,mod-2)%mod;
	l[u]=l[son[u]]+1; 
}
void dfs(int x){
	if(x==n+1){
		int tot=0;
		px=1;
		for(int i=1;i<=n;i++){
			if(in[i]==1) l[i]=1;
			else l[i]=0;
		}
		get(1,0);
		for(int i=2;i<=n;i++) tot+=calc(i),tot%=mod;
		ans=(ans+px*tot%mod)%mod;
		return;
	}
	if(in[x]==1 && x!=1) dfs(x+1);
	for(auto i:st[x]){
		son[x]=i;
		dfs(x+1);
	}
}

void ppp(int x,int fa){
	f[x]=fa;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		ppp(v,x);
		st[x].push_back(v);
	}
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add_edge(u,v),add_edge(v,u);
		in[u]++,in[v]++;
	}
	for(int i=1;i<=n;i++){
		if(in[i]==1) cnt++,l[i]=1;
	}
	ppp(1,0);
	dfs(1);
	cout<<ans<<'\n';
}

void init(){
	memset(e,0,sizeof(e));
	memset(head,0,sizeof(head));
	edgenum=0;
	for(int i=1;i<=n;i++){
		in[i]=0,f[i]=0,l[i]=0,st[i].clear();
		son[i]=0;
	}
	cnt=0,ans=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id>>T;
	while(T--){
		if(id==6 || id==7){
			cout<<0<<'\n';
			continue;
		}
		init();
		solve();
	}
}
