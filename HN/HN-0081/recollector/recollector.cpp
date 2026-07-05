#include<bits/stdc++.h>
#define int long long
using namespace std;
const long long mod=998244353;
vector<int>v[5005];
// int f[5005][5005],g[5005];
vector<int>yz[5005];
int dy[5005][5005];
int dep[5005];
int siz[5005];
int mx=0;
int ff[5005];
int fac[5005],inv[5005],inv2[5005];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	siz[x]=1;ff[x]=fa;
	if(x!=1&&v[x].size()==1)yz[x].push_back(x),dy[x][x]=1;
	for(int i:v[x]){
		if(i==fa)continue;
		dfs(i,x);
		for(int j:yz[i])yz[x].push_back(j);
		siz[x]+=siz[i];
	}
	mx=max(mx,(int)v[x].size());
}
int jj=0;
int f[5005];
int gl[5005];
void dfs4(int id,int x,int gg,int gt){
	if(x==jj){		for(int i:v[id]){

			if(i==ff[id])continue;
			dy[id][f[i]]=(dy[id][f[i]]+(dep[f[i]]-dep[i]+1)*inv[gg]%mod*gt)%mod;
			gl[i]=(gl[i]+(dep[f[i]]-dep[i]+1)*inv[gg]%mod*gt)%mod;
			// cout<<(dep[f[i]]-dep[i]+1)<<" "<<(dep[f[i]]-dep[i]+1)*inv[gg]%mod<<"\n";
		}
		return;
	}
	if(v[id][x]==ff[id])dfs4(id,x+1,gg,gt);
	else{
		int y=v[id][x];
		for(int i:yz[y]){
			f[y]=i;
			dfs4(id,x+1,gg+dep[i]-dep[y]+1,gt*dy[y][i]%mod);
		}
	}
}
void dfs3(int x,int fa){
	for(int i:v[x]){
		if(i==fa)continue;
		dfs3(i,x);
	}
	jj=v[x].size();
	dfs4(x,0,0,1);
}
int ans=0,zz=0;
void dfs2(int x,int fa){
	if(x!=1){
		ans=(ans+siz[x]*gl[x])%mod;
	}
	zz+=dep[x]-1;
	for(int i:v[x]){
		if(i==fa)continue;
		dfs2(i,x);
	}
}
int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b%2)ans=ans*a%mod;
		a=a*a%mod;
		b/=2;
	}
	return ans;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fac[0]=1;
	for(int i=1;i<=5000;i++)fac[i]=fac[i-1]*i%mod;
	inv2[5000]=ksm(fac[5000],mod-2);
	for(int i=5000;i>=1;i--)inv2[i-1]=inv2[i]*i%mod;
	for(int i=0;i<=5000;i++){
		inv[i]=inv2[i]*fac[i-1]%mod;
	}
	int ID,T;
	cin>>ID>>T;
	while(T--){
		int n;
		cin>>n;
		for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)dy[i][j]=0;
		ans=0;
		for(int i=0;i<=n;i++)v[i].clear(),yz[i].clear(),gl[i]=0;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		zz=0;
		dfs(1,0);
		if(mx<=2){
			cout<<"0\n";
			continue;
		}
		else{
			dfs3(1,0);
			dfs2(1,0);
			// for(int i=1;i<=10;i++,cout<<"\n")for(int j=1;j<=10;j++)cout<<dy[i][j]<<" ";
			// cout<<zz<<" "<<ans<<"\n";
			cout<<(zz-ans+mod)%mod<<"\n";
			// cout<<"?";
		}
	}
	return 0;
}