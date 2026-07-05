#include<bits/stdc++.h>
#define int long long
#define N 5005
#define MOD 998244353
using namespace std;
int n,f[N][N],g[N][N],tf[2][N],tg[2][N],nl[N],sl[N],sz[N],fc[N],ic[N],iv[N],ssz[N],cnt;
vector<int> to[N];
void add(int u,int v){
	to[u].push_back(v);
}
void at(int &a,int b){if((a+=b)>=MOD)a-=MOD;}
int ksm(int a,int b){
	int r=1;
	for(;b;a=a*a%MOD,b>>=1){
		if(b&1){
			r=r*a%MOD;
		}
	}
	return r;
}
void dfs(int u,int fa){
	sl[u]=1,nl[u]=n+1,sz[u]=1;
	int ssl=0;
	for(int v:to[u])if(v^fa)dfs(v,u);
	if(to[u].size()==1&&to[u][0]==fa){
		nl[u]=1;
		g[u][1]=1;
		f[u][1]=0;
		return;
	}
	tg[0][0]=1;
	int snl=0;
	for(int v:to[u])if(v^fa){
		sl[u]=max(sl[u],sl[v]+1);
		nl[u]=min(nl[u],nl[v]+1);
		sz[u]+=sz[v];
		for(int i=ssl-snl;i>=0;i--){
			for(int x=nl[v];x<=sl[v];x++){
				at(tf[1][i+(x-nl[v])],(tf[0][i]*g[v][x]+tg[0][i]*f[v][x])%MOD);
				at(tg[1][i+(x-nl[v])],tg[0][i]*g[v][x]%MOD);
			}
		}
		ssl+=sl[v];
		snl+=nl[v];
		for(int i=ssl-snl;i>=0;i--)tf[0][i]=tf[1][i],tg[0][i]=tg[1][i],tf[1][i]=tg[1][i]=0;
	}
	// for(int i=0;i<=ssl-snl;i++)cerr<<tf[0][i]<<' ';
	// cerr<<'\n';
	// for(int i=0;i<=ssl-snl;i++)cerr<<tg[0][i]<<' ';
	// cerr<<'\n';
	for(int v:to[u])if(v^fa){
		for(int i=ssl-snl;i>=0;i--)tf[1][i]=tf[0][i],tg[1][i]=tg[0][i];
		int ivv=ksm(g[v][nl[v]],MOD-2);
		for(int i=0;i<=ssl-snl-sl[v]+nl[v];i++){
			for(int x=nl[v]+1;x<=sl[v]&&i>=(x-nl[v]);x++){
				at(tg[1][i],MOD-tg[1][i-(x-nl[v])]*g[v][x]%MOD);
			}
			tg[1][i]=tg[1][i]*ivv%MOD;
			for(int x=nl[v]+1;x<=sl[v]&&i>=(x-nl[v]);x++){
				at(tf[1][i],MOD-(tf[1][i-(x-nl[v])]*g[v][x]+tg[1][i-(x-nl[v])]*f[v][x])%MOD);
			}
			at(tf[1][i],MOD-tg[1][i]*f[v][nl[v]]%MOD);
			tf[1][i]=tf[1][i]*ivv%MOD;
		}
		for(int i=0;i<=ssl-snl-sl[v]+nl[v];i++){
			for(int x=nl[v];x<=sl[v];x++){
				int iva=iv[i+snl+x-nl[v]]*x%MOD;
				at(f[u][x+1],(tf[1][i]*g[v][x]+(f[v][x]+(sz[u]-sz[v]-1)*g[v][x]%MOD)*tg[1][i])%MOD*iva%MOD);
				at(g[u][x+1],tg[1][i]*g[v][x]%MOD*iva%MOD);
			}
		}
		for(int i=ssl-snl;i>=0;i--)tf[1][i]=0,tg[1][i]=0;
	}
	for(int i=0;i<=ssl-snl;i++)
		tf[0][i]=tg[0][i]=0;
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dfs(1,0);
	int ans=0;
	for(int x=1;x<=sl[1];x++)at(ans,f[1][x]);
	for(int u=1;u<=n;u++)
		for(int x=nl[u];x<=sl[u];x++)
			f[u][x]=g[u][x]=0;
	cout<<ans<<'\n';
	for(int i=1;i<=n;i++)to[i].clear();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	fc[0]=1;
	for(int i=1;i<N;i++)fc[i]=fc[i-1]*i%MOD;
	ic[N-1]=ksm(fc[N-1],MOD-2);
	for(int i=N-1;i>=1;i--)ic[i-1]=ic[i]*i%MOD;
	for(int i=1;i<N;i++)iv[i]=ic[i]*fc[i-1]%MOD;
	int c=0,T=1;
	cin>>c>>T;
	while(T--){
		solve();
	}
	return 0;
}
/*
function cpl(){ g++ $1.cpp -o $1 -std=c++14 -Wall -Wextra -Wconversion $2; }
function car(){ cpl $1 $2 && size -G $1 && time ./$1; }
function tst(){ cp $1$2.in $1.in && cp $1$2.ans $1.ans && car $1 $3 && cp $1.out $1$2.out && diff -w $1.ans $1.out; }
function csd(){ cpl $1 -Wshadow; }
function tub(){ tst $1 $2 -fsanitize=address,undefined; }
function to2(){ tst $1 $2 -O2; }
function tal(){ csd $1 && tub $1 $2 && to2 $1 $2; }
*/