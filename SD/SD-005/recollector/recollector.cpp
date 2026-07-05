#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
using namespace std;
constexpr int MOD=998244353;
int tc,t,n,sr1,sr2,fn[5010],f[5010][5010],ff1[5010][5010],ff2[5010][5010],fdp1[5010],fdp2[5010],fdp,ff[5010],sz[5010],dp[5010],d;
vector<int> b[5010];
int fpow(int x,int y){
	long long d=1,f=x;
	while(y){
		if(y&1)
			d=d*f%MOD;
		f=f*f%MOD;
		y>>=1;
	}
	return d;
}
bool cmp(int x,int y){
	return dp[x]<dp[y];
}
void qj(int k,int fa){
	sz[k]=1;
	dp[k]=0;
	for(auto &i:b[k]){
		if(i==fa){
			if(i!=b[k][0])
				swap(i,b[k][0]);
			continue;
		}
		qj(i,k);
		sz[k]+=sz[i];
		dp[k]=max(dp[k],dp[i]);
	}
	dp[k]++;
	if(b[k].size()>1)
		sort(b[k].begin()+1,b[k].end(),cmp);
	else{
		f[k][1]=1;
		return;
	}
	fdp1[0]=0;
	ff1[0][0]=1;
	for(int i=1;i<b[k].size();i++){
		fdp1[i]=fdp1[i-1]+dp[b[k][i]];
		memset(ff1[i],0,fdp1[i]*4+4);
		for(int j2=1;j2<=dp[b[k][i]];j2++){
			if(!f[b[k][i]][j2])
				continue;
			for(int j1=0;j1<=fdp1[i-1];j1++)
				ff1[i][j1+j2]=(ff1[i][j1+j2]+1ll*ff1[i-1][j1]*f[b[k][i]][j2])%MOD;
		}
	}
	fdp2[b[k].size()]=0;
	ff2[b[k].size()][0]=1;
	for(int i=b[k].size()-1;i>0;i--){
		fdp2[i]=fdp2[i+1]+dp[b[k][i]];
		memset(ff2[i],0,fdp2[i]*4+4);
		for(int j2=1;j2<=dp[b[k][i]];j2++){
			if(!f[b[k][i]][j2])
				continue;
			for(int j1=0;j1<=fdp2[i+1];j1++)
				ff2[i][j1+j2]=(ff2[i][j1+j2]+1ll*ff2[i+1][j1]*f[b[k][i]][j2])%MOD;
		}
	}
	memset(f[k],0,dp[k]*4+4);
	for(int i=1;i<b[k].size();i++){
		fdp=fdp1[i-1]+fdp2[i+1];
		memset(ff,0,fdp*4+4);
		for(int j2=0;j2<=fdp2[i+1];j2++){
			if(!ff2[i+1][j2])
				continue;
			for(int j1=0;j1<=fdp1[i-1];j1++)
				ff[j1+j2]=(ff[j1+j2]+1ll*ff1[i-1][j1]*ff2[i+1][j2])%MOD;
		}
		for(int j1=1;j1<=dp[b[k][i]];j1++){
			if(!f[b[k][i]][j1])
				continue;
			for(int j2=0;j2<=fdp;j2++){
				int fz=1ll*f[b[k][i]][j1]*ff[j2]%MOD*j1%MOD*fn[j1+j2]%MOD;
				f[k][j1+1]=(f[k][j1+1]+fz)%MOD;
				d=(d+1ll*fz*(sz[k]-sz[b[k][i]]-1))%MOD;
			}
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>tc>>t;
	for(int i=1;i<=5000;i++)
		fn[i]=fpow(i,MOD-2);
	while(t--){
		for(int i=1;i<=n;i++)
			b[i].clear();
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>sr1>>sr2;
			b[sr1].push_back(sr2);
			b[sr2].push_back(sr1);
		}
		b[1].push_back(0);
		d=0;
		qj(1,0);
		cout<<d<<'\n';
	}
	return 0;
}
