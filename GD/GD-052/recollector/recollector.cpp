#include<bits/stdc++.h>
#define ll long ong
#define vi vector<int>
#define fr(i,a,b) for(int i=a;i<=b;i++)
#define rf(i,a,b) for(int i=a;i>=b;i--)
char Begin;
int read(){
	int num=0;
	char ch;ch=getchar();
	while(ch<48||ch>57)ch=getchar();
	while(ch>47&&ch<58){
		num=(num<<1)+(num<<3)+(ch^48);
		ch=getchar();
	}return num;
}
using namespace std;
const int N=5005;
const int mod=998244353;
int Pow(int x,int k=mod-2){
	int v=1;
	while(k){
		if(k&1)v=1ll*v*x%mod;
		x=1ll*x*x%mod,k>>=1;
	}return v;
}
inline int add(int x,int v){x+=v;return x-(x<mod?0:mod);}
inline int sub(int x,int v){x-=v;return x+(x<0?mod:0);}
inline void Add(int&x,int v){x+=v;x-=(x<mod?0:mod);}
inline void Sub(int&x,int v){x-=v;x+=(x<0?mod:0);}
vi e[N];
int n,mx[N],sz[N];
int inv[N],Inv,ans;
int f[N][N],F[N],g[N],h[N];
void dg(int x,int fa){
	int sum=0;
	bool flag=0;
	sz[x]=mx[x]=1;
	for(int i:e[x]){
		if(i==fa)continue;
		dg(i,x);
		if(mx[x]==0)flag=1;
		sz[x]+=sz[i],sum+=mx[i];
		mx[x]=max(mx[x],mx[i]+1);
	}
	if(flag){mx[x]=0;return;}
	if(sz[x]==1){
		f[x][0]=0;
		f[x][1]=1;
		return;
	}
	fr(i,0,mx[x])f[x][i]=0;
	g[0]=1,sum=0;
	for(int t:e[x]){
		if(t==fa)continue;
		fr(i,0,sum)if(g[i])fr(j,0,mx[t])
			Add(h[i+j],1ll*g[i]*f[t][j]%mod);
		sum+=mx[t];fr(i,0,sum)g[i]=h[i],h[i]=0;
	}fr(i,0,sum)F[i]=g[i];
	for(int t:e[x]){
		if(t==fa)continue;
		Inv=Pow(f[t][mx[t]]);
		fr(i,0,sum)g[i]=F[i],h[i]=0;
		sum-=mx[t];
		rf(i,sum,0){
			h[i]=1ll*g[i+mx[t]]*Inv%mod;
			fr(j,0,mx[t])Sub(g[i+j],1ll*h[i]*f[t][j]%mod);
		}
		fr(i,0,sum)if(h[i]){
			fr(j,0,mx[t]){
				int V=1ll*h[i]*f[t][j]%mod*inv[i+j]%mod*j%mod;
				Add(ans,1ll*V*(sz[x]-sz[t]-1)%mod);
				Add(f[x][j+1],V);
			}h[i]=0;
		}
		sum+=mx[t];
	}
	while(mx[x]&&!f[x][mx[x]])mx[x]--;
}
void work(){
	n=read();
	fr(i,1,n)e[i].clear();
	fr(i,2,n){
		int p=read(),q=read();
		e[p].push_back(q);
		e[q].push_back(p);
	}ans=0,dg(1,0);
	printf("%d\n",ans);
}
char End;
int main(){
	cerr<<(&End-&Begin)/1024/1024<<endl;
	inv[0]=inv[1]=1;
	fr(i,2,5000)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int tid=read(),T=read();
	while(T--)work();
}