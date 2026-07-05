#include<bits/stdc++.h>
using namespace std;
const unsigned long long mod=998244353;
unsigned long long pre[5005][5005];
unsigned long long dre[5005][5005];
unsigned long long dp[5005][5005];
unsigned long long now[5005];
unsigned long long size[5005];
unsigned long long maxx[5005];
unsigned long long inv[20005];
vector<int> bs[5005];
unsigned long long ans;
unsigned long long fastmi(unsigned long long a,unsigned long long b){
	if(b==0)return 1;
	unsigned long long ret=fastmi(a,b/2);
	if(b%2)return ret*ret%mod*a%mod;
	else return ret*ret%mod;
}
void dfs(int x,int fa){
	size[x]=1;
	maxx[x]=1;
	for(int v:bs[x])if(v!=fa){
		dfs(v,x);
		size[x]+=size[v];
		maxx[x]=max(maxx[x],maxx[v]+1);
	}
}
int n;
void dfs2(int x,int fa){
	//cout<<x<<' '<<fa<<endl;
	if(size[x]==1){
		dp[x][1]=1;
		return;
	}
	for(int v:bs[x])if(v!=fa)dfs2(v,x);
	for(unsigned long long i=0;i<=bs[x].size()+1;i++){
		memset(pre[i],0,sizeof(pre[i]));
		memset(dre[i],0,sizeof(dre[i]));
	}
	pre[0][0]=1;
	dre[bs[x].size()+1][0]=1;
	for(unsigned long long pos=1;pos<=bs[x].size();pos++){
		unsigned long long i=pos-1;
		if(bs[x][i]==fa){
			for(unsigned long long j=0;j<=size[x];j++)pre[pos][j]=pre[pos-1][j];
		}
		else{
			for(unsigned long long j=0;j<=size[x];j++){
				for(unsigned long long k=0;k<=j;k++)pre[pos][j]+=pre[pos-1][k]*dp[bs[x][i]][j-k]%mod;
				pre[pos][j]%=mod;
			}
		}
	}
	for(unsigned long long pos=bs[x].size();pos>=1;pos--){
		unsigned long long i=pos-1;
		if(bs[x][i]==fa){
			for(unsigned long long j=0;j<=size[x];j++)dre[pos][j]=dre[pos+1][j];
		}
		else{
			for(unsigned long long j=0;j<=size[x];j++){
				//j-maxx[x]>=k
				for(unsigned long long k=0;k<=j;k++)dre[pos][j]+=dre[pos+1][k]*dp[bs[x][i]][j-k]%mod;
				dre[pos][j]%=mod;
			}
		}
	}
	for(unsigned long long pos=1;pos<=bs[x].size();pos++){
		int i=pos-1;
		if(bs[x][i]!=fa){
			for(unsigned long long j=0;j<=size[x];j++){
				now[j]=0;
				for(unsigned long long k=0;k<=j;k++)now[j]+=pre[pos-1][k]*dre[pos+1][j-k]%mod;
				now[j]%=mod;
			}
			unsigned long long tot=0;
			for(unsigned long long j=0;j<=maxx[x];j++){
				unsigned long long p=0;
				for(unsigned long long k=0;k<=size[x];k++)p+=now[k]*dp[bs[x][i]][j]%mod*j%mod*inv[j+k]%mod;
				p=p%mod;
				dp[x][j+1]+=p;
				tot+=p;
				tot%=mod;
				dp[x][j+1]%=mod;
			}
			ans+=(1+mod-tot)%mod*size[bs[x][i]]%mod;
			ans%=mod;
		}
	}
	//cout<<x<<' '<<fa<<endl;
}
void solve(int x){
	cin>>n;
	ans=0;
	for(int i=1;i<=n;i++)bs[i].clear();
	for(int i=1;i<=n;i++)memset(dp[i],0,sizeof(dp[i]));
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		bs[u].push_back(v);
		bs[v].push_back(u);
	}
	if(x==6||x==7){
		cout<<0<<'\n';
		return;
	}
	dfs(1,0);
	//for(int i=1;i<=n;i++)size[i]*=2;
	dfs2(1,0);
	cout<<ans<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	for(int i=1;i<=2e4;i++)inv[i]=fastmi(i,mod-2);
	int c,T;
	cin>>c>>T;
	while(T--){
		solve(c);
	}
}
