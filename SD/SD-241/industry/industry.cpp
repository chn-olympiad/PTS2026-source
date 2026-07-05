#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int s=0,fl=1;
	char p=getchar();
	while(p<'0'||p>'9'){
		if(p=='-') fl=-1;
		p=getchar();
	}
	while(p>='0'&&p<='9'){
		s*=10;
		s+=p-'0';
		p=getchar();
	}
	return s*fl;
}
const int N=5e5+5;
int to[N],nxt[N],frt[N],idx,C,n,vis[N];
vector<int>q[N];
inline void add_edge(int x,int y){
	to[++idx]=y;
	nxt[idx]=frt[x];
	frt[x]=idx;
}
int in[N];
inline void solve(){
	cin>>n;
	for(int i=1;i<n;++i){
		int x,y;
		x=read(),y=read();
		in[x]++,in[y]++;
	}
	int root;
	for(int i=1;i<=n;++i){
		if(in[i]==n-1) root=i;	
	}
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
//		s=read(),t=read(),ox=read(),oy=read(),r=read();
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<1<<'\n';
			continue ;
		}
		if(ox==0&&oy==0){
			if(s==root||t==root){
				cout<<min(r-1,1ll)<<'\n';
			}
			else{
				cout<<(r>2)<<'\n';	
			}
			continue ;
		}
		int num=3;
		if(s==root||t==root) num=2;
		if(r==1){
			if(ox==0||oy==0){
				cout<<1<<'\n';	
			}
			else cout<<num<<'\n';
			continue ;	
		}
		if(ox==0){
			if(s==root){
				cout<<2<<'\n';	
			}
			else{
				if(r==2){
					cout<<2<<'\n';
				}
				else cout<<num<<'\n';
			}
		}
		else if(oy==0){
			if(t==root){
				cout<<2<<'\n';
			}
			else{
				if(r==2){
					cout<<2<<'\n';
				}
				else cout<<num<<'\n';
			}
		}
		else{
			if(s==root){
				cout<<4<<'\n';
			}
			else if(t==root){
				cout<<4<<'\n';	
			}
			else{
				if(r==2){
					cout<<7<<'\n';
				}	
				else cout<<9<<'\n';
			}
		}
	}
}
int f[N][35],dep[N];
void dfs1(int x,int fa){
	f[x][0]=fa;
	dep[x]=dep[fa]+1;
	for(int i=1;i<=30;++i){
		f[x][i]=f[f[x][i-1]][i-1];	
	}
	for(int i=frt[x];i;i=nxt[i]){
		int j=to[i];
		if(j==fa) continue ;
		dfs1(j,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=30;i>=0;--i){
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	for(int i=30;i>=0;--i){
		if(f[x][i]!=f[y][i]){
			x=f[x][i],y=f[y][i];
		}
	}
	if(x!=y) return f[x][0];
	return x;
}
inline void solve1(){
	cin>>n;
	for(int i=1;i<n;++i){
		int x,y;
		cin>>x>>y;
		add_edge(x,y);
		add_edge(y,x);
	}
	dfs1(1,0);
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(ox&oy){
			cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1;
		}
		else if(ox==0&&oy==0&&s!=t) cout<<0;
		else cout<<1;
		cout<<'\n';
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	if(C==2){
		solve1();	
	}
	solve();
}

