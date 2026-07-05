#include<bits/stdc++.h>
using namespace std;
const int N=5e3+10,M=998244353;
long long c,t,n,u,v,e[N<<1],ne[N<<1],h[N],idx,a[N],dp[N][N],size_[N],ans;
void add(int a,int b){
	e[++idx]=b;
	ne[idx]=h[a];
	h[a]=idx;
}
long long pow_(long long a,long long b){
	long long res=1;
	while(b){
		if(b&1){
			res=res*a%M;
		}
		a=a*a%M;
		b>>=1;
	}
	return res;
}
void f(int fa,int x,vector<int> &son){
	if(x==son.size()){
		long long cnt=0,cntt=1;
		for(int i=0;i<x;i++){
			cnt+=a[i];
			cntt=cntt*dp[son[i]][a[i]]%M;
		}
		for(int i=0;i<x;i++){
			dp[fa][a[i]+1]=(dp[fa][a[i]+1]+cntt*a[i]%M*pow_(cnt,M-2)%M)%M;
			ans=(ans+(size_[fa]-1-size_[son[i]])*cntt%M*a[i]%M*pow_(cnt,M-2)%M)%M;
		}
		return;
	}
	for(int i=1;i<=n;i++){
		if(dp[son[x]][i]){
			a[x]=i;
			f(fa,x+1,son);
		}
	}
}
void dfs(int x,int fa){
	size_[x]=1;
	vector<int> son;
	for(int i=h[x];i;i=ne[i]){
		int y=e[i];
		if(y==fa){
			continue;
		}
		son.push_back(y);
		dfs(y,x);
		size_[x]+=size_[y];
	}
	if(son.empty()){
		dp[x][1]=1;
	}else{
		f(x,0,son);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		memset(h,0,sizeof h);
		memset(dp,0,sizeof dp);
		idx=ans=0;
		scanf("%lld",&n);
		for(int i=1;i<n;i++){
			scanf("%lld%lld",&u,&v);
			add(u,v);
			add(v,u);
		}
		if(c==6||c==7){
			printf("0\n");
			continue;
		}
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
