#include<iostream>
#include<cstdio>
#include<vector>
#define ll long long
using namespace std;
const int N=5005,mod=998244353;
int c,T,n,u,v,f[N],g[N],ans[N],ans_;
vector<int> to[N]; 
void clr(){
	for(int i=1;i<=n;i++) f[i]=0;
	for(int i=1;i<=n;i++) g[i]=0;
	for(int i=1;i<=n;i++) ans[i]=0;
	for(int i=1;i<=n;i++) to[i].clear();
	ans_=0,n=0;
	return;
}
int ksm(int x,int y){
	if(!y) return 1;
	ll res=ksm(x,y>>1);
	(res*=res)%=mod;
	if(y%2) (res*=x)%=mod;
	return (int)res;
}
void dfs(int x,int y){
	g[x]=1;
	int sum=0;
	for(int i:to[x]){
		if(i==y) continue;
		dfs(i,x);
		sum+=g[i];
		if(sum>=mod) sum-=mod;
	}
	sum=ksm(sum,mod-2);
	for(int i:to[x]){
		if(i==y) continue;
		f[i]=(ll)g[i]*sum%mod;
		g[x]+=(ll)f[i]*g[i]%mod;
		if(g[x]>=mod) g[x]-=mod;
	}
	return;
}
void calc(int x,int y){
	ans[x]=ans[y]+1-f[x];
	if(ans[x]>=mod) ans[x]-=mod;
	if(ans[x]<0) ans[x]+=mod;
	for(int i:to[x]){
		if(i==y) continue;
		calc(i,x);
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			to[u].push_back(v);
			to[v].push_back(u);
		}
		dfs(1,0);
		f[1]=1;
		calc(1,0);
		for(int i=2;i<=n;i++) ans_+=ans[i],ans_-=((ans_>=mod)?mod:0);
		printf("%d\n",ans_);
		clr();
	}
	return 0;
}
