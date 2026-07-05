#include<bits/stdc++.h>
using namespace std;
const long long p=998244353;
vector<long long> e[5145];
long long gl_light[5145];
long long expect[5145];
long long length[5145];
long long sum[5145];
long long maxn[5145];
long long ans;
long long c,t;
long long n;
long long u,v;
long long Ksm(long long x,long long y,long long p){
	long long anss=1;
	long long ret=x;
	while(y){
		if(y&true){
			anss*=ret;
			anss%=p;
		}
		ret*=ret;
		ret%=p;
		y>>=true;
	}
	return anss%p;
}
void Dfs(long long u,long long fa){
	length[u]=1;
	if(e[u].size()==true and u!=1){
		return;
	}
	for(auto ed:e[u]){
		long long v=ed;
		if(v==fa){
			continue;
		}
		Dfs(v,u);
		sum[u]+=length[v];
		maxn[u]=max(maxn[u],length[v]);
	}
	length[u]+=maxn[u];
}
void Dfs_Gl(long long u,long long fa){
	if(e[u].size()==true and u!=1){
		return;
	}
	for(auto ed:e[u]){
		long long v=ed;
		if(v==fa){
			continue;
		}
		gl_light[v]=((sum[u]-length[v])*Ksm(sum[u],p-2,p))%p;

		gl_light[v]%=p;
		Dfs_Gl(v,u);
	}
}
void Dfs_Expect(long long u,long long fa){
	if(e[u].size()==true and u!=1){
		return;
	}
	for(auto ed:e[u]){
		long long v=ed;
		if(v==fa){
			continue;
		}
		expect[v]=gl_light[v];
		expect[v]+=expect[u];
		expect[v]%=p;
		ans+=expect[v];
		ans%=p;
		Dfs_Expect(v,u);
	}
}
void Dfs_Bl(long long u,long long fa){
//	cout<<u<<" "<<sum[u]<<" "<<length[u]<<" "<<gl_light[u]<<" "<<expect[u]<<endl;
	if(e[u].size()==true and u!=1){
		return;
	}
	for(auto ed:e[u]){
		long long v=ed;
		if(v==fa){
			continue;
		}
		Dfs_Bl(v,u);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1;i<n;i++){
			scanf("%lld%lld",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		Dfs(1,0);
		Dfs_Gl(1,0);
		Dfs_Expect(1,0);
//		Dfs_Bl(1,0);
		printf("%lld\n",ans);
		for(int i=1;i<=n;i++){
			e[i].clear();
			gl_light[i]=0;
			length[i]=0;
			expect[i]=0;
			maxn[i]=0;
			sum[i]=0;
			ans=0;
		}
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
665496238
99824441
*/
