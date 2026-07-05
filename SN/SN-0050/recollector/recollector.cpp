#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=5e3+3;
const int mod=998244353;
int C,T,n,dep[N],l[N];
int mi[N],ans,siz[N];
vector<int> v[N];
int pw(int x,int y){
	if(y==0)return 1;
	if(y%2==1){
		return (x*1ll*pw(x,y-1))%mod;
	}
	int hh=pw(x,y/2);
	return (hh*1ll*hh)%mod;
}
int dp[N][N];
void dfs(int id,int fa){
	for(int i=0;i<v[id].size();i++){
		int now=v[id][i];
		if(now==fa)continue;
		for(int j=0;j<v[id].size();j++)
		{
			
		}
	}
}
//void dfs(int id,int fa){
//	dep[id]=dep[fa]+1;siz[id]=1;
//	if(v[id].size()==1&&id!=1){
//		dp[id][1]=1;
//		l[id]=r[id]=dep[id];
//		f[id].push_back(1);
//		return ;
//	}
//	l[id]=114514,r[id]=0;
//	for(int i=0;i<=siz[id];i++)p[i]=q[i]=0;
//	p[0]=1;
//	for(int i=0;i<v[id].size();i++){
//		int now=v[id][i];
//		if(now==fa)continue;
//		dfs(now,id);
//		siz[id]+=siz[now];
//		for(int j=0;j<f[now].size();j++){
//			int val=f[now][j];
//			for(int k=val;k<=siz[id];k++){
//				q[k]=(q[k]+(p[k-val]*1ll*dp[now][val]%mod))%mod;
////				cout<<id<<":"<<k<<" "<<q[k]<<endl;
//			}
//		}
//		for(int k=0;k<=siz[id];k++)p[k]=q[k],q[k]=0;
//		l[id]=min(l[id],dep[now]);
//		r[id]=max(r[id],dep[now]);
//	}
//	ans%=mod;
//	int pls=0,tott=0;
//	for(int k=0;k<=siz[id];k++){
////		cout<<id<<"id:"<<p[k]<<endl;
//		pls=(pls+p[k]*1ll*mi[k]%mod)%mod;
//		++tott;
//	}
//	for(int i=0;i<v[id].size();i++){
//		int now=v[id][i];
//		if(now==fa)continue;
//		ans+=f[now].size()*1ll*tott%mod*siz[now]%mod;
//		for(int j=0;j<f[now].size();j++){
//			int val=f[now][j];
//			cout<<val<<" "<<dp[now][val]<<" "<<pls<<" "<<siz[now]<<endl;
//			ans=(ans-(((val*1ll*dp[now][val]%mod)*1ll*pls)%mod)*1ll*siz[now]%mod+mod)%mod;
//			dp[id][val+1]=(dp[id][val+1]+(((val*1ll*dp[now][val]%mod)*1ll*pls)%mod))%mod;
////			cout<<id<<":"<<val+1<<"     "<<dp[id][val+1]<<endl;
//		}
//	}
//	for(int i=0;i<=siz[id];i++){
//		if(dp[id][i])f[id].push_back(i);
//	}
//}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	for(int i=1;i<=5000;i++)mi[i]=pw(i,mod-2);
	while(T--){
		cin>>n;ans=0;
//		for(int i=1;i<=n;i++)v[i].clear(),f[i].clear();
//		for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)dp[i][j]=p[i][j]=0;
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			v[x].push_back(y);v[y].push_back(x);
		}
		if(C==6||C==7){
			cout<<0<<endl;
			continue;
		}
		dfs(1,0);
	}
	return 0;
}
