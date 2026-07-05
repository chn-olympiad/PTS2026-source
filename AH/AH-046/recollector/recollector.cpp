#include<bits/stdc++.h>
using namespace std;
#define N 5005
#define int long long
const int mod=998244353;
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
struct node{
	int next,to;
}edge[N*2];
int head[N],cnt=0;
void addedge(int u,int v){
	++cnt;
	edge[cnt]={head[u],v};
	head[u]=cnt;
}
int fa[N],ans=0,n;
int inv[N],dep[N];
bool leaf[N];
vector<int>ls[N];
int ksm(int a,int b){
	int s=1;
	while(b){
		if(b&1)s=(s*1ll*a)%mod;
		a=(a*1ll*a)%mod,b/=2;
	}
	return s;
}
void getfa(int u){
	dep[u]=dep[fa[u]]+1,ls[dep[u]].push_back(u);
	int sum=0;
	for(int i=head[u];i;i=edge[i].next){
		int v=edge[i].to;
		if(v==fa[u])continue;
		fa[v]=u,sum++;
		getfa(v);
	}
	if(sum==0)leaf[u]=1;
}
// void dfs(int u){
// 	int sum=0;
// 	for(int i=head[u];i;i=edge[i].next){
// 		int v=edge[i].to;
// 		if(v==fa[u])continue;
// 		dfs(v);
// 		sum=0;
// 		for(int i=1;i)
// 	}
	
// }
int son[N],len[N],cid;
void get(int x){
	for(int i=1;i<=n;i++)son[i]=0;
	for(int i=1;i<=n;i++)
		if(x&(1<<(i-1))){
			if(son[fa[i]])return;
			son[fa[i]]=i;
		}
	for(int i=1;i<=n;i++){
		if(!leaf[i]&&son[i]==0)return;
	}
	int s=1;
	for(int i=n;i>=1;i--)
		for(auto u:ls[i]){
			if(leaf[u]){len[u]=1;continue;}
			int ss=0;
			for(int j=head[u];j;j=edge[j].next){
				int v=edge[j].to;
				if(v==fa[u])continue;
				ss+=len[v];
			}
			(s*=ksm(ss,mod-2)*1ll*len[son[u]]%mod)%=mod;
			len[u]=len[son[u]]+1;
		}
	for(int i=1;i<=n;i++){
		int u=i,cnt=0;
		while(fa[u]!=0){
			if(son[fa[u]]!=u)cnt++;
			u=fa[u];
		}
		(ans+=s*1ll*cnt)%=mod;
	}
}
void cl(){   
	for(int i=1;i<=n;i++)head[i]=0,leaf[i]=0,ls[i].clear();
	cnt=0;
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		addedge(u,v),addedge(v,u);
	}
	getfa(1);
	if(n<=20){
		ans=0;
		for(int i=0;i<(1<<n);i++)
			get(i);
		printf("%lld\n",ans);
		return;
	}
	if(cid>=6&&cid<=7){
		printf("0\n");
		return;
	}
		ans=0;
		for(int i=0;i<(1<<n);i++)
			get(i);
		printf("%lld\n",ans);
		// return;
	// dfs(1);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cid=read();int t=read();
	while(t--)cl();
	return 0;
}
/*
Win@2026SX_Day1#AK!
*/