#include<bits/stdc++.h>
#define fir first
#define sec second
#define int long long
#define pii pair<int,int>
#define fep(i,s,e) for(int i=s;i<e;i++)
#define pef(i,s,e) for(int i=s;i>e;i--)
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define per(i,s,e) for(int i=s;i>=e;i--)
namespace FastIO{
	template<typename T>inline void read(T &x){
		x=0;int f=1;char c=getchar();
		for(;!isdigit(c);c=getchar())if(c=='-')f=-1;
		for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);x*=f;
	}
	template<typename T,typename ...Args>
	inline void read(T &x,Args&...args){
		read(x);read(args...);
	}
	template<typename T>void print(T x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)print(x/10);
		putchar((x%10)^48);
	}
}
using namespace std;
using namespace FastIO;
const int N=5005;
const int mod=998244353;
int c,T,n,l[N],L[N],f[N];
unordered_map<int,int>len[N];
//len[i][j]:i重链长度为j且被选中的概率 
//l:轻边数量期望 
vector<int>G[N];
inline int calc(int n,int x){
	int mx=log2(x);
	int now=n,res=1;
	rep(i,0,mx){
		if(x&(1<<i)){
			res*=now;
			res%=mod;
		}
		now*=now;
		now%=mod;
	}
	return res;
}
vector<int>a;
void work(int cur,int tot,int gl,int u){
	if(cur==a.size()){
		int invtot=calc(tot,mod-2);
		fep(i,0,a.size()){
			int val=gl*invtot%mod*L[a[i]]%mod;
			len[u][L[a[i]]+1]+=val;
			len[u][L[a[i]]+1]%=mod;
			f[a[i]]+=val;f[a[i]]%=mod;
		}
		return;
	}
	for(auto i:len[a[cur]]){
		int val=i.fir;
		int num=i.sec;
		L[a[cur]]=val;
		work(cur+1,tot+val,gl*num,u);
	}
}
void dfs1(int u,int fa){
	if(G[u].size()==1&&u!=1){//叶子 
		len[u][1]=1;
		return;
	}
	fep(i,0,G[u].size()){
		int v=G[u][i];
		if(v==fa)continue;
		dfs1(v,u);
	}
	a.clear();
	fep(i,0,G[u].size()){
		int v=G[u][i];
		if(v==fa)continue;
		a.emplace_back(v);
	}
	work(0,0,1,u);
}
void dfs2(int u,int fa){
	fep(i,0,G[u].size()){
		int v=G[u][i];
		if(v==fa)continue;
		l[v]=((l[u]-f[v]+1)%mod+mod)%mod;
		dfs2(v,u);
	}
}
inline void pre(){
	rep(i,1,n){
		G[i].clear();
		len[i].clear();
		l[i]=f[i]=L[i]=0;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(c,T);
	while(T--){
		read(n);
		pre();
		if(n==1){
			puts("0");
			continue;
		}
		fep(i,1,n){
			int u,v;
			read(u,v);
			G[u].emplace_back(v);
			G[v].emplace_back(u);
		}
		dfs1(1,0);
		dfs2(1,0);
		int ans=0;
		rep(i,1,n){
			ans+=l[i];
			ans%=mod;
		}
		print(ans);
		putchar('\n');
	}
}