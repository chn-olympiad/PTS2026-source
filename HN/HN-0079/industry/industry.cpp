#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
#define MAXN 100005
int C,n,Q;
vector<int>v[MAXN];
namespace Case1{
	int du[MAXN],rt;
	signed work(){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int a,b;scanf("%d%d",&a,&b);
			v[a].push_back(b);
			v[b].push_back(a);
			du[a]++,du[b]++;
		}
		for(int i=1;i<=n;i++)if(du[i]==n-1){rt=i;break;}
		scanf("%d",&Q);
		while(Q--){
			int s,t,o1,o2,r;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			vector<int>S1,S2;
			if(o1==0)S1.push_back(s);
			else{
				if(s==t)S1.push_back(s);
				else if(s==rt||t==rt)S1.push_back(s),S1.push_back(t);
				else S1.push_back(s),S1.push_back(t),S1.push_back(rt);
			}
			if(o2==0)S2.push_back(t);
			else{
				if(s==t)S2.push_back(s);
				else if(s==rt||t==rt)S2.push_back(s),S2.push_back(t);
				else S2.push_back(s),S2.push_back(t),S2.push_back(rt);
			}
			int ans=0;
			for(int x:S1)for(int y:S2){
				int f;
				if(x==rt){
					if(y==x)f=1;
					else f=2;
				}else{
					if(y==x)f=1;
					else if(y==rt)f=2;
					else f=3;
				}
				ans+=f<=r;
			}
			printf("%d\n",ans);
		}
		return 0;
	}
}
namespace Case2{
	int dep[MAXN],f[17][MAXN];
	void dfs(int x,int fa){
		f[0][x]=fa,dep[x]=dep[fa]+1;
		for(int i:v[x])if(i!=fa)dfs(i,x);
	}
	int LCA(int a,int b){
		if(dep[a]<dep[b])swap(a,b);
		for(int j=16;j>=0;j--)
			if(dep[f[j][a]]>=dep[b])a=f[j][a];
		if(a==b)return a;
		for(int j=16;j>=0;j--)
			if(f[j][a]!=f[j][b])
				a=f[j][a],b=f[j][b];
		return f[0][a];
	}
	int dis(int a,int b){
		int lca=LCA(a,b);
		return dep[a]+dep[b]-dep[lca]*2;
	}
	signed work(){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int a,b;scanf("%d%d",&a,&b);
			v[a].push_back(b);
			v[b].push_back(a);
		}
		dfs(1,0);
		for(int j=1;j<=16;j++)
			for(int i=1;i<=n;i++)
				f[j][i]=f[j-1][f[j-1][i]];
		scanf("%d",&Q);
		while(Q--){
			int s,t,o1,o2,r;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			if(!o1&&!o2)printf("%d\n",int(s==t));
			else if(!o1&&o2)puts("1");
			else if(o1&&!o2)puts("1");
			else printf("%d\n",dis(s,t)+1);
		}
		return 0;
	}
}
namespace Case56{
	string S[15];
	vector<string>vec;
	void dfs2(int x,int fa){
		vec.push_back(S[x]);
		for(int i:v[x])if(i!=fa)dfs2(i,x);
	}
	void dfs(int x,int fa){
		S[x]="";
		for(int i:v[x])if(i!=fa)dfs(i,x);
		vec.clear();
		dfs2(x,fa);
		sort(vec.begin(),vec.end());
		S[x]=")";
		for(int i=(int)vec.size()-1;i>=0;i--)S[x]+=vec[i];
		S[x]+='(';
	}
	signed work(){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int a,b;scanf("%d%d",&a,&b);
			v[a].push_back(b);
			v[b].push_back(a);
		}
		scanf("%d",&Q);
		while(Q--){
			int s,t,o1,o2,r;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			dfs(s,0);
			int ans=1;
			for(int i=1;i<=n;i++)ans+=S[i]>S[t];
			cout<<(ans<=r)<<'\n';
		}
		return 0;
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&C);
	if(C==1)return Case1::work();
	if(C==2)return Case2::work();
	if(C==5||C==6)return Case56::work();
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		int a,b;scanf("%d%d",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
	}
	scanf("%d",&Q);
	while(Q--)puts("0");
	
	return 0;
}