#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e4+5;
const int mod=998244353;
inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-')
			f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
struct Node{
	int l,r;
}ans[N],now[N];
int c,T,n,siz[N],depth[N],sum[N];
vector<int> edge[N];
bool ok; 
vector<int> edges[N];
inline int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
inline int gcd(int a,int b){
	if(!b) return a;
	return gcd(b,a%b);
}
inline void init(){
	ok=true;
	for(int i=1;i<=n;i++) edges[i].clear();
	memset(siz,0,sizeof(siz));
	memset(depth,0,sizeof(depth));
	for(int i=1;i<=n;i++) sum[i]=1;
}
inline void dfs(int x,int father){
	depth[x]=depth[father]+1;
	edge[depth[x]].push_back(x);
	siz[x]=1;
	int num=0;
	for(auto y:edges[x]){
		if(y==father) continue;
		dfs(y,x);
		siz[x]=max(siz[x],siz[y]+1);
		num+=siz[y];
	}
	for(auto y:edges[x]){
		if(y==father) continue;
		int d=gcd(siz[y],num);
		now[y].l=siz[y]/d,now[y].r=num/d;
	}
}
inline void solve(int x,int father){
	if(x!=1){
		for(auto k:edge[depth[x]-1]){
			if(k!=father){
				int f=now[x].r*now[k].r;
				ans[x].l*=f;
				ans[x].l+=now[x].r*now[k].r*ans[x].r;
				ans[x].l+=(now[x].r-now[x].l)*now[k].l*2*ans[x].r;
				ans[x].r*=f;
			}
			else if(father!=1){
				int f=now[x].r*now[k].r;
				ans[x].l*=now[k].r;
				ans[x].l+=(now[x].r-now[x].l)*now[k].l*2*ans[x].r;
				ans[x].r*=now[k].r;
			}
		}	
	}
	for(auto y:edges[x]){
		if(y==father) continue;
		solve(y,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),T=read();
	while(T--){	
		n=read();
		init();
		for(int i=1;i<n;i++){
			int x=read(),y=read();
			if(x+1!=y) ok=false;
			edges[x].push_back(y);
			edges[y].push_back(x);
		}
		if(ok){
			puts("0");
			continue;
		}
		dfs(1,0);
		for(int i=1;i<=n;i++)
			ans[i].l=now[i].l,ans[i].r=now[i].r;
		solve(1,0);
		int L=ans[2].l,R=ans[2].r;
		for(int i=3;i<=n;i++){
			L+=ans[i].l*R;
			R*=ans[i].r;
		}
		int d=gcd(L,R);
		L/=d,R/=d;
		printf("%lld\n",L*ksm(R,mod-2)%mod);
	}
	return 0;
}//未定义的爱情 
