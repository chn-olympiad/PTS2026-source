#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pil pair<int,ll>
#define pli pair<ll,int>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=1e5+5;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
}

template<typename Type>
inline void read(Type& res){
	Type x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	res=x*f;
}

int TID,T;
int n,Q;
int head[N],tot,deg[N];

struct Edge{
	int to,nxt;
}edge[N<<1];

void Add(int u,int v){
	edge[++tot]={v,head[u]};
	head[u]=tot;
}

namespace Subtask3{
	int e[25][25],f[25][25]; 
	vector<int> sub[25];
	
	int Calc(int x,int y){
		if(e[x][y]!=-2) return e[x][y];
		bool ok=0;
		int cx=sub[x].size(),cy=sub[y].size();
		for(int i=0;i<min(cx,cy);i++){
			int res=Calc(sub[x][i],sub[y][i]);
			if(res!=0){
				e[x][y]=res;
				ok=1; break;
			}
		}
		if(!ok){
			if(cx>cy) e[x][y]=1;
			else if(cx==cy) e[x][y]=0;
			else e[x][y]=-1;
		}
		return e[x][y];
	}
	
	bool Cmp(int x,int y){
		int res=Calc(x,y);
		if(res!=0) return res==1;
		else return x>y;
	}
	
	void dfs(int x,int pr){
		sub[x].clear();
		for(int i=head[x];i;i=edge[i].nxt){
			int y=edge[i].to;
			if(y==pr) continue;
			dfs(y,x);
			sub[x].push_back(y);
			for(int j:sub[y]) sub[x].push_back(j);
		}
		sort(sub[x].begin(),sub[x].end(),Cmp);
//		printf("Sub[%d]: ",x);
//		for(int i:sub[x]) printf("%d ",i);
//		puts("");
	}
	
	void Solve(){
//		puts("Solve");
		for(int x=1;x<=n;x++){
			for(int i=1;i<=n;i++)
				for(int j=1;j<=n;j++)
					e[i][j]=-2;
//			printf("Root=%d\n",x);
			dfs(x,0);
			f[x][x]=1;
			for(int i=0;i<n-1;i++){
				if(i&&Calc(sub[x][i-1],sub[x][i])==0) f[x][sub[x][i]]=f[x][sub[x][i-1]];
				else f[x][sub[x][i]]=i+2;
			}
//			for(int i=1;i<=n;i++) printf("F[%d,%d]=%d\n",x,i,f[x][i]);
		}
		while(Q--){
			int s,t,ox,oy,r;
			read(s),read(t),read(ox),read(oy),read(r);
			printf("%d\n",f[s][t]<=r);
		}
	}
}

namespace Subtask1{
	int X=0;
	
	vector<int> Get(int s,int t){
		if(s==t) return {s};
		if(s==X||t==X) return {s,t};
		return {s,X,t};
	}
	
	int F(int x,int y){
		if(x==y) return 1;
		if(x==X||y==X) return 2;
		return 3;
	}
	
	void Solve(){
		for(int i=1;i<=n;i++)
			if(deg[i]==n-1) X=i;
		while(Q--){
			int s,t,ox,oy,r;
			read(s),read(t),read(ox),read(oy),read(r);
			vector<int> S=ox?Get(s,t):vector<int>{s};
			vector<int> T=oy?Get(s,t):vector<int>{t};
			int ans=0;
			for(int i:S) for(int j:T) ans+=F(i,j)<=r;
			printf("%d\n",ans);
		}
	}
} 

namespace Subtask2{
	int f[N][22],lg[N],dep[N];
	
	void dfs(int x,int pr){
		dep[x]=dep[pr]+1;
		f[x][0]=pr;
		for(int i=1;i<=lg[dep[x]];i++)
			f[x][i]=f[f[x][i-1]][i-1];
		for(int i=head[x];i;i=edge[i].nxt){
			int y=edge[i].to;
			if(y==pr) continue;
			dfs(y,x);
		}
	}
	
	int Asklca(int u,int v){
		if(dep[u]<dep[v]) swap(u,v);
		while(dep[u]>dep[v]) u=f[u][lg[dep[u]-dep[v]]];
		if(u==v) return u;
		for(int i=lg[dep[u]];i>=0;i--){
			if(f[u][i]!=f[v][i])
				u=f[u][i],v=f[v][i];
		}
		return f[u][0];
	}
	
	void Solve(){
		for(int i=2;i<=n;i++)
			lg[i]=lg[i>>1]+1;
		dfs(1,0);
		while(Q--){
			int s,t,ox,oy,r;
			read(s),read(t),read(ox),read(oy),read(r);
			if(ox+oy==0) printf("%d\n",s==t);
			else if(ox+oy==1) printf("%d\n",1);
			else printf("%d\n",dep[s]+dep[t]-2*dep[Asklca(s,t)]+1);
		}
	} 
}

void Solve(){
	read(n);
	for(int i=1;i<n;i++){
		int u,v;
		read(u),read(v);
		Add(u,v),Add(v,u);
		++deg[u],++deg[v];
	}
	read(Q);
	if(TID==1) Subtask1::Solve();
	else if(TID==2) Subtask2::Solve();
	else Subtask3::Solve();
}

signed main(){
	FileIO();
	read(TID);
	Solve();
	return 0;
}

/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/

