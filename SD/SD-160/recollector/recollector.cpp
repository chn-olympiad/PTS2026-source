#include<bits/stdc++.h>
using namespace std;
const int N=5005,p=998244353;
int c,T,n,inv[N],sz[N];
vector<int>edges[N];
long long f[N],f2[N];
long long qpow(long long x,long long y){
	long long res=1;
	while(y){
		if(y&1)res=res*x%p;
		x=x*x%p;
		y>>=1;
	}
	return res;
}
inline void dfs(int x,int fa){
	sz[x]=1;
	long long sum=0;
	for(int i=0;i<edges[x].size();i++){
		int y=edges[x][i];
		if(y==fa)continue;
		dfs(y,x);
		sz[x]+=sz[y];
		f[y]=0;
		sum=(f2[y]+sum)%p;
	}
	for(int i=0;i<edges[x].size();i++){
		int y=edges[x][i];
		if(y==fa)continue;
		if(edges[x].size()-(x!=1)-1==0)f[y]=1;
		else f[y]=(f[y]+1ll*(sum-f2[y]+p)%p*qpow(sum*(edges[x].size()-(x!=1)-1),p-2)%p)%p;
		f2[x]=(1-f[y]+p)%p*f2[y]%p;
	}
	f2[x]++;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	for(int i=1;i<=5000;i++)inv[i]=qpow(i,p-2);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			edges[i].clear();
			f[i]=f2[i]=0;
		}
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			edges[x].push_back(y);
			edges[y].push_back(x);
		}
		dfs(1,-1);
		long long ans=0;
//		for(int i=2;i<=n;i++){
//			printf("%lld ",f[i]);
//		}
//		printf("\n");
		for(int i=2;i<=n;i++)
			ans=(ans+f[i]*sz[i]%p)%p;
		printf("%lld\n",ans);
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
