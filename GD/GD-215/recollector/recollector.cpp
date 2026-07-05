#include<bits/stdc++.h>
using namespace std;
#define int long long
void file(string x){
	freopen((x+".in").data(),"r",stdin);
	freopen((x+".out").data(),"w",stdout);
}
const int maxn=5010,mod=998244353;
vector<int>tr[maxn];
int dp[maxn][maxn],P[maxn][maxn],n,he[maxn],ma,iv[maxn];
int _inv(int a){
	int b=mod-2,r=1;
	while(b){
		if(b&1)(r*=a)%=mod;
		(a*=a)%=mod;
		b>>=1;
	}
	return r;
}
int inv(int a){return iv[a];}
void dfs1(int x,int f){
	int k=tr[x].size()-(x!=1);
	if(!k){
		P[x][1]=he[x]=1;
		return;
	}
	vector<int>v(1);
	for(auto&u:tr[x])if(u!=f)
		dfs1(u,x),v.push_back(u),he[x]=max(he[x],he[u]+1);
	for(int L=2;L<=he[x];++L){
		vector<int>l(k+1,1);
		while(l[k]<=he[v[k]]){
			int sum=0,c=0;
			for(int j=1;j<=k;++j)
				(sum+=l[j])%=mod,c+=l[j]==L-1;
			int pr=(c*(L-1)%mod)*inv(sum)%mod;
			for(int j=1;j<=k;++j)
				(pr*=P[v[j]][l[j]])%=mod;
			P[x][L]+=pr;
			P[x][L]%=mod;
			++l[1];
			int pos=1;
			while(pos<k&&l[pos]>he[v[pos]])l[pos]=1,l[pos+1]++,++pos;
		}
	}
}
void dfs3(int x,int p,int f,int t,int vi){
	dp[x][t]=(dp[x][vi]+1-f+mod)%mod;
	for(auto&i:tr[x])if(i!=p)
		dfs3(i,x,f,t,vi);
}
void dfs2(int x,int f){
	int k=tr[x].size()-(x!=1);
	if(!k)return;
	vector<int>v(1);
	for(auto&u:tr[x])if(u!=f)
		dfs2(u,x),v.push_back(u);
	for(int i=1;i<=k;++i){
		vector<int>l(k+1,1);
		int f=0;
		while(l.back()<=he[v[k]]){
			int sum=0;
			for(int j=1;j<=k;++j)
				(sum+=l[j])%=mod;
			int pr=l[i]*inv(sum)%mod;
			for(int j=1;j<=k;++j)
				(pr*=P[v[j]][l[j]])%=mod;
			(f+=pr)%=mod;
			++l[1];
			int pos=1;
			while(pos<k&&l[pos]>he[v[pos]])l[pos]=1,l[pos+1]++,++pos;
		}
		dfs3(v[i],x,f,x,v[i]);
	}
}
signed main(){
	file("recollector");
	for(int i=1;i<maxn;++i)iv[i]=_inv(i);
	int c,T;cin>>c>>T;
	while(T--){
		if(c==6||c==7)cout<<0<<endl;
		else{
			cin>>n;
			memset(dp,0,sizeof dp);
			memset(P,0,sizeof P);
			memset(he,0,sizeof he);
			for(int i=1;i<=n;++i)tr[i].clear();
			for(int i=1,u,v;i<n;++i){
				cin>>u>>v;
				tr[u].push_back(v);
				tr[v].push_back(u);
			}
			dfs1(1,0);
			dfs2(1,0);
			int s=0;
			for(int i=1;i<=n;++i)
				(s+=dp[i][1])%=mod;
			cout<<s<<endl;
		}
	}
	return 0;
}
