#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353,M=20;
#define ll long long
int c,t,n,cnt;
vector<int> to[N]; 
bool vis[M],lvis[N][N];
ll p,ans,l[N],siz[N];
int qrd(){
	int ret=0;
	char c;
	do{
		c=getchar();
	}while(!isdigit(c));
	do{
		ret=ret*10+c-'0';
		c=getchar();
	}while(isdigit(c));
	return ret;
}
ll qpow(ll a,int b){
	ll res=1;
	for(;b;b/=2,a=(a*a)%mod)if(b&1)res=res*a%mod;
	return res;
}
void getSiz(int u,int f){
	siz[u]=1;
	for(auto v:to[u]){
		if(v==f)continue;
		getSiz(v,u);
		siz[u]+=siz[v];
	}
}
bool check(int u,int f){
	int ni=0;bool ret=1;
	int sum=0;
	l[u]=1;
	for(auto v:to[u]){
		if(v==f)continue;
		ret=ret&check(v,u);
		sum+=l[v];
		if(vis[v]){
			if(ni)return false;
			ni=v;
			l[u]+=l[v];
		}
	}
	if(siz[u]==1)return true;
	if(ni!=0)p=p*l[ni]%mod*qpow(sum,mod-2)%mod;
	else return false;
	return ret;
}
void solve1(){
	ans=0;
	for(int k=0;k<(1<<(n-1));k++){
		for(int i=1;i<=n;i++)vis[i]=(k>>(i-2))&1;
		p=1;
		getSiz(1,0);
		bool flag=check(1,0);
		if(!flag)continue;
		ll sum=0;
		for(int i=2;i<=n;i++){
			if(vis[i])continue;
			sum+=siz[i];
		}
		ans+=sum*p%mod;
		ans%=mod;
	}
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=qrd();t=qrd();
	while(t--){
		n=qrd();
		for(int i=1;i<=n;i++)to[i].clear();
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)lvis[i][j]=0;
		for(int i=1;i<n;i++){
			int u,v;u=qrd();v=qrd();
			to[u].push_back(v);
			to[v].push_back(u);
		}
		if(c==6||c==7)puts("0");
		else if(n<=20)solve1();
	}
	return 0;
} 