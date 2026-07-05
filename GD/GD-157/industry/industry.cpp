#include <bits/stdc++.h>

using namespace std;

#define N (int)(5e5+10)

int c;
int n,m;

struct edge{
	int nxt,to;
}e[N<<1];

int hd[N],cnt;
int p[N],g[N];
int rk[N];

map<int,vector<int> >mp;

inline void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].nxt=hd[u];
	hd[u]=cnt;
}

void dfs(int u,int fa){
	p[u]=1;g[u]=0;
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		p[u]+=g[v],g[u]+=g[v];
	}
	g[u]+=p[u];
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		int u,v;
		scanf("%d %d",&u,&v);
		add(u,v);add(v,u);
	}
	scanf("%d",&m);
	while(m--){
		for(int i=1;i<=n;++i){
			mp[p[i]].clear();
			rk[i]=0;
		}
		int s,t,op1,op2,r,X,Y;
		scanf("%d %d %d %d %d",&s,&t,&op1,&op2,&r);
		if(op1==0) X=s;
		if(op2==0) Y=t;
		if(op1==0&&op2==0){
			dfs(X,0);
//			for(int i=1;i<=n;++i) cout<<"test:"<<i<<' '<<p[i]<<'\n';
			for(int i=1;i<=n;++i) mp[p[i]].push_back(i);
			sort(p+1,p+n+1);
//			int len=unique(p+1,p+n+1)-p-1;
//			for(int i=1;i<=len;++i) cout<<"test:"<<i<<' '<<p[i]<<'\n';
//			for(int i=1;i<=len;++i){
//				for(auto x:mp[p[i]]) rk[x]=len-i+1;
//			}
			for(int i=1;i<=n;++i){
				if(p[i]!=p[i-1]){
					for(auto x:mp[p[i-1]]){
						rk[x]=n-(i-1)+1;
					}
				}
			}
//			cout<<"test:"<<' '<<rk[Y]<<'\n';
			if(rk[Y]<=r) printf("1\n");
			else printf("0\n");
		}
	}
	return 0;
}
