#include<bits/stdc++.h>//求 48 pts
using namespace std;
const int mod=998244353;
int c,n,t,inv[5005],siz[5005],inf=5000;
vector<int>z[5005];
int f[5005][5005],te[5005],ans;
vector<int>sum[5005][5005];
void dfs(int x,int fa){
	for(int j=0;j<=n;j++)sum[x][j].push_back(0);
	for(int i:z[x]){
		if(i==fa)continue;
		for(int j=0;j<=n;j++){
			sum[x][j].push_back(0);
		}
	}
	int cnt=0,tete=sum[x][0].size()-1;
	if(z[x].size()==1&&fa)f[x][1]=1;
	else for(int i=1;i<=tete;i++)sum[x][0][i]=1;
	siz[x]=1;
	for(int i:z[x]){
		if(i==fa)continue;
		cnt++;
		dfs(i,x);
		siz[x]+=siz[i];
		for(int op=1;op<=tete;op++){
			if(op==cnt)continue;
			for(int j=1;j<=siz[x];j++){//和 
				for(int k=1;k<=min({j,siz[i],inf});k++){//链长
				 	te[j]+=1ll*sum[x][j-k][op]*f[i][k]%mod;
				 	if(te[j]>=mod)te[j]-=mod;
				}
			}
			for(int j=0;j<=n;j++)sum[x][j][op]=te[j],te[j]=0;
		}
	}
	cnt=0;
	for(int j:z[x]){
		if(j==fa)continue;
		cnt++;
		int tem=0;
		for(int k=1;k<=siz[x];k++){//和 
			for(int q=1;q<=min({k,siz[j],inf});q++){//链长 
				int temp=1ll*sum[x][k-q][cnt]*f[j][q]%mod*q%mod*inv[k]%mod;
				f[x][q+1]+=temp;
				if(f[x][q+1]>=mod)f[x][q+1]-=mod;
				tem+=temp;
				if(tem>=mod)tem-=mod;
			}
		}
		ans+=1ll*(siz[x]-siz[j]-1)*tem%mod;
		if(ans>=mod)ans-=mod;	
	}
}
int qpow(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;
		y>>=1;
	}
	return ans;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==11||c==12)inf=100;
	for(int i=1;i<=5000;i++)inv[i]=qpow(i,mod-2);
	while(t--){
		ans=0;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			z[u].push_back(v),z[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n"; 
		for(int i=1;i<=n;i++)for(int k=0;k<=n;k++)sum[i][k].clear();
		for(int i=1;i<=n;i++)for(int k=0;k<=n;k++)f[i][k]=0;
		for(int i=1;i<=n;i++)z[i].clear();
	}
	return 0;
}
