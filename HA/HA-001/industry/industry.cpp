#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,x,y,s,t,ox,oy,r,root,e[N<<1],ne[N<<1],h[N],idx,du[N],f[N][21],dep[N],cnt[N],ans;
vector<int> v;
multiset<int> son[N];
vector<multiset<int>> cntt;
void add(int a,int b){
	e[++idx]=b;
	ne[idx]=h[a];
	h[a]=idx;
}
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	for(int i=h[x];i;i=ne[i]){
		int y=e[i];
		if(y==fa){
			continue;
		}
		f[y][0]=x;
		for(int j=1;j<=20;j++){
			f[y][j]=f[f[y][j-1]][j-1];
		}
		dfs(y,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=20;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if(x==y){
		return x;
	}
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
void dfs1(int x,int fa){
	cnt[x]=1;
	son[x].clear();
	for(int i=h[x];i;i=ne[i]){
		int y=e[i];
		if(y==fa){
			continue;
		}
		dfs1(y,x);
		cnt[x]=max(cnt[x],cnt[y]+1);
		for(auto j:son[y]){
			if(!j){
				break;
			}
			son[x].insert(j-1);
		}
	}
	son[x].insert(-cnt[x]);
	if(son[x].size()<n){
		son[x].insert(0);
	}
	cntt.push_back(son[x]);
}
void work(int x,int y){
	if(x==root){
		if(y==root){
			ans++;
		}else{
			if(r>1){
				ans++;
			}
		}
	}else{
		if(y==x){
			ans++;
		}else if(y==root){
			if(r>1){
				ans++;
			}
		}else{
			if(r>2){
				ans++;
			}
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		add(x,y);
		add(y,x);
		du[x]++;
		du[y]++;
	}
	for(int i=1;i<=n;i++){
		if(du[i]==n-1){
			root=i;
		}
	}
	dfs(1,0);
	scanf("%d",&m);
	while(m--){
		v.clear();
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int LCA=lca(s,t);
		if(r==1){
			if(!ox&&!oy){
				if(s==t){
					printf("1\n");
				}else{
					printf("0\n");
				}
			}else if(!ox||!oy){
				printf("1\n");
			}else{
				printf("%d\n",dep[s]+dep[t]-2*dep[LCA]+1);
			}
			continue;
		}
		x=s;
		while(x!=LCA){
			v.push_back(x);
			x=f[x][0];
		}
		y=t;
		while(y!=LCA){
			v.push_back(y);
			y=f[y][0];
		}
		v.push_back(LCA);
		ans=0;
		if(root){
			if(!ox&&!oy){
				x=s,y=t;
				work(x,y);
			}else if(!ox&&oy){
				x=s;
				for(auto y:v){
					work(x,y);
				}
			}else if(ox&&!oy){
				for(auto x:v){
					y=t;
					work(x,y);
				}
			}else{
				for(auto x:v){
					for(auto y:v){
						work(x,y);
					}
				}
			}
			printf("%d\n",ans);
			continue;
		}
		if(!ox&&!oy){
			x=s,y=t;
			cntt.clear();
			dfs1(x,0);
			sort(cntt.begin(),cntt.end());
			if(lower_bound(cntt.begin(),cntt.end(),son[y])-cntt.begin()+1<=r){
				ans++;
			}
		}else if(!ox&&oy){
			x=s;
			cntt.clear();
			dfs1(x,0);
			sort(cntt.begin(),cntt.end());
			for(auto y:v){
				if(lower_bound(cntt.begin(),cntt.end(),son[y])-cntt.begin()+1<=r){
					ans++;
				}
			}
		}else if(ox&&!oy){
			for(auto x:v){
				cntt.clear();
				dfs1(x,0);
				sort(cntt.begin(),cntt.end());
				y=t;
				if(lower_bound(cntt.begin(),cntt.end(),son[y])-cntt.begin()+1<=r){
					ans++;
				}
			}
		}else{
			for(auto x:v){
				cntt.clear();
				dfs1(x,0);
				sort(cntt.begin(),cntt.end());
				for(auto y:v){
					if(lower_bound(cntt.begin(),cntt.end(),son[y])-cntt.begin()+1<=r){
						ans++;
					}
				}
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
