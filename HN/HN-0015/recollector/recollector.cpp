//不知道怎么评价，拼尽全力无法战胜T1后时间炸了。
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,t,n,N;
int dep[1000005],dp[5005][5005],sum[5005][5005],SUM[5005][5005],val[5005],siz[1000005];
vector<int> v[1000005];
int quick_pow(int a,int b){
	if(!b) return 1ll;
	int sum=quick_pow(a,b>>1);
	(sum*=sum)%=mod;
	if(b&1) (sum*=a)%=mod;
	return sum;
}
int s=0;
vector<int> qx,qy,qz;
void help(int cur,int fa){
	dep[cur]=dep[fa]+1;
	for(int nxt:v[cur]) if(nxt!=fa) help(nxt,cur);
	return;
}
void pre(int cur,int fa){
	siz[cur]=1;
	if(v[cur].size()==1&&fa||!v[cur].size()){
		for(int i=0; i<=N; i++) dp[cur][i]=0;
		dp[cur][1]=1;
		return;
	}
	for(int i=0; i<=N; i++) dp[cur][i]=sum[cur][i]=SUM[cur][i]=0;
	for(int nxt:v[cur]) if(nxt!=fa)
		pre(nxt,cur),siz[cur]+=siz[nxt];
	for(int nxt:v[cur]) if(nxt!=fa) for(int i=0; i<=N; i++) sum[nxt][i]=0;
	int lst=0;sum[0][0]=1;
	for(int nxt:v[cur]) if(nxt!=fa){
		qx.clear(),qy.clear();
		for(int i=0; i<=N; i++){
			if(sum[lst][i]) qx.push_back(i);
			if(dp[nxt][i]) qy.push_back(i);
		}
		for(int x:qx) for(int y:qy) (sum[nxt][x+y]+=sum[lst][x]*dp[nxt][y])%=mod;
		lst=nxt;
	}
	lst=0,SUM[0][0]=1;
	for(int i=v[cur].size()-1; i>=0; i--){
		int nxt=v[cur][i];
		if(nxt!=fa){
			qx.clear(),qy.clear();
			for(int i=0; i<=N; i++){
				if(SUM[lst][i]) qx.push_back(i);
				if(dp[nxt][i]) qy.push_back(i);
			}
			for(int x:qx) for(int y:qy) (SUM[nxt][x+y]+=SUM[lst][x]*dp[nxt][y])%=mod;
			lst=nxt;
		}
	}
	for(int i=0; i<v[cur].size(); i++){
		if(v[cur][i]==fa) continue;
		int L=0,R=0;
		for(int j=i-1; j>=0; j--) if(v[cur][j]!=fa){L=v[cur][j];break;}
		for(int j=i+1; j<v[cur].size(); j++) if(v[cur][j]!=fa){R=v[cur][j];break;}
		qx.clear(),qy.clear(),qz.clear();
		int nxt=v[cur][i];
		for(int j=0; j<=N; j++){
			val[j]=0;
			if(sum[L][j]) qx.push_back(j);
			if(SUM[R][j]) qy.push_back(j);
			if(dp[nxt][j]) qz.push_back(j);
		}
		for(int x:qx) for(int y:qy) (val[x+y]+=sum[L][x]*SUM[R][y])%=mod;
		// if(cur==1&&v[cur][i]==3) cout<<"addd "<<dp[cur][1]<<'\n';;
		for(int x:qz) for(int j=0; j<=N; j++){
			(s+=dp[nxt][x]*val[j]%mod*j%mod*quick_pow(x+j,mod-2)%mod*siz[nxt]%mod)%=mod;
			(dp[cur][x+1]+=dp[nxt][x]*val[j]%mod*x%mod*quick_pow(x+j,mod-2)%mod)%=mod;
		// if(cur==1&&v[cur][i]==3){
		// 	cout<<"nwans="<<dp[nxt][x]*val[j]%mod*x%mod*quick_pow(x+j,mod-2)<<'\n';
		// 	cout<<"cur="<<cur<<",nxt="<<nxt<<",x="<<x<<",j="<<j<<",nxt&x="<<dp[nxt][x]<<",valj="<<val[j]<<'\n';
		// }
			// cout<<"nwans="<<dp[nxt][x]*val[j]%mod*x%mod*quick_pow(x+j,mod-2)%mod*siz[nxt]%mod<<'\n';
			// cout<<"cur="<<cur<<' '<<"nxt="<<nxt<<' '<<"x="<<x<<' '<<"j="<<j<<'\n';
		}
	}
	int valsum=0;
	for(int i=0; i<=N; i++) (valsum+=dp[cur][i])%=mod;
	for(int i=0; i<=N; i++) (dp[cur][i]=dp[cur][i]*quick_pow(valsum,mod-2)%mod);
	// for(int i=0; i<=N; i++) cout<<cur<<' '<<i<<' '<<dp[cur][i]<<'\n';
	return;
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		s=0;
		for(int i=1; i<=n; i++) v[i].clear();
		for(int i=1,x,y; i<n; i++) cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
		help(1,0);
		N=0;
		for(int i=1; i<=n; i++) N=max(N,dep[i]);
		for(int i=1; i<=n; i++) for(int j=0; j<=N+10; j++) dp[i][j]=sum[i][j]=SUM[i][j]=0;
		pre(1,0);
		// dfs(1,0);
		// DFS(1,0);
		cout<<s<<'\n';
	}
	return 0;
}