#include <iostream>
#include <cstdio>
#include <vector>
using namespace std;
const long long p=998244353;
int n,c,t,d[5001],mxd[5001],sz[5001];
long long dp[5001],s1[5002][5001],s2[5002][5001],l[5001][5001],ph[5001],s[5001],ans;
vector<int>v[5001];
long long qp(long long x,long long y){
	if(y==1)return x;
	long long tmp=qp(x,y>>1);
	tmp*=tmp;
	tmp%=p;
	if(y&1){
		tmp*=x;
		tmp%=p;
	}
	return tmp;
}
void dfs1(int x,int y){
	d[x]=d[y]+1;
	mxd[x]=d[x];
	if(x!=1&&v[x].size()==1){
		l[x][1]=1;
		sz[x]=1;
		return ;
	}
	for(int i=0;i<(int)v[x].size();i++){
		if(v[x][i]!=y){
			dfs1(v[x][i],x);
			mxd[x]=max(mxd[v[x][i]],mxd[x]);
			sz[x]+=sz[v[x][i]];
		}
	}
	sz[x]++;
	int mx=sz[x]-1,cnt=0,cnt2;
	for(int i=0;i<=(int)v[x].size()+1;i++){
		for(int j=0;j<=mx;j++){
			s1[i][j]=0;
			s2[i][j]=0;
		}
	}
	s1[0][0]=1;
	for(int i=0;i<(int)v[x].size();i++){
		if(v[x][i]!=y){
			cnt++;
			for(int j=1;j<=mxd[v[x][i]]-d[v[x][i]]+1;j++){
				if(!l[v[x][i]][j])continue;
				for(int k=cnt-1;k<=mx-j;k++){
					s1[cnt][k+j]+=s1[cnt-1][k]*l[v[x][i]][j];
					s1[cnt][k+j]%=p;
				}
			}
		}
	}
	cnt2=cnt+1;
	s2[cnt2][0]=1;
	for(int i=(int)v[x].size()-1;i>=0;i--){
		if(v[x][i]!=y){
			cnt2--;
			for(int j=1;j<=mxd[v[x][i]]-d[v[x][i]]+1;j++){
				if(!l[v[x][i]][j])continue;
				for(int k=cnt-cnt2;k<=mx-j;k++){
					s2[cnt2][k+j]+=s2[cnt2+1][k]*l[v[x][i]][j];
					s2[cnt2][k+j]%=p;
				}
			}
		}
	}
	cnt=0;
	for(int i=0;i<(int)v[x].size();i++){
		if(v[x][i]!=y){
			cnt++;
			for(int j=0;j<=mx;j++){
				s[j]=0;
			}
			for(int j=0;j<=mx;j++){
				if(!s1[cnt-1][j])continue;
				for(int k=0;k<=mx-j;k++){
					s[j+k]+=s1[cnt-1][j]*s2[cnt+1][k];
					s[j+k]%=p;
				}
			}
			for(int j=1;j<=mxd[v[x][i]]-d[v[x][i]]+1;j++){
				if(!l[v[x][i]][j])continue;
				for(int k=0;k<=mx-j;k++){
					if(!s[k])continue;
					long long tmp=((j*qp(j+k,p-2))%p)*((l[v[x][i]][j]*s[k])%p);
					ph[v[x][i]]+=tmp;
					ph[v[x][i]]%=p;
					l[x][j+1]+=tmp;
					l[x][j+1]%=p;
				}
			}
		}
	}
}
void dfs2(int x,int y){
	ans+=dp[x];
	ans%=p;
	for(int i=0;i<(int)v[x].size();i++){
		if(v[x][i]!=y){
			dp[v[x][i]]=dp[x]+1-ph[v[x][i]];
			dp[v[x][i]]%=p;
			dp[v[x][i]]+=p;
			dp[v[x][i]]%=p;
			dfs2(v[x][i],x);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		for(int i=0;i<=n;i++){
			v[i].clear();
			for(int j=1;j<=mxd[i]-d[i]+1;j++)l[i][j]=0;
			for(int j=0;j<=n;j++){
				s1[i][j]=0;
				s2[i][j]=0;
			}
			mxd[i]=0;
			d[i]=0;
			ph[i]=0;
			dp[i]=0;
			sz[i]=0;
		}
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x);
		}
		ans=0;
		dfs1(1,0);
		dfs2(1,0); 
		printf("%lld\n",ans);
	}
	return 0;
}
