#include<bits/stdc++.h>
using namespace std;
#define N 100005
#define ll long long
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
int cid;
struct node{
	int next,to;
}edge[N*2];
int head[N],cnt=0;
void addedge(int u,int v){
	cnt++;
	edge[cnt]={head[u],v};
	head[u]=cnt;
}
int dep[N],f[N][20],du[N];
void dfs(int u,int fa){
	dep[u]=dep[fa]+1,f[u][0]=fa;
	for(int i=head[u];i;i=edge[i].next){
		int v=edge[i].to;
		if(v==fa)continue;
		dfs(v,u);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=18;i>=0;i--)
		if(dep[f[u][i]]>=dep[v])
			u=f[u][i];
	if(u==v)return u;
	for(int i=18;i>=0;i--)
		if(f[u][i]!=f[v][i])
			u=f[u][i],v=f[v][i];
	return f[u][0];
}
struct pnode{
	int id,k;
	string s;
}a[N];
bool cmp(pnode a,pnode b){
	return a.s<b.s;
}
void dfs1(int u,int fa){
	a[u].id=u;
	vector<string>ls;
	int tot=0;
	for(int i=head[u];i;i=edge[i].next){
		int v=edge[i].to;
		if(v==fa)continue;
		dfs1(v,u);
		tot++;
		ls.push_back(a[v].s);
	}
	if(tot==0)a[u].s="b";
	else{
		sort(ls.begin(),ls.end());
		a[u].s="a";
		for(auto ss:ls)
			a[u].s+=ss;
		a[u].s+='c';
	}
}
vector<int>ls1,ls2;
int n;
bool vis[N];
void get(int s,int t,int ok){
	int k=lca(s,t);
	while(s!=k){
		if(ok==1)ls1.push_back(s);
		else vis[s]=1;
		s=f[s][0];
	}
	while(t!=k){
		if(ok==1)ls1.push_back(t);
		else vis[t]=1;
		t=f[t][0];
	}
	if(ok==1)ls1.push_back(k);
	else vis[k]=1;
}
void pu(int s,int t){
	int k=lca(s,t);
	while(s!=k){
		ls2.push_back(s);
		s=f[s][0];
	}
	while(t!=k){
		ls2.push_back(t);
		t=f[t][0];
	}
	ls2.push_back(k);
}
void clean(int s,int t){
	int k=lca(s,t);
	while(s!=k)
		vis[s]=0,s=f[s][0];
	while(t!=k)
		vis[t]=0,t=f[t][0];
	vis[k]=0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cid=read(),n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		du[u]++,du[v]++;
		addedge(u,v),addedge(v,u);
	}
	dfs(1,0);
	for(int j=1;j<=18;j++)
		for(int i=1;i<=n;i++)
			f[i][j]=f[f[i][j-1]][j-1];
	int q=read();
	if(cid==1){
		int rt;
		for(int i=1;i<=n;i++)
			if(du[i]==n-1){
				rt=i;
				break;
			}
		while(q--){
			ls1.clear(),ls2.clear();
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(ox==1)get(s,t,1);
			else ls1.push_back(s);
			if(oy==1)pu(s,t);
			else ls2.push_back(t);
			ll ans=0;
			for(auto u:ls1)
				for(auto v:ls2){
					int k=lca(u,v);
					if(dep[u]+dep[v]-2*dep[k]+1<=r)ans++;
				}
			printf("%lld\n",ans);
		}
		return 0;
	}
	if(cid==2){
		while(q--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if((ox&oy)==1){
				int k=lca(s,t),len=dep[s]+dep[t]-2*dep[k];
				printf("%d\n",len+1);
				continue;
			}
			if((ox|oy)==0){
				if(s==t)printf("1\n");
				else printf("0\n");
				continue;
			}
			printf("1\n");
		}
		return 0;
	}
	while(q--){
		ls1.clear(),ls2.clear();
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(ox==1)get(s,t,1);
		else ls1.push_back(s);
		if(oy==1)get(s,t,2);
		else vis[t]=1;
		ll ans=0;
		for(auto rt:ls1){
			dfs1(rt,0);
			sort(a+1,a+1+n,cmp);
			for(int i=1;i<=n;i++)
				if(a[i].s==a[i-1].s)
					a[i].k=a[i-1].k;
				else a[i].k=i;
			for(int i=1;i<=n;i++){
				if(a[i].k>r)break;
				if(vis[a[i].id])
					ans++;
			}
		}
		printf("%lld\n",ans);
		if(oy==1)clean(s,t);
		else vis[t]=0;
	}
	return 0;
}
