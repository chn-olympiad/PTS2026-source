#include<bits/stdc++.h>
#define lglg long long
using namespace std;

int cid,T,n,amt[5005],sml[5005],comb[5005][5005];
lglg ni[5005],dp[5005][5005],ndp[5005],f[5005],g[5005],ans;
const lglg modp=998244353;
vector<int>mp[5005];

lglg qpow(lglg x,int mi){
	lglg ca=1;for(;mi;mi>>=1,x=x*x%modp)if(mi&1)ca=ca*x%modp;
	return ca;
}

void dfs(int x,int fa){
	amt[x]=1;
	for(auto y:mp[x])if(y!=fa){
		dfs(y,x);amt[x]+=amt[y];
	}
	if(amt[x]==1){dp[x][1]=ndp[x]=sml[x]=1;return;}
	f[0]=amt[x]=1;
	for(auto y:mp[x])if(y!=fa){
		for(int i=amt[x]-1;i>=0;i--){
			for(int j=1;j<=amt[y];j++)f[i+j]=(f[i+j]+f[i]*dp[y][j])%modp;
			f[i]=0;
		}
		amt[x]+=amt[y];ans=(ans+amt[y])%modp;
	}
	for(auto y:mp[x])if(y!=fa){
		for(int i=0;i<amt[x];i++)g[i]=f[i];
		int ccap=amt[x]-amt[y]+sml[y],cap=amt[y]-sml[y];
		for(int i=sml[y];i<ccap;i++){
			g[i]=g[i]*ndp[y]%modp;
			for(int j=1;j<=cap;j++)g[i+j]=(g[i+j]+(modp-g[i])*dp[y][j+sml[y]])%modp;
		}
		for(int i=0;i<amt[x]-amt[y];i++)for(int j=sml[y];j<=amt[y];j++){
			lglg v=dp[y][j]*g[i+sml[y]]%modp*comb[i][j]%modp;
			dp[x][j+1]=(dp[x][j+1]+v)%modp;ans=(ans+amt[y]*(modp-v))%modp;
		}
	}
	for(int i=0;i<=amt[x];i++)f[i]=0;
	for(int i=1;i<=amt[x];i++)if(dp[x][i]){
		sml[x]=i;ndp[x]=qpow(dp[x][i],modp-2);
		break;
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ni[1]=1;for(int i=2;i<=5000;i++)ni[i]=(modp-modp/i)*ni[modp%i]%modp;
	for(int i=1;i<=5000;i++)for(int j=0;j<=i;j++)comb[i-j][j]=j*ni[i]%modp;
	cin.tie(0)->sync_with_stdio(0);
	cin>>cid>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			mp[x].push_back(y);mp[y].push_back(x);
		}
		dfs(1,1);cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			ndp[i]=sml[i]=0;
			for(int j=1;j<=amt[i];j++)dp[i][j]=0;
			amt[i]=0;mp[i].clear();
		}
		ans=0;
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
