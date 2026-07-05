#include<bits/stdc++.h>
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
template <typename ty>
inline void read(ty &x) {
	x=0; bool f=0; char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-') f=1;
		c=getchar();
	}
	while(c>='0'&&c<='9') {
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	if(f) x=-x;
}
template <typename ty,typename ...T>
inline void read(ty &x,T &...te) {
	read(x); read(te...);
}
const int N=1e5+50,M=2e5+50;
int head[N],nxt[M],to[M],num;
void add(int u,int v) {
	++num; nxt[num]=head[u]; to[num]=v; head[u]=num;
}
int c;
int n,m;
int st[20][N];
int dfn[N],dfncnt;
int dep[N],fa[N];
void dfs(int u) {
	dfn[u]=++dfncnt; st[0][dfn[u]]=fa[u];
	for(int i=head[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa[u]) continue;
		dep[v]=dep[u]+1;
		fa[v]=u;
		dfs(v);
	}
}
int LCA(int x,int y) {
	if(x==y) return x;
	x=dfn[x],y=dfn[y];
	if(x>y) swap(x,y);
	x++;
	int g=__lg(y-x+1);
	if(dep[st[g][x]]<dep[st[g][y-(1<<g)+1]]) return st[g][x];
	else return st[g][y-(1<<g)+1];
} 
vector<int>gtxy(int x,int y) {
	vector<int>vec;
	while(x!=y) {
		if(dep[x]<dep[y]) swap(x,y);
		vec.push_back(x);
		x=fa[x];
	}
	vec.push_back(x);
	return vec;
}
namespace Subtask1{
int d[N];
void solve() {
	for(int x=1;x<=n;x++) {
		for(int i=head[x];i;i=nxt[i])
			d[x]++;
	}
	while(m--) {
		int s,t,ox,oy,r;
		read(s,t,ox,oy,r);
		vector<int>vecs;
		vector<int>vect;
		if(ox==0) vecs.push_back(s);
		else vecs=gtxy(s,t);
		if(oy==0) vect.push_back(t);
		else vect=gtxy(s,t);
		int res=0;
		for(int x:vecs) 
			for(int y:vect) {
				if(x==y) res+=(r>=1);
				else {
					if(d[x]==n-1) {
						res+=(r>=2);
					}else {
						if(d[y]==n-1) res+=(r>=2);
						else res+=(r>=3);
					}
				} 
			}
		printf("%d\n",res);
	}
}
}
namespace Subtask2{
void solve() {
	while(m--) {
		int s,t,ox,oy,r;
		read(s,t,ox,oy,r);
		if(ox+oy==2) printf("%d\n",dep[s]+dep[t]-2*dep[LCA(s,t)]+1);
		else if(ox+oy==1||s==t) puts("1");
		else puts("0");
	}
}
}
namespace Subtask3{
int s,t,ox,oy,r;
int dep[N];
vector<int>vec[N];
vector<int>ed[N];
void dfs(int u,int fa) {
	dep[u]=1; ed[u].clear();
	for(int i=head[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa) continue;
		ed[u].push_back(v);
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
	}
}
int rk[N];
int cmpnode(int x,int y) {
	if(dep[x]!=dep[y]) return dep[x]<dep[y]?0:2;
	if(rk[x]!=rk[y]) return rk[x]<rk[y]?2:0;
	return 1;
}
int cmp(vector<int>x,vector<int>y) { //< = >
	for(int i=0;i<min(x.size(),y.size());i++) 
		if(cmpnode(x[i],y[i])!=1) 
			return cmpnode(x[i],y[i]);
	if(x.size()<y.size()) return 0;
	else if(x.size()>y.size()) return 2;
	return 1;
}
void solve() {
	while(m--) {
		read(s,t,ox,oy,r);
		dfs(s,0);
		for(int i=1;i<=n;i++) vec[i].clear();
		for(int i=1;i<=n;i++) 
			vec[dep[i]].push_back(i);
		for(int d=1;d<=n;d++) if(!vec[d].empty()) {
			for(int x:vec[d]) 
				sort(ed[x].begin(),ed[x].end(),[&](const int x,const int y) {
					return cmpnode(x,y)==2;
				});
			sort(vec[d].begin(),vec[d].end(),[&](const int x,const int y) {
				return cmp(ed[x],ed[y])==2;
			});
			for(int i=0;i<vec[d].size();i++) rk[vec[d][i]]=i;
			for(int i=1;i<vec[d].size();i++) if(cmp(ed[vec[d][i-1]],ed[vec[d][i]])==1) 
				rk[vec[d][i]]=rk[vec[d][i-1]];
		}
		int ans=1;
		for(int i=1;i<=n;i++) if(cmpnode(i,t)==2) ans++;
		printf("%d\n",(ans<=r));
	}
}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c);
	read(n);
	for(int i=1;i<n;i++) {
		int u,v;
		read(u,v);
		add(u,v);
		add(v,u);
	}
	read(m);
	dep[1]=1;
	dfs(1);
	for(int i=1;i<20;i++) 
		for(int j=1;j+(1<<i)-1<=n;j++) 
			if(dep[st[i-1][j]]<dep[st[i-1][j+(1<<i-1)]]) st[i][j]=st[i-1][j];
			else st[i][j]=st[i-1][j+(1<<i-1)];
	if(c==1) Subtask1::solve();
	else if(c==2) Subtask2::solve();
	else Subtask3::solve();
	return 0;
}
