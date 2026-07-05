#include<bits/stdc++.h>
#define FOR(i,l,r) for(int i = l; i<=r; i++)
#define ROF(i,r,l) for(int i = r; i>=l; i--)
#define cmax(x,y) x=max(x,y)
#define cmin(x,y) x=min(x,y)
#define all(x) (x).begin(),(x).end()
using namespace std;
inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=x*10+c-48;
		c=getchar();
	}
	return x*f;
}
inline void write(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar(x%10+48);
}
const int N = 1e5+10;
vector<int> vc[N],X,Y;
int vis[N],dep[N],fa[N][20];
void dfs(int x, int f){
	fa[x][0]=f;
	dep[x]=dep[f]+1;
	FOR(i,1,19)fa[x][i]=fa[fa[x][i-1]][i-1];
	for(auto j:vc[x])if(j!=f)dfs(j,x); 
}
int lca(int x, int y){
	if(dep[x]<dep[y])swap(x,y);
	ROF(i,19,0)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	if(x==y)return x;
	ROF(i,19,0)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0]; 
}
vector<int> tmp[N],ymp,son[N];
int rk[N],h[N],sz[N]; 
void dfs2(int x, int f){
	h[x]=sz[x]=1;
	for(auto j:vc[x]){
		if(j!=f){
			dfs2(j,x);
			sz[x]+=sz[j];
			cmax(h[x],h[j]+1);
		}
	}
	ymp.clear();
	for(auto j:vc[x]){
		if(j!=f)ymp.push_back(j); 
	}
	son[x] = ymp;
	tmp[h[x]].push_back(x);
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read(),n=read();
	int u,v;
	FOR(i,1,n-1){
		u=read(),v=read();
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	if(c==1){
		int rt;
		FOR(i,1,n){
			if(vc[i].size()==n-1){
				vis[i]=1;
				rt=i;
				break;
			}
		}
		dfs(rt,rt);
		auto calc=[&](int a, int b){
			if(a==b)return 1;
			if(vis[a])return 2;
			return 3-vis[b]; 
		};
		int m = read(),s,t,ox,oy,r;
		while(m--){
			s=read(),t=read(),ox=read(),oy=read(),r=read();
			X.clear(),Y.clear(); 
			if(ox){
				int p = s,q=t;
				while(p!=q){
					if(dep[p]<dep[q])swap(p,q);
					X.push_back(p);
					p=fa[p][0];
				}
				X.push_back(p); 
			}else X.push_back(s);
			if(oy){
				int p = s,q=t;
				while(p!=q){
					if(dep[p]<dep[q])swap(p,q);
					Y.push_back(p);
					p=fa[p][0];
				}
				Y.push_back(p); 
			}else Y.push_back(t);
			int res=0;
			for(auto i:X)for(auto j:Y){
				res+=calc(i,j)<=r;
			}
			cout<<res<<"\n";
		} 
		return 0;
	}
	if(c==2){
		dfs(1,1);
		int m = read(),s,t,ox,oy,r;
		while(m--){
			s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(ox&&oy){
				cout << dep[s]+dep[t]-dep[lca(s,t)]*2+1<<"\n"; 
			}else if(!ox&&!oy){
				cout<<"0\n";
			}else cout<<"1\n";
		}		
		return 0;
	} 
	int m = read(),s,t,ox,oy,r;
	while(m--){
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		FOR(i,1,n)tmp[i].clear(),rk[i]=0;
		dfs2(s,s); 
		sort(all(tmp[2]),[&](int a, int b){
			return sz[a]-(h[a]==2)<sz[b]-(h[b]==2);
		});
		int tot=0;
		FOR(i,2,h[s]){
			for(auto j:tmp[i]){
				sort(all(son[j]),[&](int a, int b){
					return rk[a]>rk[b];
				});
			} 
			sort(all(tmp[i]),[&](int a, int b){
				for(int j = 0;i<min(son[a].size(),son[b].size()); j++){
					if(rk[son[a][j]]!=rk[son[b][j]])return rk[son[a][j]]<rk[son[b][j]];
				}	
				if(son[a].size()!=son[b].size())return son[a].size()<son[b].size();
				return a<b;
			});
			auto equ = [&](int a, int b){
				for(int j = 0;i<min(son[a].size(),son[b].size()); j++){
					if(rk[son[a][j]]!=rk[son[b][j]])return false;
				}	
				return son[a].size()==son[b].size();
			};
			for(int j = 0; j<tmp[i].size(); j++){
				if(!j||!equ(tmp[i][j],tmp[i][j-1]))tot++;
				rk[tmp[i][j]]=tot; 
			}
		}
		int ct=1;
		FOR(i,1,n){
			ct+=rk[i]>rk[t];
		}
		if(ct<=r)cout<<"1\n";
		else cout<<"0\n"; 
	}
	return 0;
}

