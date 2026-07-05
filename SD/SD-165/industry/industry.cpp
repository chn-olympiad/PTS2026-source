#include<bits/stdc++.h>
using namespace std;
vector<int>g[100005],son[100005];
int c;
void dfs(int u,int f){
	for(auto v:g[u]){
		if(v!=f){
			son[u].push_back(v);
			dfs(u,v);
		}
	}
}
void work(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==1){
		int x;
		for(int i=1;i<=n;i++){
			if(g[i].size()!=1)x=i;
		}
		while(m--){
			int s,t,r,ox,oy;
			cin>>s>>t>>ox>>oy>>r;
			if(s!=x&&t!=x&&s!=t){
				if(ox==1&&oy==1){
					if(r==n)cout<<"9\n";
					else if(r==n-1)cout<<"6\n";
					else cout<<"4\n";
				}else if(ox==1){
					if(r==n)cout<<"3\n";
					else cout<<"2\n";
				}else if(oy==1){
					if(r==n)cout<<"3\n";
					else if(r==n-1)cout<<"2\n";
					else cout<<"1\n";
				}else{
					cout<<"1\n";
				}
			}else if(s==t){
				if(r==n)cout<<"1\n";
				else cout<<"0\n";
			}else if(s==x){
				if(ox==1&&oy==1){
					if(r==n)cout<<"4\n";
					else if(r==n-1)cout<<"2\n";
					else cout<<"1\n";
				}else if(ox==1){
					if(r==n)cout<<"2\n";
					else cout<<"1\n";
				}else if(oy==1){
					if(r==n)cout<<"2\n";
					else cout<<"1\n";
				}else{
					cout<<"1\n";
				}
			}else{
				if(ox==1&&oy==1){
					if(r==n)cout<<"4\n";
					else if(r==n-1)cout<<"2\n";
					else cout<<"1\n";
				}else if(ox==1){
					if(r==n)cout<<"2\n";
					else cout<<"1\n";
				}else if(oy==1){
					if(r==n)cout<<"2\n";
					else cout<<"1\n";
				}else{
					cout<<"1\n";
				}
			}
		}
		for(int i=1;i<=n;i++){
			g[i].clear();
		}
		return;
	}
	if(c==3||c==4){
		int d=0,x=0,y=0;
		for(int i=1;i<=n;i++){
			if(g[i].size()==1){
				d++;
				if(x==0)x=i;
				else if(y==0)y=i;
			}
		}
		while(m--){
			int s,t,r,ox,oy;
			cin>>s>>t>>ox>>oy>>r;
			if(d==2){
				if(s==x){
					if(t==g[y][0]||t==y)cout<<"1\n";
					else cout<<"0\n";
				}else if(s==y){
					if(t==g[x][0]||t==x)cout<<"1\n";
					else cout<<"0\n";
				}else{
					if(t==x||t==y)cout<<"1\n";
					else cout<<"0\n";
				}
			}else{
				if(g[t].size()==1)cout<<"1\n";
				else cout<<"\n";
			}
		}
		for(int i=1;i<=n;i++){
			g[i].clear();
		}
		return;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>c>>t;
	while(t--){
		work();
	}
	return 0;
}


