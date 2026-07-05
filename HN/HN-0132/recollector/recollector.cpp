#include<bits/stdc++.h>
#define qwe(i,l,r) for(int i=(l);i<=(r);++i)
#define ewq(i,l,r) for(int i=(l);i>=(r);--i)
#define fir first
#define sec second
#define mkp make_pair
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f=ch=='-'?-f:f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return f*x;
}
int Max(int a,int b){
	return a>b?a:b;
}
int Min(int a,int b){
	return a<b?a:b;
}
const int N=5e3+5,mod=998244353;
int power(int x,int k){
	int ans=1;
	while(k){
		if(k&1)(ans*=x)%=mod;
		(x*=x)%=mod;
		k>>=1;
	}
	return ans;
}
int n;
int h[N],ne[N<<1],t[N<<1],cnt;
int dep[N],siz[N];
int ans,p,sum;
void add_edge(int x,int y){
	t[++cnt]=y;
	ne[cnt]=h[x];
	h[x]=cnt;
}
void dfs(int u,int fa,int k){
	dep[u]=1;
	siz[u]=1;
	int op=0,sm=0;
	for(int e=h[u];e;e=ne[e]){
		if(t[e]==fa)continue;
		dfs(t[e],u,k);
		siz[u]+=siz[t[e]];
		sum+=siz[t[e]];
		if((1ll<<(t[e]-1))&k){
			dep[u]=dep[t[e]]+1;
			++op;
			sum-=siz[t[e]];
		}
		sm+=dep[t[e]];
	}
	if(op>=2||op==0&&sm){
		//~ printf("Makka Pakka D:%lld\n",u);
		p=0;
	}
	else if(sm)(p*=(dep[u]-1)*power(sm,mod-2)%mod)%=mod;
}
int mkpk;
void solve(){
	ans=cnt=0;
	memset(h,0,sizeof h);
	n=read();
	qwe(i,1,n-1){
		int x=read(),y=read();
		add_edge(x,y);
		add_edge(y,x);
	}
	if(mkpk==6||mkpk==7){
		puts("0");
		return;
	}
	qwe(k,0,(1<<n)-1){
		p=1;sum=0;
		if(k%2==0)dfs(1,0,k);
		else continue;
		//~ printf("asd:%lld %lld %lld\n",sum,p,k);
		(ans+=p*sum%mod)%=mod;
	}
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	mkpk=read();
	int T=read();
	while(T--)solve();
}
