#include<bits/stdc++.h>
#define mid ((l+r)>>1)
using namespace std;
const int N=1e5+5;
int myr,u,v,deg[N],crazy,n,m,s,t,ox,oy,r,head[N],cnt,p[N],fa[N],lng[N],dep[N],siz[N],wei[N],dfn[N],down[N],pos[N],tree[4*N];
struct T{
	int nxt,to;
}edge[2*N];
void add(int u,int v){
	edge[++cnt].to=v;
	edge[cnt].nxt=head[u];
	head[u]=cnt;
}
void dfs1(int x,int father,int deep){
	dep[x]=deep,fa[x]=father,siz[x]=1;
	for(int i=head[x];i;i=edge[i].nxt){
		int t=edge[i].to;
		if(t==fa[x])continue;
		dfs1(t,x,deep+1);
		siz[x]+=siz[t];
		if(siz[wei[x]]<siz[t])wei[x]=t;
	}
}
void dfs2(int x,int top){
	p[x]=top;
	if(wei[x])dfs2(wei[x],top);
	for(int i=head[x];i;i=edge[i].nxt){
		int t=edge[i].to;
		if(t==fa[x]||t==wei[x])continue;
		dfs2(t,t);
	}
}
int ask(int x,int y){
	while(p[x]!=p[y]){
		if(dep[p[x]]<dep[p[y]])swap(x,y);
		x=fa[p[x]];
	}
	return (dep[x]<dep[y])?x:y;
}
void dfs3(int x,int father,int deep){
	dep[x]=deep,fa[x]=father,siz[x]=1;
	for(int i=head[x];i;i=edge[i].nxt){
		int t=edge[i].to;
		if(t==fa[x])continue;
		dfs3(t,x,deep+1);
		if(down[lng[x]]<down[t])lng[x]=t;
		else if(down[lng[x]]==down[t]){
			if(siz[t]>siz[lng[x]])lng[x]=t;
		}
		siz[x]+=siz[t];
		if(siz[wei[x]]<siz[t])wei[x]=t;
	}
	down[x]=down[lng[x]]+1;
}
void dfs4(int x,int top){
	dfn[x]=++cnt,pos[cnt]=x;
	p[x]=top;
	if(wei[x])dfs2(wei[x],top);
	for(int i=head[x];i;i=edge[i].nxt){
		int t=edge[i].to;
		if(t==fa[x]||t==wei[x])continue;
		dfs4(t,t);
	}
}
void build(int k,int l,int r){
	if(l==r){
		tree[k]=down[pos[l]]-dep[pos[l]];
		return;
	}
	build(k>>1,l,mid);
	build(k>>1|1,mid+1,r);
	tree[k]=max(tree[k<<1],tree[k<<1|1]);
}
int query(int k,int l,int r,int x,int y){
	if(r<x||l>y)return -0x3f3f3f3f;
	if(l>=x&&r<=y)return tree[k];
	return max(query(k<<1,l,mid,x,y),query(k<<1|1,mid+1,r,x,y));
}
int askt(int x,int y){
	int ans=-0x3f3f3f3f;
	while(p[x]!=p[y]){
		if(dep[p[x]]<dep[p[y]])swap(x,y);
		ans=max(ans,query(1,1,n,p[x],x));
		x=fa[p[x]];
	}
	if(dep[x]<dep[y])swap(x,y);
	ans=max(ans,query(1,1,n,y,x));
	return y;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>myr;
	if(myr==1){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			deg[u]++,deg[v]++;
		}
		for(int i=1;i<=n;i++){
			if(deg[i]>1){
				crazy=i;
				break;
			}
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else if(s==crazy&&ox==0){
				if(oy==0){
					if(r<=1)cout<<"0\n";
					else cout<<"1\n";
				}else{
					if(r<=1)cout<<"1\n";
					else cout<<"2\n";
				}
			}else if(s==crazy&&ox==1){
				if(oy==0){
					if(r<=1)cout<<"1\n";
					else cout<<"2\n";
				}else{
					if(r<=1)cout<<"2\n";
					else cout<<"4\n";
				}
			}else if(ox==0){
				if(t==crazy){
					if(oy==0){
						if(r<=1)cout<<"0\n";
						else cout<<"1\n";
					}else{
						if(r<=1)cout<<"1\n";
						else cout<<"2\n";
					}
				}else if(oy==0){
					if(r<=2)cout<<"0\n";
					else cout<<"1\n";
				}else cout<<min(r,3)<<'\n';
			}else if(ox==1){
				if(t==crazy){
					if(oy==0){
						if(r<=1)cout<<"1\n";
						else cout<<"2\n";
					}else{
						if(r<=1)cout<<"2\n";
						else cout<<"4\n";
					}
				}else if(oy==0)cout<<min(r,3)<<'\n';
				else{
					if(r==1)cout<<"3\n";
					else if(r==2)cout<<"7\n";
					else cout<<"9\n";
				}
			}
		}
		return 0;
	}
	if(myr==2){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs1(1,1,1);
		dfs2(1,1);
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else if(ox+oy==0)cout<<"0\n";
			else if(ox+oy==1)cout<<"1\n";
			else{
				int root=ask(s,t);
				cout<<dep[s]+dep[t]-2*dep[root]+1<<'\n';
			}
		}
		return 0;
	}
	if(myr<=4){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs3(1,1,1);
		cnt=0;
		dfs4(1,1);
		build(1,1,n);
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else if(s!=fa[t]&&t!=fa[s])cout<<"0\n";
			else{
				if(s==fa[t]){
					if(t!=lng[s])cout<<"0\n";
					else{
						int god=askt(1,fa[s])+dep[fa[s]]-1;
						if(god>down[s]||(god==down[s]&&siz[s]<n-siz[s]))cout<<"0\n";
						else cout<<"1\n";
					}
				}else{
					int god=askt(t,1)+dep[t]-1;
					if(god>down[lng[s]]||(god==down[lng[s]]&&siz[s]<n-siz[s]))cout<<"1\n";
					else cout<<"0\n";
				}
			}
		}
		return 0;
	}
	return 0;
}