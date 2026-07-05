#include<bits/stdc++.h>
using namespace std;
#define N 5005
#define int long long
#define pb push_back
const int mod = 998244353;
int n,m,i,j,ans,c,t,a,b,sn[N],pro[N],flag[N],len[N],fa[N],s[N];
std::vector<int>G[N]; 
int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		b>>=1,a=a*a%mod;
	}
	return res;
}
void dfs1(int x,int k){
	fa[x]=k,sn[x]=1;
	for(int y:G[x]){
		if(y==k) continue;
		dfs1(y,x),sn[x]+=sn[y];
	}
	s[++m]=x;
}
int calc(){
	int tot=0;
	for(int i=2;i<=n;i++) tot=(tot+(1-flag[i])*sn[i]%mod)%mod;
	return tot;
} 
void dfs(int k,int v){
	if(G[s[k]].size()==1 && s[k]!=1){
		len[s[k]]=1,dfs(k+1,v);
		return;
	}
	if(k>n){
		ans=(ans+v*calc()%mod)%mod;
		return;
	}
	int sum=0,p;
	for(int y:G[s[k]]){
		if(y==fa[s[k]]) continue;
		sum=(sum+len[y])%mod;
	}
	int D=qpow(sum,mod-2);
	for(int y:G[s[k]]){
		if(y==fa[s[k]]) continue;
		p=len[y]*D%mod,len[s[k]]=len[y]+1;
		flag[y]=1,dfs(k+1,v*p%mod),flag[y]=0;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n),m=0;
		for(i=1;i<=n;i++) G[i].clear();
		for(i=1;i<n;i++){
			scanf("%lld%lld",&a,&b);
			G[a].pb(b),G[b].pb(a);
		}
		ans=0,dfs1(1,0);
		dfs(1,1);
		printf("%lld\n",ans);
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
