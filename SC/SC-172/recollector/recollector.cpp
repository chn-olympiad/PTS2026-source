#include<bits/stdc++.h>
using namespace std;
const int N=5020;
const long long Q=998244353;
int n,h[N],cnt,l[N],c,t,dfn[N],f[N],siz[N];
long long ans;
struct Edge{
	int x,r;
}a[N<<1];
long long ksm(long long n,int m=Q-2){
	long long ret=1;
	while(m){
		if(m&1)ret=ret*n%Q;
		n=n*n%Q,m>>=1;
	}
	return ret;
}
void dfs1(int u){
	siz[u]=1;
	for(int i=h[u];i;i=a[i].r){
		if(a[i].x!=f[u])f[a[i].x]=u,dfs1(a[i].x),siz[u]+=siz[a[i].x],dfn[cnt++]=a[i].x;
	}
}
void work(int x,long long sum,long long p){
	if(x==n){
		ans=(ans+sum*p%Q)%Q;
		return;
	}
	int u=dfn[x];
	if(!a[h[u]].r){
		l[u]=1,work(x+1,sum,p);
		return;
	}
	long long sum2=0;
	for(int i=h[u];i;i=a[i].r){
		if(a[i].x!=f[u])sum2+=l[a[i].x];
	}
	for(int i=h[u];i;i=a[i].r){
		if(a[i].x!=f[u]){
			l[u]=l[a[i].x]+1,work(x+1,sum+siz[u]-1-siz[a[i].x],p*l[a[i].x]%Q*ksm(sum2)%Q);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
//	if(c==6||c==7){
//		while(t--)printf("0\n");
//		return 0;
//	}
	while(t--){
		scanf("%d",&n),cnt=1,ans=0;
		for(int i=1;i<=n;i++)h[i]=0;
		for(int i=1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			a[cnt].x=v,a[cnt].r=h[u],h[u]=cnt++,a[cnt].x=u,a[cnt].r=h[v],h[v]=cnt++;
		}
		cnt=0,dfs1(1),dfn[cnt]=1;
		work(0,0,1),printf("%lld\n",ans);
	}
	return 0;
}