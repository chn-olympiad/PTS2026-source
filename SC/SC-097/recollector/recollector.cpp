#include<bits/stdc++.h>
#define int long long
#define pii std::pair<int,int>
#define f(i,j,k) for(int i=j;i<=k;++i)
#define F(i,j,k) for(int i=j;i>=k;--i)
inline int read(){
	int f=1,x=0; char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') f*=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') x=x*10+ch-'0',ch=getchar();
	return f*x;
}
inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
const int maxn=5e3+10,inf=998244353;
int c,T,n,u,v,cnt[maxn],ans,tmp[maxn],Sum,now[21],sum,ma;
std::vector<int> vec[maxn];
std::vector<pii> dp[maxn];
std::array<pii,21> calc;
inline int ksm(int x,int y){
	int res=1;
	while(y){
		if(y&1) (res*=x)%=inf;
		(x*=x)%=inf; y>>=1;
	}
	return res;
}
inline void dfs(int pos){
	if(pos==sum){
		int down=0,res=1;
		f(i,1,sum) down+=calc[i].first,(res*=calc[i].second)%=inf;
		int tot=ksm(down,inf-2);
		f(i,1,sum){
			(ans+=calc[i].first*tot%inf*cnt[now[i]]%inf*res%inf)%=inf;
			(tmp[calc[i].first+1]+=calc[i].first*tot%inf*res%inf)%=inf;
			ma=std::max(ma,calc[i].first+1);
		}
	}
	for(auto y:dp[now[pos+1]]) calc[pos+1]=y,dfs(pos+1);
}
inline void dfs(int x,int fa){
	cnt[x]=1; int p=0;
	for(auto y:vec[x]) if(y!=fa){
		dfs(y,x); cnt[x]+=cnt[y];
		(Sum+=cnt[y])%=inf; now[++p]=y;
	}
	memset(tmp,0,sizeof(tmp));
	ma=1; sum=p; dfs(0);
	if(cnt[x]==1) tmp[1]=1;
	f(i,1,ma) if(tmp[i]) dp[x].emplace_back(i,tmp[i]);
}
inline void solve(){
	f(i,1,n) vec[i].clear(),dp[i].clear();
	n=read(); ans=0; Sum=0;
	f(i,1,n-1) u=read(),v=read(),vec[u].push_back(v),vec[v].push_back(u);
	dfs(1,1); write((Sum-ans+inf)%inf); putchar('\n');
}
inline void work(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(); T=read(); while(T--) solve();
}
signed main(){work();return 0;}