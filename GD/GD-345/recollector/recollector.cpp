#include<bits/stdc++.h>
#define int long long
#define x first
#define y second
using namespace std;
const int N=2e6+10,inf=0x3f3f3f3f,mod=998244353;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef long long ll;
/*
Case1 -> O(n\times2^(n+1))
Case2 -> O(1)

E(X) What
E(Score of this task)=8
zhe bing bu hao xiao
*/
int n;
int head[N],last[N],edge[N],d[N],idx;
pii operator + (pii x,pii y){
	if(x.x==0ll&&y.y==0ll) return x;
	if(x.x==0ll) return y;
	if(y.y==0ll) return x;
	pii res={(x.x*y.y+x.y*y.x)%mod,x.y*y.y%mod};
	return res;
}
pii operator * (pii x,pii y){
	pii res={x.x*y.x%mod,x.y*y.y%mod};
	return res;
}
int qpow(int a,int b){
	int res=1ll;
	while(b){
		if(b&1ll) res=res*a%mod;
		a=a*a%mod,b>>=1ll;
	}
	return res;
}
void add(int u,int v){
	edge[++idx]=v;
	last[idx]=head[u];
	head[u]=idx;
	d[u]++;
}
pii ans;
int C,T=1;
int l[N],s[N],sum[N],h[N],f[N];
pii E[N];
pii calc(int u,int fa){
	pii res={0ll,0ll};
	//cout<<u<<" "<<l[u]*E[u].x<<"/"<<E[u].y<<"\n";
	for(int i=head[u];i;i=last[i]){
		if(edge[i]==fa) continue;
		int v=edge[i]; pii tmp,cnt={l[v],1ll};
		if(s[v]) tmp={h[v]%mod,sum[u]};
		else     tmp={(sum[u]-h[v])%mod,sum[u]};
		E[v]=E[u]*tmp;
		res=res+E[v]*cnt;
		calc(v,u);
	}
	return res;
}
void gh(int u,int fa){
	sum[u]=0ll,h[u]=1ll; f[u]=fa;
	for(int i=head[u];i;i=last[i]){
		int v=edge[i]; 
		if(v==fa) continue;
		l[v]=l[u]+!s[v];
		gh(v,u); sum[u]+=h[v];
		if(s[v]) h[u]+=h[v];
	}
}
void dfs(int u){
	if(u==n+1){
		gh(1,-1);
		ans=ans+calc(1,-1);
		return;
	}
	if(d[u]==1&&u!=1) dfs(u+1);
	for(int i=head[u];i;i=last[i]) 
		if(edge[i]!=f[u])
			s[edge[i]]=1,dfs(u+1),s[edge[i]]=0;
}
void Case1(){
	cin>>n; idx=0,ans={0ll,0ll},E[1]={1ll,1ll};
	for(int i=1;i<=n;i++) head[i]=0;
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		add(u,v),add(v,u);
	}
	gh(1,-1),dfs(1);
	int rans=ans.x*qpow(ans.y,mod-2ll)%mod;
	cout<<rans<<"\n";
}
void Case2(){
	cin>>n;
	for(int i=1;i<n;i++)
		{int u,v; cin>>u>>v;}
	cout<<0<<"\n";
}
void mian(){
	if(C<=5) Case1();
	else if(C<=7) Case2();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0);
	cin>>C>>T;
	while(T--) mian();
	return 0;
}
