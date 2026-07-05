#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c,n,m;
struct node{
	int to;
	int nxt;
}e[200010];
int head[200010],cnt=0;
int du[200010],f[200010][25],dep[200010];
void adde(int u,int v){
	++cnt;
	e[cnt].to=v;
	e[cnt].nxt=head[u];
	head[u]=cnt;
	return;
}

void plus_add(int u,int v){
	adde(u,v);
	adde(v,u);
	return;
}

void dfs1(int u,int fa){
	f[u][0]=fa;
	dep[u]=dep[fa]+1;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v!=f[u][0]){
			dfs1(v,u);
		}
	}
	return;
}

void init(){
	for(int i=1;i<=20;++i){
		for(int u=1;u<=n;++u){
			f[u][i]=f[f[u][i-1]][i-1];
		}
	}
	return;
}

int lca(int u,int v){
	if(dep[u]<dep[v]){
		swap(u,v);
	}
	int cha=dep[u]-dep[v];
	int i=0;
	while(cha){
		if(cha&1){
			u=f[u][i];
		}
		++i;
		cha>>=1;
	}
	if(u==v) return u;
	for(int i=19;i>=0;--i){
		if(f[u][i]!=f[v][i]){
			u=f[u][i];
			v=f[v][i];
		}
	}
	return f[u][0];
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c;
	cin >> n;
	for(int i=1;i<n;++i){
		int u,v;
		cin >> u >> v;
		plus_add(u,v);
		du[u]++;du[v]++;
	}
	cin >> m;
	if(c<=1){
		int rt=0;
		for(int i=1;i<=n;++i){
			if(du[i]==n-1){
				rt=i;
				break;
			}
		}
		while(m-->0){
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			int sizx=0,sizy=0;
			if(ox==0){
				sizx=1;
			}else{
				if(s==rt && t==rt){
					sizx=1;
				}else if(s==rt || t==rt){
					sizx=2;
				}else{
					sizx=3;
				}
			}
			if(oy==0){
				sizy=1;
			}else{
				if(s==rt && t==rt){
					sizy=1;
				}else if(s==rt || t==rt){
					sizy=2;
				}else{
					sizy=3;
				}
			}
			if(ox==0 && oy==0){
				if(r>=3){
					cout << 1 << '\n';
					continue;
				}
				if(r==2 && (s==rt || t==rt || s==t)){
					cout << 1 << '\n';
					continue;
				}
				if(r==1 && s==t){
					cout << 1 << '\n';
					continue;
				}
				cout << 0 << '\n';
				continue;
			}
			if(r>=3){
				cout << sizx*sizy << '\n';
				continue;
			}
			if(r==1){
				cout << min(sizx,sizy) << '\n';
				continue;
			}
			if(s==t){
				cout << 1 << '\n';
				continue;
			} 
			if(sizx==sizy && sizx==1){
				cout << 1 << '\n';
				continue;
			}
			if(sizx==sizy && sizx==2){
				cout << 4 << '\n';
				continue;
			}
			if(sizx==sizy && sizx==3){
				cout << 7 << '\n';
				continue;
			}
			if(sizx==1){
				if(s==rt){
					if(r>=2){
						cout << sizy << '\n';
						continue;
					}
					if(r==1){
						cout << 1 << '\n';
						continue;
					}
				}else{
					if(r>=3){
						cout << sizy << '\n';
						continue;
					}else if(r==2){
						cout << min(sizy,2) << '\n';
						continue;
					}else{
						cout << 1 << '\n';
						continue;
					}
				}
			}else if(sizy==1){
				if(r==1){
					cout << 1 << '\n';
					continue;
				}
				if(r>=3){
					cout << sizx << '\n';
					continue;
				}
				cout << min(sizx,2) << '\n';
				continue;
			}
		}
		return 0;
	}
	if(c==2){
		dfs1(1,0);
		init();
		while(m-->0){
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			if(ox==0 && oy==0){
				if(s!=t){
					cout << 0 << '\n';
					continue;
				}else{
					cout << 1 << '\n';
					continue;
				}
			}
			if(ox==0 || oy==0){
				cout << 1 << '\n';
				continue;
			}
			int lca_node=lca(s,t);
			int ans=dep[t]+dep[s]-2*dep[lca_node]+1;
			cout << ans << '\n';
		}
		return 0;
	}
	while(m-->0){
		cout << 0 << '\n';
	}
	return 0;
}
//final ver.
