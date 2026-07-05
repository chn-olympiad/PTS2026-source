#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long qp(long long x,long long y){
	long long ans=1;
	while(y){
		if(y%2==1){
			ans=ans*x%mod;
			
		}
		y/=2;
		x=x*x%mod;
	}
	return ans;
}
long long C,T,n;
vector<int> q[7][6000];
long long dp[6000],b[6000],ans;
double tdp[6000],tb[6000],tans;
void dfs(long long rt,long long fa){
	if(q[T][rt].size()==1){
		dp[rt]=1;
		b[rt]=1;
		tdp[rt]=1;
		tb[rt]=1;
		return;
	}
	long long sum1=0,sum2=0;
	double tsum1=0,tsum2=0;
	b[rt]=0;
	tb[rt]=0;
	for(int i=0;i<(int)q[T][rt].size();i++){
		if(q[T][rt][i]!=fa){
			dfs(q[T][rt][i],rt);
			sum1=(sum1+dp[q[T][rt][i]]*dp[q[T][rt][i]])%mod;
			sum2=(sum2+dp[q[T][rt][i]])%mod;
			b[rt]=b[rt]+b[q[T][rt][i]];
			tsum1=tsum1+tdp[q[T][rt][i]]*tdp[q[T][rt][i]];
			tsum2=tsum2+tdp[q[T][rt][i]];
			tb[rt]=tb[rt]+tb[q[T][rt][i]];
		}
	}
	long long fm=qp(sum2,mod-2);
	double tfm=1.0/tsum2;
	dp[rt]=(sum1*fm+1)%mod;
	tdp[rt]=tsum1*tfm+1;
	for(int i=0;i<(int)q[T][rt].size();i++){
		if(q[T][rt][i]!=fa){
			ans=(ans+(dp[q[T][rt][i]]*fm)*(b[rt]-b[q[T][rt][i]])%mod)%mod;
			tans=tans+tdp[q[T][rt][i]]*tfm*(tb[rt]-tb[q[T][rt][i]]);
		}
	}
	b[rt]++;
	tb[rt]++;
	//cout<<rt<<" "<<tdp[rt]<<" "<<tb[rt]<<" "<<tans<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			long long u,v;
			scanf("%lld%lld",&u,&v);
			q[T][u].push_back(v);
			q[T][v].push_back(u);
		}
		ans=0;
		tans=0;
		dfs(1,1);
		cout<<ans<<endl;
	}
	return 0;
}
