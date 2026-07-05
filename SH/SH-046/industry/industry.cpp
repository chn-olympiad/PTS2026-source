#include<bits/stdc++.h>
using namespace std;
#define N 100004
#define ll long long
int tid;
int n,m;
vector<int> v[N];
int deg[N];
int fa[N],dep[N],siz[N],son[N],top[N],dfn[N],cnt;
void dfs1(int p,int f){
	fa[p]=f,dep[p]=dep[f]+1,siz[p]=1;
	for(int i:v[p])if(i!=f){
		dfs1(i,p),siz[p]+=siz[i];
		if(!son[p]||siz[i]>siz[son[p]])son[p]=i;
	}
}
void dfs2(int p,int t){
	top[p]=t,dfn[p]=++cnt;
	if(!son[p])return;
	dfs2(son[p],t);
	for(int i:v[p])if(i!=fa[p]&&i!=son[p])dfs2(i,i);
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		x=fa[top[x]];
	}
	if(dep[x]<dep[y])return x;
	return y;
}
namespace task1{
	int c;
	vector<int> x,y;
	int rnk(int a,int b){
		if(a==b)return 1;
		if(a==c||b==c)return 2;
		return 3;
	}
	void main(){
		for(int i=1;i<=n;++i)if(deg[i]==n-1){c=i;break;}
		while(m--){
			static int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0||s==t)x=vector<int>({s});
			else if(s==c||t==c)x=vector<int>({s,t});
			else x=vector<int>({c,s,t});
			if(oy==0||s==t)y=vector<int>({t});
			else if(s==c||t==c)y=vector<int>({s,t});
			else y=vector<int>({c,s,t});
			int ans=0;
			for(int i:x)for(int j:y)if(rnk(i,j)<=r)++ans;
			printf("%d\n",ans);
		}
	}
}
namespace task2{
	void main(){
		while(m--){
			static int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0)printf("%d\n",s==t?1:0);
			else if(ox==1&&oy==1)printf("%d\n",dep[s]+dep[t]-(dep[lca(s,t)]<<1)+1);
			else printf("%d\n",1);
		}
	}
}
namespace task00small{
	int fa[N],len[N];ll id[N];
	vector<int> pt[N];
	vector<ll> sid[N];
	void dfs(int p,int f){
		fa[p]=f,len[p]=1;
		for(int i:v[p])if(i!=f)dfs(i,p),len[p]=max(len[p],len[i]+1);
	}
	int cmp(int a,int b){
		// a<b: -1, a=b: 0, a>b: 1
		int A=sid[a].size(),B=sid[b].size();
		for(int i=0;i<min(A,B);++i){
			if(sid[a][i]<sid[b][i])return -1;
			if(sid[a][i]>sid[b][i])return 1;
		}
		if(A==B)return 0;
		return A<B?-1:1;
	}
	inline bool cmppt(int a,int b){return cmp(a,b)==1;}
	void main(){
		while(m--){
			static int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			dfs(s,0);
			for(int i=1;i<=len[s];++i)pt[i].clear();
			for(int i=1;i<=n;++i)pt[len[i]].push_back(i);
			for(int i:pt[1])id[i]=1;
			for(int i=2;i<=len[s];++i){
				for(int j:pt[i]){
					sid[j].clear();
					for(int k:v[j])if(k!=fa[j])
						sid[j].push_back(len[k]*0x66ccffll-id[k]);
					sort(sid[j].begin(),sid[j].end(),greater<ll>());
				}
				sort(pt[i].begin(),pt[i].end(),cmppt);
				int cnt=0;
				for(int j=0,y;j<pt[i].size();++j){
					if(j){
						y=cmp(pt[i][j-1],pt[i][j]); 
						// assert(y!=-1); // ************************
						if(y==1)cnt=j;
					}
					id[pt[i][j]]=cnt+1;
				}
			}
			//for(int i=1;i<=n;++i)cerr<<"Node "<<i<<": len="<<len[i]<<" id="<<id[i]<<endl;
			
			int ans=0;
			for(int i=len[s];i>len[t];--i)ans+=pt[i].size();
			ans+=id[t];
			printf("%d\n",ans<=r?1:0);
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&tid);
	scanf("%d",&n);
	for(int i=1,a,b;i<n;++i){
		scanf("%d%d",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
		++deg[a],++deg[b];
	}
	dfs1(1,0),dfs2(1,1);
	scanf("%d",&m);
	if(tid==1){task1::main();return 0;}
	if(tid==2){task2::main();return 0;}
	task00small::main();
	return 0;
}

// Twelve Line Override
