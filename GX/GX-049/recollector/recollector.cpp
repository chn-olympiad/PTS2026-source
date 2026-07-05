#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,t,n,k,head[5005],dp[5005][5005],g[5005],ans,len[5005],gg[5005],ny[5005],sz[5005];
struct line{
	int to,pre;
}b[10005];
void add(int u,int v){
	k++;
	b[k].to=v;
	b[k].pre=head[u];
	head[u]=k;
}
long long ksm(long long a,long long b){
	long long ji=1;
	while(b){
		if(b&1)ji*=a,ji%=mod;
		a*=a;
		a%=mod;
		b>>=1;
	}
	return ji;
}
void dfs(int u,int f){
	int maxx=0;
	sz[u]=1;
	for(int i=head[u];i;i=b[i].pre){
		if(b[i].to==f)continue;
		dfs(b[i].to,u);
		sz[u]+=sz[b[i].to];
		if(len[b[i].to]>maxx)maxx=len[b[i].to];
	}
	if(!maxx)dp[u][1]=1;
	len[u]=maxx+1;
	int sum=0,cnt=0;
	for(int j=0;j<=n;j++)g[j]=0;
	g[0]=1;
	for(int i=head[u];i;i=b[i].pre){
		if(b[i].to==f)continue;
		for(int l=sum;l>=cnt;l--)for(int o=1;o<=len[b[i].to];o++)gg[l+o]=(gg[l+o]+1ll*g[l]*dp[b[i].to][o]%mod)%mod;
		cnt++;
		sum+=len[b[i].to];
		for(int l=cnt;l<=sum;l++)g[l]=gg[l],gg[l]=0;
	}
	for(int i=head[u];i;i=b[i].pre){
		if(b[i].to==f)continue;
		sum-=len[b[i].to];
		cnt--;
		for(int l=sum;l>=cnt;l--){
			gg[l]=1ll*g[l+len[b[i].to]]*ksm(dp[b[i].to][len[b[i].to]],mod-2)%mod;
			for(int o=1;o<=len[b[i].to];o++)g[l+o]=(g[l+o]-1ll*gg[l]*dp[b[i].to][o]%mod+mod)%mod;
		}
		for(int l=cnt;l<=sum+len[b[i].to];l++)g[l]=gg[l],gg[l]=0;
		for(int j=1;j<=len[b[i].to];j++){
			for(int l=cnt;l<=sum;l++){
				dp[u][j+1]=(dp[u][j+1]+1ll*dp[b[i].to][j]*g[l]%mod*j%mod*ny[l+j]%mod)%mod;
				ans=(ans+1ll*dp[b[i].to][j]*g[l]%mod*j%mod*ny[l+j]%mod*(sz[u]-sz[b[i].to]-1)%mod)%mod;
			}
		}
		for(int l=sum;l>=cnt;l--)for(int o=1;o<=len[b[i].to];o++)gg[l+o]=(gg[l+o]+1ll*g[l]*dp[b[i].to][o]%mod)%mod;
		cnt++;
		sum+=len[b[i].to];
		for(int l=cnt;l<=sum;l++)g[l]=gg[l],gg[l]=0;
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<=5000;i++)ny[i]=ksm(i,mod-2);
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++)head[i]=0,len[i]=0,g[i]=0;
		for(int i=0;i<=n;i++)for(int j=1;j<=n;j++)dp[i][j]=0;
		k=0;
		ans=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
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
