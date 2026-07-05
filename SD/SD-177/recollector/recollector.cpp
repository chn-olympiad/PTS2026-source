#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
#include<ctime>
using namespace std;
bool bg;
const long long mod=998244353;
long long qpow(long long a,long long b){
	long long ans=1;
	while(b){
		if(b&1){
			ans=ans*a%mod;
		}
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
int c,t;
int n;
vector<int> edge[5001];
int siz[5001];
int dep[5001];
int len[5001];
int sen[5001];
int ls[5001];
long long fac[5001];
long long inc[5001];
long long inv[5001];
//int f[5001];
bool bg2;
int dp[5001][5001];
bool ed2;
long long p[5001];
void dfs0(int rt,int fa){
	siz[rt]=1;
	sen[rt]=1e9+7;
	len[rt]=dep[rt]=dep[fa]+1;
	ls[rt]=0;
	int *pr=nullptr;
	for(auto &i:edge[rt]){
		if(i==fa){
			pr=&i;
			continue;
		}
//		f[i]=rt;
		dfs0(i,rt);
		if(len[i]>len[rt]){
			len[rt]=len[i];
			ls[rt]=i;
		}
		if(sen[i]<sen[rt]){
			sen[rt]=sen[i];
		}
		siz[rt]+=siz[i];
	}
//	for(auto i:edge[rt])cerr<<i<<' ';
//	cerr<<'\n';
	if(pr!=nullptr){
		edge[rt].erase((vector<int>::iterator)pr);
	}
//	for(auto i:edge[rt]){
//		cerr<<i<<' ';
//	} 
//	cerr<<'\n';
	if(sen[rt]>len[rt]){
		sen[rt]=len[rt];
	}
}
void dfs1(int rt,int fa){
//	cout<<rt<<'\t'<<fa<<'\n';
	if(!ls[rt]){
		dp[rt][len[rt]]=1;
		return;
	}
	int l=0,r=0;
	for(auto &i:edge[rt]){
		l+=sen[i]-dep[rt];
		r+=len[i]-dep[rt];
		memset(dp[i]+sen[i],0,(len[i]-sen[i]+1)*sizeof(int));
		dfs1(i,rt);
	}
//	cout<<rt<<"???"; 
	vector<vector<int>> pre;
	vector<vector<int>> suf;
	vector<pair<int,int>> prep;
	vector<pair<int,int>> sufp;
	pre.resize(edge[rt].size()+2,vector<int>(r+1,0));
	suf.resize(edge[rt].size()+2,vector<int>(r+1,0));
	prep.resize(edge[rt].size()+2);
	sufp.resize(edge[rt].size()+2);
	int nowl=0,nowr=0;
	pre[0][0]=1;
	for(int i=0;i<edge[rt].size();i++){
		int now=edge[rt][i];
		for(int j=sen[now];j<=len[now];j++){
			for(int k=nowl;k<=nowr;k++){
				(pre[i+1][j-dep[rt]+k]+=1ll*pre[i][k]*dp[now][j]%mod)%=mod;
			}
		}
		nowl+=sen[now]-dep[rt];
		nowr+=len[now]-dep[rt];
		prep[i+1]={nowl,nowr};
	}
	nowl=nowr=0;
	suf[edge[rt].size()+1][0]=1;
	for(int i=edge[rt].size()-1;i!=-1;i--){
		int now=edge[rt][i];
		for(int j=sen[now];j<=len[now];j++){
			for(int k=nowl;k<=nowr;k++){
				(suf[i+1][j-dep[rt]+k]+=1ll*suf[i+2][k]*dp[now][j]%mod)%=mod;
			}
		}
		nowl+=sen[now]-dep[rt];
		nowr+=len[now]-dep[rt];
		sufp[i+1]={nowl,nowr};
	}
	for(int i=edge[rt].size()-1;i!=-1;i--){
		int id=edge[rt][i];
		vector<int> f;
		f.resize(r+1,0);
		for(int j=prep[i].first;j<=prep[i].second;j++){
			for(int k=sufp[i+2].first;k<=sufp[i+2].second;k++){
				(f[j+k]+=1ll*pre[i][j]*suf[i+2][k]%mod)%=mod;
//				cout<<"\n==========";
//				cout<<j-dep[rt]<<'\t'<<k<<'\t'<<lf[k]<<'\t'<<dp[i][j]<<'\n';
			}
		}
		int ll=prep[i].first+sufp[i+2].first,rr=prep[i].second+sufp[i+2].second;
//		cout<<nowl<<'\t'<<nowr<<'\n';
//		for(int i=nowl;i<=nowr;i++){
//			cout<<f[i]<<' ';
//		}
//		cout<<"OK\n";
		for(int j=sen[id];j<=len[id];j++){
			long long cnt=0;
			for(int i=ll;i<=rr;i++){
//				cout<<f[i]<<'/'<<j-dep[rt]+i<<'|';
				cnt+=f[i]*inv[j-dep[rt]+i]%mod;
				cnt%=mod;
			}
			p[id]+=cnt*dp[id][j]%mod*(j-dep[rt])%mod;
			dp[rt][j]+=cnt*dp[id][j]%mod*(j-dep[rt])%mod;
//			cout<<"\n```````"<<rt<<'\t'<<id<<'\t'<<j<<'\t'<<cnt<<'\t'<<dp[id][j]<<'\n';
			p[id]%=mod;
			dp[rt][j]%=mod;
		}
	}
//	for(auto &i:edge[rt]){
//		int ll=nowl-sen[i]+dep[rt]-1;
//		int rr=nowr-len[i]+dep[rt]-1;
//		for(int k=ll;k<=rr;k++){
//			f[k]=0;
//		}
//		for(int j=sen[i];j<=len[i];j++){
//			long long inv=qpow(dp[i][j],mod-2);
//			for(int k=ll;k<=rr;k++){
//				if((j-sen[i]+1)&1)(f[k]+=inv*lf[k+j-dep[rt]+1]%mod)%=mod;
//				else (f[k]+=(mod-inv*lf[k+j-dep[rt]+1]%mod)%mod)%=mod;
//			}
//		}
//	}
}
bool ed;
int main(){
//	int tt=clock();
//	cout<<(abs(&bg-&ed)>>20)<<'\n';
//	cout<<(abs(&bg2-&ed2)>>20)<<'\n';
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fac[0]=1;
	for(int i=1;i<=5000;i++)fac[i]=fac[i-1]*i%mod;
	inc[5000]=qpow(fac[5000],mod-2);
	for(int i=5000;i>=1;i--)inc[i-1]=inc[i]*i%mod;
	for(int i=1;i<=5000;i++)inv[i]=fac[i-1]*inc[i]%mod;
//	for(int i=1;i<=5000;i++){
//		cout<<i<<' '<<inv[i]<<' '<<i*inv[i]%mod<<'\n';
//	}
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		dfs0(1,0);
		memset(dp[1]+sen[1],0,(len[1]-sen[1]+1)*sizeof(int));
		dfs1(1,0);
		long long ans=0;
		for(int i=2;i<=n;i++){
//			cout<<(1+mod-p[i])%mod<<'\t'<<i<<'\n';
			ans+=(1+mod-p[i])%mod*siz[i]%mod;
			ans%=mod;
			p[i]=0;
		}
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			ls[i]=0;
			vector<int>().swap(edge[i]);
		}
	}
//	cerr<<clock()-tt;
	return 0;
}
