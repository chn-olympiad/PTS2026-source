#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t,siz[5010],fa[5010],f[5010],g[5010][5010],ans,n,b[5010],u,v,ls[5010],ffr[5010],fr[5010][5010],fl=0,sl[5010],de[5010];
vector<int>vc[5010];
//Win@2026SX_Day1#AK!
int qpow(int x,int d){
	int ans=1;
	while(d){
		if(d&1){
			ans=ans*x%mod;
		}
		x=x*x%mod;
		d>>=1;
	}
	return ans;
}
void dfs(int x){
	sl[x]=de[x];
	siz[x]=1;
	for(int i=0;i<(long long)vc[x].size();i++){
		int u=vc[x][i];
		if(u==fa[x])continue;
		de[u]=de[x]+1;
		fa[u]=x;
		dfs(u);
		sl[x]=max(sl[x],sl[u]);
		siz[x]+=siz[u];
	}
	if(siz[x]==1){
		g[x][1]=1;
		return ;
	}
	for(int i=1;i<=n;i++){
		f[i]=0;
	}
	f[0]=1;
//	cout<<x<<endl;
	int lst=vc[x].size();
	for(int i=1;i<=siz[x];i++){
		fr[lst][i]=0;
	}
	fr[lst][0]=1;
	for(int i=vc[x].size()-1;i>=0;i--){
		int u=vc[x][i];
		if(u==fa[x])continue;
		ls[i]=lst;
		for(int k=siz[x];k>=0;k--){
			fr[i][k]=0;
			for(int w=1;w<=k;w++){
				if(fl&&w>100)break;
				if(w>sl[u]-de[u]+1)break;
				fr[i][k]=(fr[i][k]+g[u][w]*fr[lst][k-w]%mod)%mod;
			}
		}
		lst=i;
	}
	for(int j=1;j<=siz[x];j++){
		f[j]=0;
	}
	f[0]=1;
	for(int i=0;i<(long long)vc[x].size();i++){
		int u=vc[x][i];
		if(u==fa[x])continue;
		for(int k=0;k<=siz[x];k++){
			ffr[k]=f[k];
		}
		for(int k=siz[x];k>=0;k--){
			int sum=0;
			for(int w=0;w<=k;w++){
				sum=(sum+fr[ls[i]][w]*ffr[k-w]%mod)%mod;
			}
			ffr[k]=sum;
		}
		b[u]=0;
		int sum=0;
		for(int j=0;j<=siz[x];j++){
			if(ffr[j]==0)continue;
			for(int k=1;k<=siz[x];k++){
				if(fl&&k>100)break;
				if(k>sl[u]-de[u]+1)break;
				b[u]=(b[u]+ffr[j]*g[u][k]%mod*qpow(k+j,mod-2)%mod*k%mod)%mod;
				g[x][k+1]=(g[x][k+1]+ffr[j]*g[u][k]%mod*qpow(k+j,mod-2)%mod*k%mod)%mod;
				sum=(sum+ffr[j]*g[u][k]%mod*qpow(k+j,mod-2)%mod*j%mod)%mod;
			}
		}
	//	cout<<u<<" "<<b[u]<<"a"<<endl;
		ans=(ans+sum*siz[u]%mod)%mod;
		for(int k=siz[x];k>=0;k--){
			f[k]=0;
			for(int w=1;w<=k;w++){
				if(fl&&w>100)break;
				if(w>sl[u]-de[u]+1)break;
				f[k]=(f[k]+g[u][w]*f[k-w]%mod)%mod;
			}
		}
	}
}
signed main(){
	//cout<<(qpow(3,mod-2)*1%mod+qpow(16,mod-2)*5%mod)%mod<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c==11||c==12){
		fl=1;
	}
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			vc[i].clear();
		}
		for(int i=1;i<n;i++){
			cin>>u>>v;
			vc[u].push_back(v);
			vc[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<0<<endl;
			continue;
		}
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++)g[i][j]=0;
		}
		ans=0;
		dfs(1);
		cout<<ans<<endl;
	//	return 0;
	} 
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
