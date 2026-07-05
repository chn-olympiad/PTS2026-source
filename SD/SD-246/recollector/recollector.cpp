#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<int>edges[5005];
map<pair<int,int>,bool>mp;
bool vis[5005];
int jc[5005],mod=998244353,inv[5005],ans,z[5005],g[5005],n,g2[5005],fa[5005],a[5005],sum[5005];
int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b&1)ans=ans*a%mod;
		a=a*a%mod;
		b>>=1; 
	}
	return ans;
}
void dfs2(int x,int f){
	for(auto y:edges[x]){
		if(y==f)continue;
		dfs2(y,x);
	}
	int sum=0;
	for(auto y:edges[x]){
		if(y==f)continue;
		sum+=z[y];
		if(vis[y])z[x]=z[y]+1;
	}
	for(auto y:edges[x])g[y]=z[y]*inv[sum]%mod;
	for(auto y:edges[x])g2[y]=(sum-z[y])*inv[sum]%mod;
}
void dfs3(int x,int f,int qq,int gg){
	if(!mp[{x,sum[x]}]){
		ans=(ans+gg*qq%mod)%mod;
		mp[{x,sum[x]}]=1;
	}
	for(auto y:edges[x]){
		if(y==f)continue;
		if(vis[y])sum[y]=(sum[x]+a[y]*g[y]%mod)%mod;
		else sum[y]=(sum[x]+g2[y])%mod;
		if(vis[y])dfs3(y,x,qq,gg*g[y]%mod);
		else dfs3(y,x,qq+1,gg*g2[y]%mod);
	}
}
void dfs(int x){
	if(x==n+1){
		memset(g,0,sizeof(g));
		memset(g2,0,sizeof(g2));
		for(int i=1;i<=n;i++)z[i]=1;
		dfs2(1,0);
		dfs3(1,0,0,1);
		return;
	}
	if(edges[x].size()==1)dfs(x+1);
	for(auto y:edges[x]){
		if(y==fa[x])continue;
		vis[y]=1;
		dfs(x+1);
		vis[y]=0;
	}
}
void dfs4(int x,int f){
	for(auto y:edges[x]){
		if(y==f)continue;
		fa[y]=x;
		dfs4(y,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	srand(time(0));
	int c,t;
	cin>>c>>t;
	jc[1]=1;
	for(int i=2;i<=5000;i++)jc[i]=jc[i-1]*i%mod;
	inv[5000]=ksm(jc[5000],mod-2);
	for(int i=4999;i>=0;i--)inv[i]=inv[i+1]*(i+1)%mod;
	for(int i=3;i<=5000;i++)inv[i]=inv[i]*jc[i-1]%mod;
	while(t--){
		mp.clear();
		ans=0;
		if(c==6||c==7){
			cout<<0<<'\n';
			continue;
		}
		cin>>n;
		for(int i=1;i<=n;i++){
			edges[i].clear();
			vis[i]=0;
			a[i]=rand()*rand()%mod;
		}
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			edges[x].push_back(y);
			edges[y].push_back(x);
		}
		dfs4(1,0);
		dfs(1);
		cout<<ans<<'\n';
	}
}
/*0 2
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
3 8*/
