#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int C,T,n,k,x,y,t,s,a[5005],l[5005],f[5005],hd[5005],fa[5005],bz[5005],bb[5005],BB[5005],to[10005],nt[10005],g[5005][2];
int pw(int x,int y){
	int s=1;
	while(y){
		if(y&1) s=s*x%mod;
		x=x*x%mod,y>>=1;
	}
	return s;
}
void add(int x,int y){
	nt[++k]=hd[x];
	to[k]=y,hd[x]=k;
}
void ss(int d,int x){
	for(int i=hd[d];i;i=nt[i]){
		if(to[i]==x) continue;
		bb[d]=1,fa[to[i]]=d,ss(to[i],d);
	}
}
void JS(int d,int x){
	if(x==1||a[d]!=x) return;
	l[d]=l[x]+1,JS(fa[d],d);
}
void js(int d,int x){
	for(int i=hd[d];i;i=nt[i]){
		if(to[i]==x) continue;
		f[to[i]]=f[d]+(a[d]!=to[i]);
		js(to[i],d);
	}
}
void wk(){
	for(int i=1;i<=n;i++) f[i]=0,l[i]=1;
	for(int i=1;i<=n;i++) if(!bb[i]&&BB[i]) JS(fa[i],i);
	js(1,0),x=y=1;
	for(int i=1;i<=n;i++){
		if(!a[i]) continue;
		s=0;
		for(int j=hd[i];j;j=nt[j]){
			if(to[j]==fa[i]) continue;
			s+=l[to[j]];
		}
		x*=l[a[i]],y*=s;
		t=__gcd(x,y),x/=t,y/=t;
	}
	for(int i=1;i<=n;i++){
		if(!f[i]) continue;
		int u=x*f[i],v=y;
		t=__gcd(u,v),u/=t,v/=t;
		if(g[i][0]){
			u*=g[i][1],g[i][0]*=v,v*=g[i][1];
			u+=g[i][0],t=__gcd(u,v),u/=t,v/=t;
		}
		g[i][0]=u,g[i][1]=v;
	}
}
void dfs(int d){
	if(d>n){wk();return;}
	if(!bb[d]){dfs(d+1);return;}
	for(int i=hd[d];i;i=nt[i]){
		if(to[i]==fa[d]) continue;
		a[d]=to[i],BB[to[i]]=1;
		dfs(d+1),BB[to[i]]=0;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld",&n),k=0;
		memset(g,0,sizeof g);
		for(int i=1;i<=n;i++) a[i]=hd[i]=bz[i]=bb[i]=0;
		for(int i=1,u,v;i<n;i++){
			scanf("%lld%lld",&u,&v);
			add(u,v),add(v,u);
		}
		ss(1,0),dfs(1),x=y=0;
		for(int i=1;i<=n;i++){
			if(!g[i][0]) continue;
			if(!x){x=g[i][0],y=g[i][1];continue;}
			x*=g[i][1],g[i][0]*=y,y*=g[i][1];
			x+=g[i][0],t=__gcd(x,y),x/=t,y/=t;
		}
		printf("%lld\n",x*pw(y,mod-2)%mod);
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
