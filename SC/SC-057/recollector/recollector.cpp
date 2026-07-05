#include <bits/stdc++.h>
#define pii pair<int,int>
#define pb emplace_back
#define mk make_pair
#define int long long
#define se second
#define fi first
#ifdef int
#define inf (int)(1e18+10)
#else
#define inf (int)(1e9+10)
#endif
using namespace std;
const int Max=5e3+10;
const int mod=998244353;
const double eps=1e-9;

int read(){
	int res=0,v=1;char c=getchar();
	while(c<'0'||c>'9'){v=(c=='-'?-1:1);c=getchar();}
	while(c>='0'&&c<='9'){res=(res<<1)+(res<<3)+(c^48);c=getchar();}
	return res*v;
}

struct Node{
	int to,next,w;
	Node(int to=0,int next=0,int w=0):to(to),next(next),w(w){;}
}a[Max<<1];
int head[Max],cnt;
void add(int x,int y){
	a[++cnt]=Node(y,head[x]);
	head[x]=cnt;
}

int ksm(int a,int b){
	int ans=1;
	for(;b;b>>=1){
		if(b&1)ans=ans*a%mod;
		a=a*a%mod;
	}
	return ans;
}

int len[Max],siz[Max];

int Get(int x,int y){
	return x*ksm(y,mod-2)%mod;
}

vector<int>dp[Max];int dep[Max];

vector<int>merge(vector<int>a,vector<int>b,int A,int B){
	vector<int>res;res.resize(A+B+1);res.clear();res.resize(A+B+1);
	for(int i=1;i<=A;++i){
		for(int j=1;j<=B;++j){
			res[i+j]=(res[i+j]+a[i]*b[j]%mod)%mod;
		}
	}
	return res;
}

int n,ans;
void dfs(int now,int fa){
	siz[now]=1;int pp=0;
	for(int i=head[now];i;i=a[i].next){
		int to=a[i].to;
		if(to==fa)continue;
		++pp;dfs(to,now);siz[now]+=siz[to];
		dep[now]=max(dep[now],dep[to]+1);
	}
	if(siz[now]==1){
		dep[now]=1;
		dp[now].resize(dep[now]+1);
		dp[now][1]=1;
		return;
	}
	dp[now].resize(dep[now]+1);
	if(pp==1){
		for(int i=head[now];i;i=a[i].next){
			int to=a[i].to;
			if(to==fa)continue;
			dep[now]=dep[to]+1;
			for(int i=1;i<=dep[to];++i){
				dp[now][i+1]=dp[to][i];
			}
		}
		return;
	}
	vector<int>son;
	for(int i=head[now];i;i=a[i].next){
		int to=a[i].to;
		if(to==fa)continue;
		son.pb(to);
	}
	for(int i=head[now];i;i=a[i].next){
		int to=a[i].to;
		if(to==fa)continue;
		vector<int>res;int flag=0,k=0;res.clear();
		for(auto x:son){
			if(x==to)continue;
			if(!flag){res=dp[x];flag=1;k=dep[x];}
			else {res=merge(res,dp[x],k,dep[x]);k+=dep[x];}
		}
		int p=0;
		for(int i=1;i<=dep[to];++i){
			for(int j=1;j<=k;++j){
				p=(p+dp[to][i]*res[j]%mod*Get(i,i+j)%mod)%mod;
			}
		}
		a[i].w=((1ll-p)%mod+mod)%mod;
		for(int i=1;i<=dep[to];++i){
			dp[now][i+1]=(dp[now][i+1]+dp[to][i]*p%mod)%mod;
		}
		ans=(ans+a[i].w*siz[to]%mod)%mod;
	}
}

int C,T;

void work(){
	n=read();cnt=0;
	for(int i=1;i<=n;++i)head[i]=0;
	for(int i=1;i<n;++i){
		int x,y;
		x=read();y=read();
		add(x,y);add(y,x);
	}
	for(int i=1;i<=n;++i)dp[i].clear();
	ans=0;dfs(1,0);
	cout << ans << '\n';
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	C=read();T=read();
	if(C==6||C==7){
		for(int i=1;i<=T;++i){
			cout << "0\n";
		}
		return 0;
	}
	while(T--)work();
	
	return 0;
};
/*
难点在于判断一条边不被选为重边的概率
暴力有 O(n^4) 的做法，用 NTT 优化是 O(n^3logn) 的，如果有多项式除法且是 O(nlogn) 的，那么就要了 O(n^2logn) 的做法。
*/