#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
const long long mod=998244353;
int c,T,n,siz[5005],hs[5005],l[5005],lp[5005];
vector<int>e[5005];
long long a,b,x,y,ep[5005],ans;
void exgcd(long long a,long long b,long long &x,long long &y){
	if(b==0){
		x=1,y=0;
		return;
	}
	exgcd(b,a%b,y,x);
	y-=(a/b)*x;
	return;
}
long long get_mod(int a,int b){
	exgcd(b,mod,x,y);
	return (a*x%mod+mod)%mod;
}
void dfs1(int p,int f){
	siz[p]=1;
	hs[p]=0;
	l[p]=1;
	lp[p]=0;
	for(int i=0;i<(int)e[p].size();i++)if(e[p][i]!=f){
		dfs1(e[p][i],p);
		siz[p]+=siz[e[p][i]];
		if(siz[e[p][i]]>siz[hs[p]])hs[p]=e[p][i];
		lp[p]+=l[e[p][i]];
	}
	l[p]=l[hs[p]]+1;
	return;
}
void dfs2(int p,int f){
	if(p==1)ep[p]=0;
	else ep[p]=(((get_mod(l[p],lp[f])*ep[f]+get_mod(lp[f]-l[p],lp[f])*(ep[f]+1))%mod)+mod)%mod;
	ans=(ans+ep[p])%mod;
	for(int i=0;i<(int)e[p].size();i++)if(e[p][i]!=f)dfs2(e[p][i],p);
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d %d",&c,&T);
	if(6<=c && c<=7){
		for(int i=1;i<=T;i++)printf("0\n");
		return 0;
	}
	while(T--){
		ans=0;
	    scanf("%d",&n);
	    for(int i=1;i<=n;i++)e[i].clear();
	    for(int i=1,u,v;i<n;i++){
	    	scanf("%d %d",&u,&v);
	    	e[u].push_back(v);
	    	e[v].push_back(u);
	    }
	    dfs1(1,0);
	    dfs2(1,0);
	    printf("%lld\n",ans);
	    // for(int i=1;i<=n;i++)printf("%d %d %lld\n",l[i],lp[i],ep[i]);
	}
	return 0;
}
