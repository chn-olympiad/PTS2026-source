#include <bits/stdc++.h>
#define up(a,b,c) for(int (a)=(b);(a)<=(c);(a)++)
#define dn(a,b,c) for(int (a)=(b);(a)>=(c);(a)--)
#define fst first
#define sed second
#define Max(x,y) (((x)>(y))?(x):(y))
#define Min(x,y) (((x)<(y))?(x):(y))
#define Abs(x) (((x)<0)?(-(x)):(x))
using namespace std;
using ui=unsigned int;using ll=long long;using ull=unsigned long long;
using db=double;using ldb=long double;using pii=pair<int,int>;
using pll=pair<ll,ll>;using pil=pair<int,ll>;using pli=pair<ll,int>;
using vi=vector<int>;using vl=vector<ll>;using vpi=vector<pii>;
using vpl=vector<pll>;using vpil=vector<pil>;using vpli=vector<pli>;
namespace my{
	constexpr int N=static_cast<int>(5005),P=998244353;
	constexpr int inf=static_cast<int>(1e9);
	inline void madd(int&x,int y){x=(x+y>=P)?(x+y-P):(x+y);}
	inline int fmadd(int x,int y){return (x+y>=P)?(x+y-P):(x+y);}
	inline void mmul(int&x,int y){x=1ll*x*y%P;}
	inline int fmmul(int x,int y){return 1ll*x*y%P;}
	inline void msub(int&x,int y){x=(x-y<0)?(x-y+P):(x-y);}
	inline int fmsub(int x,int y){return (x-y<0)?(x-y+P):(x-y);}
	inline int qpow(int a,int b){
		int c=1;
		while(b){
			if(b&1)mmul(c,a);
			b>>=1;a=fmmul(a,a);
		}
		return c;
	}
	vi G[N],Gt[N];
	int n,Smallinv[N],mxdep[N],dep[N],f[N][N],g[N],ans[N][N];
	inline void PreInitial(){
		up(i,1,N-1)Smallinv[i]=qpow(i,P-2);
	}
	inline int inv(int x){
		if(x<N)return Smallinv[x];
		return qpow(x,P-2);
	}
	int son[N],len,l[N];
	void dfs(int i,int x){
		if(i>len){
			int suml=0;up(j,1,n)suml+=l[j];
			up(j,1,len)
				madd(f[x][l[j]+1],fmmul(fmmul(l[j],inv(suml)),f[son[j]][l[j]])),
				madd(g[son[j]],fmmul(fmmul(l[j],inv(suml)),f[son[j]][l[j]]));
			return ;
		}
		up(j,1,mxdep[son[i]]-dep[x]){
			if(!f[son[i]][j])continue;
			l[i]=j;
			dfs(i+1,x);
			l[i]=0;
		}
	}
	void dfsfg(int x){
		len=static_cast<int>(G[x].size());
		if(!len){
			f[x][1]=1;
			return ;
		}
		for(int v:G[x])dfsfg(v);
		len=static_cast<int>(G[x].size());
		up(i,1,len)son[i]=G[x][i-1];
		dfs(1,x);
	}
	void dfsfa(int x,int fa){
		mxdep[x]=dep[x]=dep[fa]+1;
		for(int v:Gt[x]){
			if(v==fa)continue;
			G[x].push_back(v);
			dfsfa(v,x),mxdep[x]=Max(mxdep[x],mxdep[v]);
		}
	}
	void dfsans(int x,int fa){
		if(x!=1)
			up(i,0,n)ans[x][i]=fmadd(fmmul((i-1<0)?(0):(ans[fa][i-1]),fmadd(P-g[x],1)),fmmul(ans[fa][i],g[x]));
		else ans[1][0]=1;
		for(int v:G[x])dfsans(v,x);
	}
	inline void SOLVE(){
		cin>>n;
		up(i,0,n){
			g[i]=0;
			up(j,0,n)f[i][j]=ans[i][j]=0;
			G[i].clear();
			Gt[i].clear();
		}
		up(i,2,n){
			int x,y;
			cin>>x>>y;
			Gt[x].push_back(y);
			Gt[y].push_back(x);
		}
		dfsfa(1,0);
		dfsfg(1);
		dfsans(1,0);
//		cout<<inv(2)<<' '<<inv(3)<<' '<<inv(4)<<' '<<fmmul(2,inv(3))<<'\n';
//		cout<<"Array g:\n";
//		up(i,1,n)cout<<g[i]<<" \n"[i==n];
//		cout<<"Array f:\n";
//		up(i,1,n)up(j,1,n)cout<<f[i][j]<<" \n"[j==n];
//		cout<<"Array ans:\n";
//		up(i,1,n)up(j,1,n)cout<<ans[i][j]<<" \n"[j==n];
		int ret=0;
		up(x,1,n)up(i,1,n)madd(ret,fmmul(ans[x][i],i));
		cout<<ret<<'\n';
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	int _=1;cin>>_>>_;my::PreInitial();while(_--)my::SOLVE();return 0;
}
/*
Win@2026SX_Day1#AK!
*/
