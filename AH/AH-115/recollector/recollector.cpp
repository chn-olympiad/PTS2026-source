#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define all(vc) vc.begin(),vc.end()
#define SZ(vc) (int)(vc.size())
#define pb push_back
#define ll long long
#define fi first
#define se second
using namespace std;
const int N=5005,mod=998244353;
int n,f[N][N],F[N][N],nF[N][N],lmax[N],p[N],inv[N],ans[N],ff[N],lmin[N];
vector<int>G[N];
void add(int &x,int v){x=(x+v<mod?x+v:x+v-mod);}
int factv(int a,int b){
	return 1ll*a*inv[b]%mod;
}
int qmi(int a,int b,int p){
	int res=1;
	while(b){
		if(b&1)res=1ll*res*a%p;
		b>>=1; a=1ll*a*a%p;
	}
	return res;
}
void init(){
	rep(i,0,5000)inv[i]=qmi(i,mod-2,mod);
}
void dfs1(int x,int fa){
	lmax[x]=1,lmin[x]=1e9;
	int nowsl=0,son=0;
	rep(j,0,n)F[x][j]=0;
	F[x][0]=1;
	int low=0;
	rep(i,0,SZ(G[x])-1){
		int v=G[x][i];
		if(v==fa)continue;
		dfs1(v,x);
		lmax[x]=max(lmax[x],lmax[v]+1);
		lmin[x]=min(lmin[x],lmin[v]+1);
		rep(j,low+lmin[v],nowsl+lmax[v])nF[x][j]=0;
		rep(j,low,nowsl)if(F[j])rep(k,lmin[v],lmax[v])
			add(nF[x][j+k],1ll*F[x][j]*f[v][k]%mod);
		nowsl+=lmax[v],low+=lmin[v];
		rep(j,low,nowsl)F[x][j]=nF[x][j];
		++son;
	}
	if(!son){
		f[x][1]=1;
		lmin[x]=1;
		return;
	}
	rep(j,low,nowsl)nF[x][j]=F[x][j];
	rep(i,0,SZ(G[x])-1){
		int v=G[x][i],t;
		if(v==fa)continue;
		int pos=0;
		while(!f[v][pos])++pos;
		int iv=qmi(f[v][pos],mod-2,mod);
		rep(j,low-lmin[v],nowsl-lmax[v]){
			ff[j]=1ll*F[x][j+pos]*iv%mod;
			if(ff[j]) rep(k,lmin[v],lmax[v]) add(F[x][j+k],mod-1ll*ff[j]*f[v][k]%mod);
		}
		rep(j,lmin[v],lmax[v]){
			if(!f[v][j])continue;
			rep(k,low-lmin[v],nowsl-lmax[v]){
				if(!ff[k])continue;
				t=1ll*f[v][j]*ff[k]%mod*j%mod*inv[j+k]%mod;
				add(f[x][j+1],t),add(p[v],t);
			}
		}
		rep(j,low,nowsl)F[x][j]=nF[x][j];
	}
}
void dfs2(int x,int fa){
	rep(i,0,SZ(G[x])-1){
		int v=G[x][i];
		if(v==fa)continue;
		ans[v]=ans[x],add(ans[v],mod+1-p[v]);
		dfs2(v,x);
	}
}
void solve(){
	cin>>n;
	rep(i,0,n+1){
		rep(j,0,n+1)f[i][j]=0;
		p[i]=ans[i]=lmax[i]=0;
		G[i].clear();
	}
	rep(i,2,n){
		int u,v;cin>>u>>v;
		G[u].pb(v),G[v].pb(u);
	}
	dfs1(1,-1); dfs2(1,-1);
	int Sum=0;
	rep(i,1,n)add(Sum,ans[i]);
	cout<<Sum<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int c,T; cin>>c>>T;
	while(T--)solve();
	return 0;
}
