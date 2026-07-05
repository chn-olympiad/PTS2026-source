#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
struct Fmod{
	int p,mod;
	void init(int x){mod=x;p=((__int128)1<<64)/mod;}
	int f(int x){return x>=mod?x-mod:x;}
	int operator()(int x){return f(x-((__int128)x*p>>64)*mod);}
}F;
int exgcd(int a,int b,int &x,int &y){
	if(!b){x=1;y=0;return a;}
	int g=exgcd(b,a%b,y,x);
	y-=(a/b)*x;
	return g;
}
const int mod=998244353;
inline void ad(int &x,int y){
	x+=y;if(x>=mod)x-=mod;
}
int qpow(int a,int b,int res=1){
	while(b){if(b&1)res=F(res*a);a=F(a*a);b>>=1;}
	return res;
}
int caso,cas,n,res;
vector<int> g[5009];
int dp[5009][5009],mxd[5009],tmp[5009],ttmp[5009],inv[5009],sz[5009];
void dfs(int u,int f){
	mxd[u]=1;sz[u]=1;
	for(int v:g[u])if(v!=f)dfs(v,u),mxd[u]=max(mxd[u],mxd[v]+1),sz[u]+=sz[v];
	if(mxd[u]==1)return dp[u][1]=1,void();
	if(f)g[u].erase(find(g[u].begin(),g[u].end(),f));
	sort(g[u].begin(),g[u].end(),[&](int x,int y){
		return mxd[x]>mxd[y];
	});
	memset(tmp,0,sizeof(tmp));
	tmp[0]=1;
	int csum=0;
	for(int i=1;i<(int)g[u].size();i++){
		int v=g[u][i];
		memset(ttmp,0,sizeof(ttmp));
		for(int p=0;p<=csum;p++)if(tmp[p])
			for(int q=1;q<=mxd[v];q++)if(dp[v][q])
				ad(ttmp[p+q],F(tmp[p]*dp[v][q]));
		memcpy(tmp,ttmp,sizeof(tmp));
		csum+=mxd[v];
	}
	for(int i=0;i<(int)g[u].size();i++){
		int v=g[u][i];
		for(int p=0;p<=csum;p++)if(tmp[p])
			for(int q=1;q<=mxd[v];q++)if(dp[v][q]){
				int cf=F(F(F(tmp[p]*dp[v][q])*inv[p+q])*q);
				ad(dp[u][q+1],cf);
				ad(res,F((sz[u]-1-sz[v])*cf));
			}
		if(i+1<(int)g[u].size()){
			int v=g[u][i+1];
			csum-=mxd[v];
			int t=mxd[v];
			while(t&&!dp[v][t])t--;
			if(t){
				memset(ttmp,0,sizeof(ttmp));
				int cc=qpow(dp[v][t],mod-2);
				for(int p=csum;~p;p--){
					ttmp[p]=F(tmp[p+t]*cc);
					for(int q=1;q<=t;q++)if(dp[v][q])
						ad(tmp[p+q],mod-F(ttmp[p]*dp[v][q]));
				}
				memcpy(tmp,ttmp,sizeof(tmp));
			}
		}else break;
		memset(ttmp,0,sizeof(ttmp));
		for(int p=0;p<=csum;p++)if(tmp[p])
			for(int q=1;q<=mxd[v];q++)if(dp[v][q])
				ad(ttmp[p+q],F(tmp[p]*dp[v][q]));
		memcpy(tmp,ttmp,sizeof(tmp));
		csum+=mxd[v];
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	F.init(mod);
	for(int i=1;i<=5000;i++)inv[i]=qpow(i,mod-2);
	cin>>caso>>cas;
	while(cas--){
		cin>>n;res=0;
		for(int i=0;i<=n;i++)g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		memset(dp,0,sizeof(dp));
		memset(mxd,0,sizeof(mxd));
		dfs(1,0);
		cout<<res<<endl;
	}
	return 0;
}