#include<bits/stdc++.h>
using namespace std;
#define vi vector<int>
int c,n;
vi g[100010];
int dep[100010],fa[100010][18];
void dfs(int u,int f){
	dep[u]=dep[f]+1;
	for(auto v:g[u]){
		if(v==f)continue;
		fa[v][0]=u;
		dfs(v,u);
	}
}
void init(){
	for(int i=1;i<=17;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
}
int lca(int x,int y){
	if(dep[x]>dep[y])swap(x,y);
	for(int i=17;i>=0;i--){
		if(dep[fa[y][i]]>=dep[x])y=fa[y][i]; 
	}
	if(x==y)return x;
	for(int i=17;i>=0;i--){
		if(fa[y][i]!=fa[x][i]){y=fa[y][i];x=fa[x][i];}
	}
	return fa[x][0];
}
int dis(int x,int y){
	int l=lca(x,y);
	return dep[x]+dep[y]-2*dep[l]+1;
}
int u,v;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==1){
		int x=1,ce=0;
		if(g[x].size()>1)ce=x;
		else ce=g[x][0];
//		cout<<"find:"<<ce<<"\n";
		int m;
		cin>>m;
		int s,t,ox,oy,r;
		while(m--){
//			cout<<"st work\n";
			cin>>s>>t>>ox>>oy>>r;
			vi v1,v2;
			v1.clear();v2.clear();
			if(ox==0)v1.push_back(s);
			else{
				v1.push_back(s);
				if(s!=t)v1.push_back(t);
				if(s!=ce&&t!=ce&&s!=t)v1.push_back(ce);
			}
			if(oy==0)v2.push_back(t);
			else{
				v2.push_back(s);
				if(s!=t)v2.push_back(t);
				if(s!=ce&&t!=ce&&s!=t)v2.push_back(ce);
			}
			
			int sm[3];
			sm[0]=sm[1]=sm[2]=0;
//			cout<<"inited\n";
//			cout<<v1.size()<<" "<<v2.size()<<"\n";
			for(auto x:v1){
				for(auto y:v2){
					if(x==ce){
						if(y==ce)sm[0]++;
						else sm[1]++;
					}else{
						if(y==x)sm[0]++;
						else if(y==ce)sm[1]++;
						else sm[2]++;
					}
//					cout<<"upd "<<x<<","<<y<<"\n";
				}
			}
			sm[1]+=sm[0];sm[2]+=sm[1];
			cout<<sm[min(r-1,2)]<<"\n";
		}
	}
	dfs(1,0);
	init();
	int m;
	cin>>m;
	int s,t,ox,oy,r;
	while(m--){
//		cout<<"st work\n";
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<"1\n";
			continue;
		}
		if(ox==1&&oy==1){
			cout<<dis(s,t)<<"\n";
			continue;
		}
		if(ox==1||oy==1){
			cout<<"1\n";
			continue;
		}
		cout<<"0\n";
	}
}
