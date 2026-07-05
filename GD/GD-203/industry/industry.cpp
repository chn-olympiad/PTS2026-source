#include<bits/stdc++.h>
//ext/pb_ds/priority_queue.hpp ::point_iterator
using namespace std;
const int N=1e5+5;
vector<int>g[N];
int fa[N][21],d[N];
void dfs(int x){
	d[x]=d[fa[x][0]]+1;
	for(int i=1;i<=20;i++){
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}
	for(int y:g[x])if(y!=fa[x][0]){
		fa[y][0]=x;
		dfs(y);
	}
}
int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(d[fa[x][i]]>=d[y])x=fa[x][i];
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	}
	return fa[x][0];
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
//	system("FC INDUSTRY9.OUT INDUSTRY9.ANS");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	int m;cin>>m;
	if(c==1){
		int x=0;
		for(int i=1;i<=n;i++){
			if(g[i].size()>1)x=i;
		}
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else if(s!=x&&t!=x){
				if(ox==0){
					if(oy==0){
						if(r>=3)cout<<"1\n";
						else cout<<"0\n";
					}else{
						if(r<=3)cout<<r<<"\n";
						else cout<<"3\n";
					}
				}else{
					if(oy==0){
						if(r<=3)cout<<r<<"\n";
						else cout<<"3\n";
					}else{
						if(r==1)cout<<"3\n";
						else if(r==2)cout<<"7\n";
						else cout<<"9\n";
					}
				}
			}else{
				if(ox==0){
					if(oy==0){
						if(r>=2)cout<<"1\n";
						else cout<<"0\n";
					}else{
						if(r<=2)cout<<r<<"\n";
						else cout<<"2\n";
					}
				}else{
					if(oy==0){
						if(r<=2)cout<<r<<"\n";
						else cout<<"2\n";
					}else{
						if(r==1)cout<<"2\n";
						else cout<<"4\n";
					}
				}
			}
		}
	}else{
		dfs(1);
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			int ll=lca(s,t);
			if(ox==1&&oy==1)cout<<d[s]-d[ll]+d[t]-d[ll]+1<<"\n";
			else if(ox==1||oy==1||s==t) cout<<"1\n";
			else cout<<"0\n";
		}
	}
	return 0;
}
