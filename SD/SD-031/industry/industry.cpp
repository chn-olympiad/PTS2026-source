#include<bits/stdc++.h>
#define bug puts("!!!!!!!");
using namespace std;
int id,n,m,s,t,ox,oy,r,head[100005],ent,ji[100005],fa[12];
bool vis[100005],viss[15];
struct node{
	int to,nxt;
}e[200005];
struct nod{
	int son,id;
}tree[15];
bool cmp(nod x,nod y){
	return x.son>y.son;
}
void add(int x,int y){
	e[++ent].to=y;
	e[ent].nxt=head[x];
	head[x]=ent;
}
int bfs(int st,int ed){
	queue<pair<int,int>> q;
	q.push({st,1});
	int now,step;
	while(!q.empty()){
		now=q.front().first;
		step=q.front().second;
		q.pop();
		vis[now]=1;
		for(int i=head[now];i;i=e[i].nxt){
			if(!vis[e[i].to]){
				q.push({e[i].to,step+1});
				if(e[i].to==ed){
					return step+1;
				}
			}
		} 
	}
}
void dfs2(int x){
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].to!=fa[x]){
			fa[e[i].to]=x;
			dfs2(e[i].to);
		}
	}
}
void dfs(int x,int fa){
	viss[x]=1;
	tree[x].id=x;
	for(int i=head[x];i;i=e[i].nxt){
		if(!viss[e[i].to]&&e[i].to!=fa){
			dfs(e[i].to,x);
			tree[x].son+=tree[e[i].to].son+1;
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		ji[u]++;
		ji[v]++;
		add(u,v);
		add(v,u);	
	}
	cin>>m;
	if(id==1){
		int root;
		for(int i=1;i<=n;i++){
			if(ji[i]==n-1){
				root=i;
			}
		}
		int ans;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(r==1){
				if(ox==1&&oy==1){
					if(s!=root&&t!=root&&s!=t){
						ans=3;
					}
					else if(s==t){
						ans=1;
					}
					else{
						ans=2;
					}
				}
				else if(ox==1&&oy!=1){
					if(s==t){
						ans=1;
					}
					else{
						ans=1;
					}
				}
				else if(oy==1&&ox==0){
					if(s==t){
						ans=1;
					}
					else if(s==root||t==root){
						ans=1;
					}
					else{
						ans=1;
					}
				}
				else{
					ans=0;
					if(s==t){
						ans=1;
					}
				}
			}
			else if(r==2){
				if(ox==1&&oy==1){
					if(s==t){
						ans=1;
					}
					else if(s!=root&&t!=root){
						ans=7;////
					}
					else{
						ans=4;////
					}
				}
				else if(ox==1&&oy!=1){
					if(s==t){
						ans=1;
					}
					else if(t==root||s==root){
						ans=2;
					}
					else{
						ans=2;
					}
				}
				else if(oy==1&&ox==0){
					if(s==t){
						ans=1;
					}
					else if(s==root||t==root){
						ans=2;
					}
					else{
						ans=2;
					}
				}
				else{
					ans=0;
					if(s==t){
						ans=1;
					}
					if(s==root||t==root){
						ans=1;
					}
				}
			}
			else{
				if(ox==1&&oy==1){
					if(s==t){
						ans=1;
					}
					else if(s!=root&&t!=root){
						ans=9;
					}
					else{
						ans=4;
					}
				}
				else if(ox==1&&oy!=1){
					if(s==t){
						ans=1;
					}
					else if(t==root||s==root){
						ans=2;
					}
					else{
						ans=3;
					}
				}
				else if(oy==1&&ox==0){
					if(s==t){
						ans=1;
					}
					else if(s==root||t==root){
						ans=2;
					}
					else{
						ans=3;
					}
				}
				else{
					ans=1;
				}
			}
			cout<<ans<<'\n';
		}
	}
	else if(id==2){
		int ans;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				ans=1;
			}
			else if(ox==0&&oy==0){
				ans=0;
				if(s==t){
					ans=1;
				}
			}
			else{
				memset(vis,0,sizeof(vis));
				int sum=bfs(s,t);
				if(ox==1&&oy==0){
					ans=1;
				}
				else if(oy==1&&ox==0){
					ans=1;
				}
				else{
					ans=sum;
				}
			}
			cout<<ans<<'\n';
		}
	}
	else if(id==5||id==6||id==0){
		while(m--){
			int ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1){
				if(oy==0){
					memset(fa,0,sizeof(fa));
					dfs2(s);
					for(int i=t;i!=s;i=fa[i]){
						memset(viss,0,sizeof(viss));
						memset(tree,0,sizeof(tree));
						dfs(i,0);
						sort(tree+1,tree+1+n,cmp);
						for(int j=1;j<=r;j++){
							if(tree[j].id==t){
								ans++;
								break;
							}
						}
						if(i==s){
							break;
						}
					}
				}
				else{
					memset(fa,0,sizeof(fa));
					dfs2(s);
					for(int i=t;i;i=fa[i]){
						memset(viss,0,sizeof(viss));
						memset(tree,0,sizeof(tree));
						dfs(i,0);
						sort(tree+1,tree+1+n,cmp);
						for(int j=t;j;j=fa[j]){
							for(int k=1;k<=r;k++){
								if(tree[k].id==j){
									ans++;
									break;
								}
							}
							if(j==s){
								break;
							}
						}
						if(i==s){
							break;
						}
					}
				}
			}
			else{
				if(oy==1){
					memset(fa,0,sizeof(fa));
					dfs2(s);
					memset(viss,0,sizeof(viss));
					memset(tree,0,sizeof(tree));
					dfs(s,0);
					sort(tree+1,tree+1+n,cmp);
					for(int i=t;i;i=fa[i]){
						for(int j=1;j<=r;j++){
							if(tree[j].id==i){
								ans++;
								break;
							}
						}
						if(i==s){
							break;
						}
					}
				}
				else{
					memset(viss,0,sizeof(viss));
					memset(tree,0,sizeof(tree));
					dfs(s,0);
					sort(tree+1,tree+1+n,cmp);
					for(int i=1;i<=r;i++){
						if(tree[i].id==t){
							ans++;
							break;
						}
					}
				}
			}
			cout<<ans<<'\n';
		}
	}
	return 0;
}

