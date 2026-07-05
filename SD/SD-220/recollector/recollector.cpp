#include<bits/stdc++.h>
#define MAXN 5005
#define mod 998244353
#define int long long
#define look_time cerr<<(clock()-Time)*1.0/CLOCKS_PER_SEC<<"\n"
#define look_memory cerr<<abs(&M2-&M1)/1024.0/1024.0<<"\n"
using namespace std;

inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}

bool M1;
int type,T,n;
vector<int> edge[MAXN];
int dep[MAXN],sz[MAXN],f[MAXN],g[MAXN],h[MAXN];
vector<int> vec[MAXN];
int son[MAXN],cnt,t[MAXN];
int ans;

void clear(){
	for(int i=1;i<=n;i++){
		edge[i].clear();
		vec[i].clear();
	}
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	memset(h,0,sizeof(h));
}

int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return res;
}

int Inv(int x){
	return qpow(x,mod-2);
}

void calc(int r,int i,int p,int sum){
	if(i==cnt+1){
		for(int i=1;i<=cnt;i++){
			int P=(dep[t[i]]-dep[r])*Inv(sum)%mod*p%mod;
			h[t[i]]=P;
			(g[i]+=mod-P)%=mod;
		}
	}
	for(auto tmp:vec[son[i]]){
		t[i]=tmp;
		calc(r,i+1,p*f[tmp],sum+dep[tmp]-dep[r]);
	}
}

void dfs(int x,int ff){
	dep[x]=dep[ff]+1;
	sz[x]=1;
	if(x!=1 && edge[x].size()==1){
		f[x]=1;
		vec[x].push_back(x);
		return;
	}
	for(auto y:edge[x]){
		if(y==ff) continue;
		dfs(y,x);
		sz[x]+=sz[y];
		for(auto tmp:vec[y]) vec[x].push_back(tmp);
	}
	cnt=0;
	for(auto y:edge[x]){
		if(y==ff) continue;
		t[++cnt]=y;
		g[cnt]=1;
	}
	memset(h,0,sizeof(h));
	calc(x,1,1,0);
	for(int i=1;i<=cnt;i++){
		(ans+=g[i]*sz[son[i]]%mod)%=mod;
	}
	for(auto y:vec[x]){
		f[y]=h[y];
	}
}

bool M2;

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int Time=clock();
	type=read();T=read();
	while(T--){
		n=read();
		bool fla=1;
		for(int i=1;i<n;i++){
			int u,v;
			u=read();v=read();
			edge[u].push_back(v);
			edge[v].push_back(u);
			fla&=((u==i)&&(v==i+1));
		}
		if(fla){
			puts("0");
		}else{
			dfs(1,0);
			printf("%lld\n",ans);
		}
		clear();
	}
	look_time;
	look_memory;
	return 0;
}

