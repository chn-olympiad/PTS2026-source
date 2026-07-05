#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back
inline ll read(){ ll x; scanf("%lld",&x); return x;}

int cid;
const int mod = 998244353;
inline int qpow(int a,int b){
	int ans=1, base=a;
	while(b){
		if(b&1) ans=1ull*ans*base%mod;
		base=1ull*base*base%mod;
		b>>=1;
	}
	return ans;
}
int n,sz[5005],mxd[5005],iv[5005];
struct Node{
	int f,g;
	Node(){ f=g=0; }
	Node(int x,int y){ f=x,g=y; }
}dp[5005][5005],hz[5005][5005],g[5005],tmp[5005];

inline int add(int x){ return min<unsigned>(x,x-mod); }
inline Node operator* (const Node &A,const Node &B){ return Node(1ull*A.f*B.f%mod, (1ull*A.f*B.g+1ull*A.g*B.f)%mod); }
inline Node operator+ (const Node &A,const Node &B){ return Node(add(A.f+B.f), add(A.g+B.g)); }

vector<int>E[5005];

void treedp(int u,int fa){
	vector<int>son;
	sz[u]=1,mxd[u]=1;
	for(auto v: E[u]){
		if(v==fa) continue;
		treedp(v,u); son.pb(v);
		mxd[u]=max(mxd[u],mxd[v]+1);
		sz[u]+=sz[v];
	}
	for(int i=0;i<=mxd[u];i++) dp[u][i]=Node();

	if(son.empty()){
		dp[u][1]=Node(1,0);
	}else{
		sort(son.begin(), son.end(), [](int x,int y){ return mxd[x]>mxd[y]; });

		int cur=0;
		hz[son.size()][0]=Node(1,0);
		for(int i=son.size()-1;i>=1;i--){
			int v=son[i];
			for(int z=0;z<=cur+mxd[v];z++) hz[i][z]=Node();
			for(int x=0;x<=cur;x++)
				for(int y=1;y<=mxd[v];y++)
					hz[i][x+y]=(hz[i][x+y]+hz[i+1][x]*dp[v][y]*Node(1,sz[v]));
			cur+=mxd[v];
		}

		// choose heavy

		for(int i=0;i<=cur;i++) g[i]=Node();
		int v=son[0];
		// cout<<"v="<<v<<endl;

		for(int x=1;x<=mxd[v];x++)
			for(int y=0;y<=cur;y++){
				dp[u][x+1]=(dp[u][x+1]+dp[v][x]*hz[1][y]*Node(1ull*x*iv[x+y]%mod,0));
				g[y]=(g[y]+dp[v][x]*Node(1,sz[v])*Node(iv[x+y],0)); 
			}

		// cout<<"node "<<u<<endl;
		// for(int z=1;z<=mxd[u];z++)
		// 	cout<<"z="<<z<<" "<<dp[u][z].f<<" "<<dp[u][z].g<<endl;
		// cout<<endl;

		for(int i=1;i<son.size();i++){
			int v=son[i];
			for(int z=0;z<=cur-mxd[v];z++) tmp[z]=Node();

			for(int x=0;x<=cur;x++)
				for(int y=x-cur+mxd[v];y<=mxd[v] && y<=x;y++){
					dp[u][y+1]=(dp[u][y+1]+g[x]*hz[i+1][x-y]*dp[v][y]*Node(y,0)); // end
					tmp[x-y]=(tmp[x-y]+g[x]*dp[v][y]*Node(1,sz[v])); // go on
				}

			cur-=mxd[v];
			for(int z=0;z<=cur;z++) g[z]=tmp[z];
		}
	}
}
void procedure(){
	n=read();
	for(int i=1;i<=n;i++) E[i].clear();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		E[u].pb(v),E[v].pb(u);
	}

	treedp(1,0);
	Node ans;
	for(int i=1;i<=mxd[1];i++) ans=ans+dp[1][i];

	printf("%d\n", ans.g);
}
int main(){
	assert(freopen("recollector.in","r",stdin));
	assert(freopen("recollector.out","w",stdout));


	for(int i=1;i<=5000;i++) iv[i]=qpow(i,mod-2);
	cid=read(); int T=read();
	while(T--) procedure();
}