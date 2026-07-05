#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include<algorithm>
#define ll long long
using namespace std;
const int N=5e3+5;
const int Mod=998244353;
int n;
vector<int> v[N];
int dep[N],siz[N];
ll gl[N][N],tmp[N];
ll inv[N];
ll dp[N];
vector<int> son;
ll ans=0;
ll ksm(ll x,ll y){
	ll res=1;
	while(y){
		if(y&1) res=res*x%Mod;
		y>>=1;
		x=x*x%Mod;
	}
	return res;
}
void add(int x,int &si){
	int to=son[x];
	si+=dep[to];
	for(int i=0;i<=si;i++) tmp[i]=dp[i],dp[i]=0;
	for(int i=0;i<=si;i++){
		for(int j=1;j<=min(dep[to],i);j++){
			dp[i]=(dp[i]+tmp[i-j]*gl[to][j]%Mod)%Mod;
		}
	}
}
void calc(int x,int si,int l,int r){
	if(l>r) return ;
	if(l==r){
		int to=son[l];
		ll ttt=0;
		for(int xx=0;xx<=si;xx++){
			for(int k=1;k<=dep[to];k++){
				gl[x][k+1]=(gl[x][k+1]+dp[xx]*gl[to][k]%Mod*k%Mod*inv[k+xx]%Mod)%Mod;
				ttt=(ttt+dp[xx]%Mod*gl[to][k]%Mod*k%Mod*inv[k+xx]%Mod)%Mod;
			}
		}
		ans=(ans+(1ll-ttt+Mod)*siz[to]%Mod)%Mod;
		return ;
	}
	int mid=(l+r)/2;
	ll tm[N];
	memcpy(tm,dp,sizeof dp);
	int tt=si;
	for(int i=l;i<=mid;i++){
		add(i,si);
	}
	calc(x,si,mid+1,r);
	memcpy(dp,tm,sizeof tm);
	si=tt;
	for(int i=mid+1;i<=r;i++){
		add(i,si);
	}
	calc(x,si,l,mid);
}
void dfs(int x,int fa){
	int si=0;
	siz[x]=1;
	dep[x]=1;
	for(int i=0;i<v[x].size();i++){
		int to=v[x][i];
		if(to==fa) continue;
		dfs(to,x);
		siz[x]+=siz[to];
		dep[x]=max(dep[to]+1,dep[x]);
	}
	son.clear();
	son.push_back(0);
	memset(dp,0,sizeof dp);
	dp[0]=1;
	for(int i=0;i<v[x].size();i++){
		int to=v[x][i];
		if(to==fa) continue;
		son.push_back(to);
	}
	calc(x,si,1,son.size()-1);
	if(son.size()==1) gl[x][1]=1,gl[x][0]=0;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	for(int i=1;i<=5000;i++) inv[i]=ksm(i,Mod-2);
	while(T--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++){
			v[i].clear();
			memset(gl[i],0,sizeof gl[i]);
		}
		int x,y;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
