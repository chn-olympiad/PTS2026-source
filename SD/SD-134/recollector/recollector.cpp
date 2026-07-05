/*
不知道有啥好写的了
发现自己还没上过迷惑行为大赏
不知道有没有人会看到 
跟去年还在一个机房
今年才知道只有沙东要交钱 强烈谴责
一开始外面咋还起火了 但是好像没啥事
省选真是巨大的草台班子

回来补几句
今年NOIP出题质量实在强差人意
随机区分了一些很强的选手没有接近队线从而不来省选 
希望他们在离开OI赛道后也能有所收获
另外我还是想知道NOIP这套题真有人认真审过吗
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
#include<bits\stdc++.h>
*/
#include<bits/stdc++.h>
using namespace std;
int c,t,n,u,v;
long long l[5005],sz[5005],ans;
const int mod=998244353;
vector<int>G[5005];
long long Pow(long long x,int p){
	if(!p)	return 1;
	long long a=Pow(x,p/2);
	if(p&1)	return a*a%mod*x%mod;
	return a*a%mod;
}
void dfs(int x,int fa){
	sz[x]=l[x]=1;
	long long k=0;
	for(int i:G[x]){
		if(i!=fa){
			dfs(i,x);
			sz[x]+=sz[i];
			k=(k+l[i])%mod;
		}
	}
	for(int i:G[x]){
		if(i!=fa){
			ans+=(k-l[i]+mod)*Pow(k,mod-2)%mod*sz[i]%mod;
			l[x]+=l[i]*l[i]%mod*Pow(k,mod-2)%mod;
		}
	}
	ans%=mod;
	l[x]%=mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		for(int i=1;i<=n;i++)	G[i].clear();
		ans=0;
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
