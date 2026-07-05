#include<bits/stdc++.h>
using namespace std;

#define Fre(a) freopen(a".in","r",stdin);freopen(a".out","w",stdout);

const int N=1e5+10;

int c,n,m;
int to[N<<1],ne[N<<1],h[N],idx;
int d[N];
int ff[N],hh[N];
vector<int> s[N];
char vis[N];

void add(int a,int b){
	to[++idx]=b,ne[idx]=h[a],h[a]=idx;
}
void dfs(int u,int fa){
	ff[u]=fa;
	hh[u]=1;
	vis[u]=0;
	s[u].clear();
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		s[u].emplace_back(v);
		hh[u]=max(hh[u],hh[v]+1);
	}
}
int chk(int a,int b){
	if(hh[a]!=hh[b]) return hh[a]>hh[b]?1:-1;
	if(hh[a]==1) return 0;
	if(!vis[a]){
		vis[a]=1;
		sort(s[a].begin(),s[a].end(),[](int a,int b){
			return chk(a,b)>0;	
		});
	}
	if(!vis[b]){
		vis[b]=1;
		sort(s[b].begin(),s[b].end(),[](int a,int b){
			return chk(a,b)>0;
		});
	}
	int mn=min(s[a].size(),s[b].size());
	int ttt;
	for(int i=0;i<mn;++i)
		if(ttt=chk(s[a][i],s[b][i]))
			return ttt;
	if(s[a].size()!=s[b].size()) return s[a].size()>s[b].size()?1:-1;
	return 0;
}
int main(){
	Fre("industry");
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;++i) scanf("%d%d",&u,&v),add(u,v),add(v,u),++d[u],++d[v];
	scanf("%d",&m);
	while(m--){
		int s,t,xxx,yyy,r;
		scanf("%d%d%d%d%d",&s,&t,&xxx,&yyy,&r);
		if(c==2) puts(s==t?"1":"0");
		else if(c==1){
			if(n>2){
				if(d[s]>1){
					if(d[t]>1) puts(r>=1?"1":"0");
					else puts(2<=r?"1":"0");
				}
				else{
					if(s==t) puts(r>=1?"1":"0");
					else if(d[t]>1) puts(r>=2?"1":"0");
					else puts(r>=3?"1":"0");
				}
			}
			else{
				if(s==t) puts(r>=1?"1":"0");
				else puts(r>=2?"1":"0");
			}
		}
		else if(xxx==0&&yyy==0){
			dfs(s,0);
			int rnk=1;
			for(int i=1;i<=n;++i)
				if(chk(i,t)>0)
					++rnk;
			puts(rnk<=r?"1":"0");
		}
		else if(xxx==1&&yyy==0){
			dfs(s,0);
			int res=0;
			int rnk=1;
			for(int i=1;i<=n;++i)
				if(chk(i,t)>0)
					++rnk;
			res+=(rnk<=r);
			static int aa[N];
			int cnt=0,p=t;
			while(p!=s) aa[++cnt]=p,p=ff[p];
			for(int i=1;i<=cnt;++i){
				dfs(aa[i],0);
				int rnk=1;
				for(int i=1;i<=n;++i)
					if(chk(i,t)>0)
						++rnk;
				res+=(rnk<=r);
			}
			printf("%d\n",res);
		}
		else if(xxx==0&&yyy==1){
			dfs(s,0);
			int res=0;
			for(int p=t;p;p=ff[p]){
				int rnk=1;
				for(int i=1;i<=n;++i)
					if(chk(i,p)>0)
						++rnk;
				res+=(rnk<=r);
			}
			printf("%d\n",res);
		}
		else{
			dfs(s,0);
			int res=0;
			static int aa[N];
			int cnt=0,p=t;
			while(p) aa[++cnt]=p,p=ff[p];
			for(int i=1;i<=cnt;++i){
				dfs(aa[i],0);
				for(int j=1;j<=cnt;++j){
					int rnk=1;
					for(int i=1;i<=n;++i)
						if(chk(i,aa[j])>0)
							++rnk;
					res+=(rnk<=r);
				}
			}
			printf("%d\n",res);
		}
	}
	
	return 0;
}