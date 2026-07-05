#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,x,y,ans,hh[25],sz[5005];
vector<int>v[5005];
struct o{
	int gl,c;
};
vector<o>sl[5005];
const int mod=998244353;
int ksm(int x,int y){
	int b=1;
	while(y){
		if(y&1)b=b*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return b;
}
void dfs2(int x,int fa,int st,int ed,int gl,int sum){
	if(v[x][st]==fa)dfs2(x,fa,st+1,ed,gl,sum);
//		cout<<x<<' '<<v[x][st]<<' '<<st<<' '<<ed<<' '<<gl<<' '<<sum<<endl;
	if(st>ed){
		for(int i=0;i<=ed;i++)sl[x].push_back({gl*hh[i]%mod*ksm(sum,mod-2)%mod,hh[i]+1})
		,ans=(ans-sz[v[x][i]]*gl%mod*hh[i]%mod*ksm(sum,mod-2)%mod)%mod;
		return;
	}
	for(int i=0;i<sl[v[x][st]].size();i++){
		int sgl=sl[v[x][st]][i].gl,sc=sl[v[x][st]][i].c;
		hh[st]=sc;
		dfs2(x,fa,st+1,ed,gl*sgl%mod,sum+sc);
	}
}
void dfs1(int x,int fa,int dep){
	sz[x]=1;
	ans+=dep;
	for(int y:v[x]){
		if(y==fa)continue;
		dfs1(y,x,dep+1);
		sz[x]+=sz[y];
	}
	if(v[x].size()==1)sl[x].push_back({1,1});
	else dfs2(x,fa,0,(int)(v[x].size())-1,1,0);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		if(n<=20){
			for(int i=1;i<n;i++)cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
			dfs1(1,-1,0);
			ans+=mod;
			ans%=mod;
			cout<<ans<<endl;
			for(int i=1;i<=n;i++)v[i].clear(),sl[i].clear(),sz[i]=hh[i]=0;
			ans=0;
		}else cout<<0<<endl;
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
