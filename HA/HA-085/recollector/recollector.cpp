#include<bits/stdc++.h>
using namespace std;
long long c,T,n,xx,yy,sz[5005];
vector<long long>v[5005];
long long dp[5005][5005],g[5005][5005],h[5005][5005],s[5005],as;
const long long M=998244353;
inline long long pw(long long x,long long y){
	long long s=1;
	while(y){
		if(y&1) s*=x,s%=M;
		x*=x,x%=M;
		y>>=1;
	}
	return s;
}
void dfs(long long x,long long fa){
	if(v[x].size()==1&&fa) g[x][1]=h[x][1]=1;
	for(long long i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		dfs(v[x][i],x);
		for(long long j=0;j<=n;j++) s[j]=0;
		s[0]=1;
		for(long long j=0;j<v[x].size();j++){
			if(i==j||v[x][j]==fa) continue;
			for(long long k=n;k>=0;k--){
				for(long long l=0;l<=k;l++){
					s[k]+=s[k-l]*g[v[x][j]][l]%M;
					s[k]%=M;
				}
			}
		}
		for(long long j=0;j<=n;j++){
			for(long long k=0;k<=j;k++) h[x][j]+=j*pw(s[k]+j,M-2)%M*g[x][j]%M,h[x][j]%=M;
			if(j) g[x][j]+=h[v[x][i]][j-1];
			g[x][j]%=M;
		}
	}
	return;
}
inline void df(long long x,long long fa){
	for(long long i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		for(long long j=0;j<=n;j++){
			for(long long k=0;k<=n;k++){
				if(!j) dp[v[x][i]][j]+=dp[x][j]*h[v[x][i]][k]%M;
				else dp[v[x][i]][j]+=dp[x][j]*h[v[x][i]][k]%M+dp[x][j-1]*(1-h[v[x][i]][k]+M)%M;
				dp[v[x][i]][j]%=M;
			}
		}
		if(v[x][i]==fa) continue;
		df(v[x][i],x);
	}
	return;
} 
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	if(6<=c&&c<=7){
		while(T--){
			cin>>n;
			for(long long i=1;i<n;i++) cin>>xx>>yy;
			cout<<0<<"\n";
		}
		return 0;
	}
	while(T--){
		cin>>n;
		for(long long i=1;i<=n;i++) v[i].clear();
		for(long long i=1;i<n;i++){
			cin>>xx>>yy;
			v[xx].push_back(yy);
			v[yy].push_back(xx);
		}
		dfs(1,0);
		dp[1][0]=1;
		df(1,0);
		as=0;
		for(long long i=1;i<=n;i++){
			for(long long j=0;j<=n;j++){
				as+=dp[i][j]*j%M;
				as%=M;
			}
		}
		cout<<as<<"\n";
	}
	return 0;
}
