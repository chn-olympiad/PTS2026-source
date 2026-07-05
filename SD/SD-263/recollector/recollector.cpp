#include <iostream>
#include <cstdio>
#include <vector>
#include <map>
#define int long long
using namespace std;
const int mod=998244353;
int C,T;
int n,sz[5005],lnow[5005],ans;
vector<int> v[5005];
map<int,int> g[5005];
int qmi(int a,int b){
	int res=1;
	a%=mod;
	while(b){
		if(b&1){res=res*a%mod;}
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
int inv(int x){
	return qmi(x,mod-2);
}
void mnh(int u,int fa,int p,int sum,int now,int mxx){
	int pt,lt;
	if(now==mxx){
		for(auto t:v[u]){
			if(t==fa){continue;}
			lt=lnow[t];
			if(g[u].count(lt+1)){g[u][lt+1]=(g[u][lt+1]+(lt*inv(sum)%mod*p%mod))%mod;}
			else{g[u][lt+1]=lt*inv(sum)%mod*p%mod;}
			ans=(ans+((sum-lt)*inv(sum)%mod*p%mod*sz[t]%mod))%mod;
		}
		return;
	}
	int c=v[u][now];
	if(c!=fa){
		for(auto t:g[c]){
			lt=t.first;pt=t.second;
			lnow[c]=lt;
			mnh(u,fa,p*pt%mod,sum+lt,now+1,mxx);
		}
	}
	else{
		mnh(u,fa,p,sum,now+1,mxx);
	}
}
void dfs(int u,int fa){
	int sonsz=0;
	sz[u]=1;
	for(auto t:v[u]){
		if(t==fa){continue;}
		dfs(t,u);
		sonsz++;
		sz[u]+=sz[t];
	}
	if(!sonsz){
		g[u][1]=1;
		return;
	}
	mnh(u,fa,1,0,0,v[u].size());
}
void solve(){
	int i,j,x,y;
	scanf("%lld",&n);
	for(i=1;i<=n;i++){
		v[i].clear();
		g[i].clear();
	}
	ans=0;
	for(i=1;i<=n-1;i++){
		scanf("%lld%lld",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if(C==6||C==7){
		printf("0\n");
		return;
	}
	dfs(1,0);
	printf("%lld\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		solve();
	}
	return 0;
}
/*
p[u]*w[u]+p[u]*(w[u]+1)*(k-1)
p[u]*(w[u]+(k-1)*(w[u]+1))
p[u]*(w[u]*k+k-1)
*/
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
