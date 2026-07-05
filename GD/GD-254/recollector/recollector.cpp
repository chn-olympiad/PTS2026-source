//期望 64pts
//recollector7 用了 0.5s 
#include<bits/stdc++.h>
#define int long long
#define rd read()
using namespace std;
inline int read(){
	int x=0,s=1,ch=getchar();
	while((ch<'0'||ch>'9')&&ch!='-')ch=getchar();
	if(ch=='-')s=-1,ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return s*x;
}
const int N=5005,mod=998244353;
int n,ans,dp[N][N],gl[N][N],gr[N][N];
int siz[N],h[N],g[N],sl[N],sr[N],inv[N];vector<int> v[N];
inline int md(int x){
	return x>=mod?x-mod:x;
}
inline int ksm(int x,int y=mod-2){
	int res=1;
	for(;y;y>>=1,(x*=x)%=mod)
		if(y&1)(res*=x)%=mod;
	return res;
}
inline bool cmp(int x,int y){
	return h[x]<h[y];
}
inline void dfs(int x,int f){
	sl[0]=sr[v[x].size()+1]=0;
	for(int i:v[x])if(i!=f)dfs(i,x);
	int sz=0,deg=v[x].size();gl[0][0]=1;
	if(!deg)return dp[x][1]=1,void();
	for(int i=1;i<=deg;++i){
		int t=v[x][i-1];if(t==f)continue;
		memset(gl[i],0,sz+h[t]+2<<3);
		for(int k=i-1;k<=sz;++k)
			for(int p=1;p<=h[t];++p)(gl[i][k+p]+=gl[i-1][k]*dp[t][p])%=mod;
		sz+=h[t],sl[i]=sz;
	}
	for(int i=1;i<=h[x];++i)gr[deg+1][i]=0;
	sz=0,gr[deg+1][0]=1;
	for(int i=deg;i>=1;--i){
		int t=v[x][i-1];if(t==f)continue;
		memset(gr[i],0,sz+h[t]+2<<3);
		for(int k=deg-i;k<=sz;++k)
			for(int p=1;p<=h[t];++p)(gr[i][k+p]+=gr[i+1][k]*dp[t][p])%=mod;
		sz+=h[t],sr[i]=sz;
	}
	for(int i=1;i<=v[x].size();++i){
		int t=v[x][i-1];if(t==f)continue;
		memset(g,0,sz-h[t]+2<<3);
		for(int a=i-1;a<=sl[i-1];++a)
			for(int b=deg-i;b<=sr[i+1];++b)(g[a+b]+=gl[i-1][a]*gr[i+1][b])%=mod;//换成 O(n \log n) 的是不是就可以了？ 我不会 NTT 啊 
		int sum=0;
		for(int k=deg-1;k<=sz-h[t];++k)
			for(int l=1;l<=h[t];++l){
				int E=g[k]*dp[t][l]%mod*l%mod*inv[k+l]%mod;
				dp[x][l+1]=md(dp[x][l+1]+E),sum=md(sum+E);
			}
		(ans+=sum*siz[t])%=mod;
	}
}
inline void d(int x,int f){
	vector<int> son;siz[x]=1,h[x]=1;
	for(int i:v[x])if(i!=f)
		d(i,x),son.push_back(i),h[x]=max(h[x],h[i]+1),siz[x]+=siz[i];
	sort(son.begin(),son.end(),cmp),v[x]=son;
}
inline void sol(){
	n=rd,ans=0;for(int i=1;i<=n;++i)v[i].clear();
	memset(dp,0,sizeof(dp));
	for(int i=1,x,y;i<n;++i)
		x=rd,y=rd,v[x].push_back(y),v[y].push_back(x);
	d(1,0),dfs(1,0),ans=-ans;for(int i=2;i<=n;++i)ans+=siz[i];
	cout<<(ans%mod+mod)%mod<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;++i)inv[i]=ksm(i);
	rd;int T=rd;while(T--)sol();
	return 0;
}
/*
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT NTT 
*/ 
