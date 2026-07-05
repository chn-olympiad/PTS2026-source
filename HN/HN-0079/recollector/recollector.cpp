#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
template<int mod>struct modint{
	int val;
	static int norm(int x){return x<0?x+mod:x;}
	modint(){val=0;}
	modint(LL o){val=norm(o%mod);}
	modint inv()const{return ksm(*this,mod-2);}
	modint friend operator+=(modint&a,modint b){return a.val=a.val+b.val>=mod?a.val+b.val-mod:a.val+b.val;}
	modint friend operator-=(modint&a,modint b){return a.val=a.val<b.val?a.val-b.val+mod:a.val-b.val;}
	modint friend operator*=(modint&a,modint b){return a.val=1ll*a.val*b.val%mod;}
	modint friend operator/=(modint&a,modint b){return a=a*b.inv();}
	modint friend operator+(modint a,modint b){return a+=b;}
	modint friend operator-(modint a,modint b){return a-=b;}
	modint friend operator*(modint a,modint b){return a*=b;}
	modint friend operator/(modint a,modint b){return a/=b;}
	modint friend ksm(modint a,LL b){
		if(b<0)return ksm(a,-b).inv();
		modint res=1;
		while(b){
			if(b&1)res*=a;
			a=a*a,b/=2;
		}
		return res;
	}
};
typedef modint<MOD> Mint;
struct Comb{
	vector<Mint>fc,fci,_inv;
	void Init(int n){
		fc.resize(n+1),fci.resize(n+1),_inv.resize(n+1);
		fc[0]=1;for(int i=1;i<=n;i++)fc[i]=fc[i-1]*i;
		fci[n]=fc[n].inv();
		for(int i=n;i>=1;i--)fci[i-1]=fci[i]*i,_inv[i]=fci[i]*fc[i-1];
	}
}Z;
#define MAXN 5005
int n,d[MAXN];
vector<int>v[MAXN];
Mint f[MAXN][MAXN],p[MAXN];
Mint t[MAXN],F[MAXN][MAXN],G[MAXN];
void dfs(int x,int fa){
	// cout<<x<<endl;
	int siz=1;
	d[x]=0;
	F[x][0]=1;
	if(v[x].size()==1&&fa){d[x]=1;f[x][1]=1;return;}
	for(int i:v[x])if(i!=fa){
		dfs(i,x);
		for(int a=0;a<siz;a++)
			for(int b=1;b<=d[i];b++)
				G[a+b]+=F[x][a]*f[i][b];
		siz+=d[i],d[x]=max(d[x],d[i]+1);
		for(int a=0;a<siz;a++)F[x][a]=G[a],G[a]=0;
	}
	for(int i=1;i<=d[x];i++)f[x][i]=0;
	for(int i:v[x])if(i!=fa){
		for(int a=0;a<siz;a++)t[a]=F[x][a];
		for(int a=siz-1;a>=d[i];a--){
			G[a-d[i]]=t[a]/f[i][d[i]];
			for(int b=1;b<=d[i];b++)
				t[a-d[i]+b]-=G[a-d[i]]*f[i][b];
		}
		for(int a=0;a<d[i];a++)assert(t[a].val==0);
		p[i]=0;
		for(int a=1;a<=d[i];a++){
			Mint P=0;
			for(int s=0;s<siz-d[i];s++)
				P+=f[i][a]*G[s]*a*Z._inv[a+s];
			p[i]+=P,f[x][a+1]+=P;
		}
		for(int a=siz-1;a>=d[i];a--)
			G[a-d[i]]=0;
	}
	for(int i=0;i<siz;i++)F[x][i]=0;
	// for(int i:v[x])if(i!=fa){
	// 	for(int a=1;a<=d[i];a++)
	// 		f[x][a+1]+=f[i][a]*p[i];
	// }
	// cout<<x<<": ";
	// for(int a=1;a<=d[x];a++)cout<<f[x][a].val<<' ';
	// cout<<'\n';
	// for(int i:v[x])if(i!=fa)cout<<i<<' '<<p[i].val<<endl;
}
Mint ans;
void dfs2(int x,int fa,Mint s){
	ans+=s;
	for(int i:v[x])if(i!=fa)
		dfs2(i,x,s+(1-p[i]));
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)v[i].clear();
	for(int i=1;i<n;i++){
		int a,b;scanf("%d%d",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
	}
	dfs(1,0);
	ans=0;
	dfs2(1,0,0);
	cout<<ans.val<<'\n';
	// cout<<"Ans: "<<ans.val<<'\n';
}
signed main(){
	Z.Init(5005);
	auto ST=clock();
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--)solve();
	auto EN=clock();
	cerr<<(EN-ST)*1.0/CLOCKS_PER_SEC<<endl;

	return 0;
}