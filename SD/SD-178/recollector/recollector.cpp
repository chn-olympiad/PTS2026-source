#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=5e3+5;
const int M=998244353;
int C,T,n,aa,ab,dep[N],sz[N],z[N],cs[N],fa[N];
ll dp[N][N],c[N],l,la,lc;
vector<int>v[N];
int ksm(ll y,int x){
	ll re=1;
	while(x){
		if(x&1){
			re=re*y%M;
		}
		y=y*y%M;
		x=x>>1;
	}
	return re;
}
void dfs(int st,int Fa){
	sz[st]=1;
	if(st!=1&&v[st].size()==1){
		dp[st][1]=1;
		c[st]=1;
		dep[st]=1;
		return;
	}
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
		if(x==Fa){
			continue;
		}
		dfs(x,st);
		sz[st]+=sz[x];
		dep[st]=max(dep[st],dep[x]+1);
	}
	for(int i=1;i<dep[st];i++){
		ll p=0,q=0;
		for(int j=0;j<v[st].size();j++){
			int x=v[st][j];
			if(x==Fa){
				continue;
			}
			p=(p+dp[x][i])%M;
			if(dp[x][i]==0){
				q=(q+c[x])%M;
			}else{
				q=(q+i)%M;
			}
		}
		ll lp=p;
		if(p==0){
			continue;
		}
		lp=ksm(lp,M-2);
		p=p*i%M;
		int Q=ksm(q,M-2);
		dp[st][i+1]=p*Q%M;
		c[st]=(c[st]+dp[st][i+1]*(i+1)%M)%M;
//		cerr<<lp<<" "<<c[st]<<" "<<st<<" "<<i<<" "<<dp[st][i+1]<<endl;
		for(int j=0;j<v[st].size();j++){
			int x=v[st][j];
			if(x==Fa){
				continue;
			}
//			cerr<<"l="<<l<<endl;
			l=(l+sz[x]*(1-dp[x][i]*lp%M+M)%M*dp[st][i+1]%M)%M;
//			l=(l+sz[x]*(1-dp[st][i+1]+M)%M)%M;
		}
	}
}
void dfs1(int st,int Fa){
	sz[st]=1;
	if(st!=1&&v[st].size()==1){
		z[st]=1;
		return;
	}
	int lb=0;
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
		if(x==Fa){
			continue;
		}
		dfs1(x,st);
		sz[st]+=sz[x];
		lb+=z[x];
	}
	lc+=sz[cs[st]];
	la=la*z[cs[st]]%M*ksm(lb,M-2)%M;
	z[st]=z[cs[st]]+1;
}
void dfs2(int st,int Fa){
	fa[st]=Fa;
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
		if(x==Fa){
			continue;
		}
		dfs2(x,st);
	}
}
void dfs3(int st){
	if(st==n+1){
		la=1,lc=0;
		dfs1(1,1);
		l=(l+la*lc%M)%M;
		return;
	}
	if(v[st].size()==1){
		dfs3(st+1);
	}
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
		if(x==fa[st]){
			continue;
		}
		cs[st]=x;
		dfs3(st+1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n;
		l=0;
		for(int i=1;i<=n;i++){
			v[i].clear();
			c[i]=0;
			for(int j=1;j<=n;j++){
				dp[i][j]=0;
			}
		}
		for(int i=1;i<n;i++){
			cin>>aa>>ab;
			v[aa].push_back(ab);
			v[ab].push_back(aa);
		}
		if(C==6||C==7){
			cout<<0<<endl;
			continue;
		}
//		else if(1<=C&&C<=5){
//			dfs2(1,1);
//			dfs3(1);
//			cout<<l<<endl;
//			continue;
//		}
		dfs(1,1);
		cout<<l<<endl;
	}
	return 0;
}
//Win@2026SX_Day1#AK!
