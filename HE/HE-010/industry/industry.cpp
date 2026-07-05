#include<bits/stdc++.h>
using namespace std;
namespace Sol1{
	int n,m;
	vector<int> v[100010];
	void solve(){
		int root=1,s,t,op1,op2,R,x,y;
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		for(int i=1;i<=n;i++){
			if(v[i].size()>1){
				root=i;
			}
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>s>>t>>op1>>op2>>R;
			if(op1 && op2){
				if(s==root){
					if(t==root) cout<<(R>=1)<<'\n';
					else{
						cout<<((R>=1)+(R>=2))*2<<'\n';
					}
				}else{
					if(s==t){
						cout<<(R>=1)<<'\n';
					}else if(t==root){
						cout<<((R>=1)+(R>=2))*2<<'\n';
					}else{
						cout<<(R>=1)*3+(R>=2)*4+(R>=3)*2<<'\n';
					}
				}
			}else if(op1){
				if(s==root){
					if(t==root) cout<<(R>=1)<<'\n';
					else{
						cout<<(R>=1)+(R>=2)<<'\n';
					}
				}else{
					if(s==t){
						cout<<(R>=1)<<'\n';
					}else if(t==root){
						cout<<(R>=1)+(R>=2)<<'\n';
					}else{
						cout<<(R>=1)+(R>=2)+(R>=3)<<'\n';
					}
				}
			}else if(op2){
				if(s==root){
					if(t==root) cout<<(R>=1)<<'\n';
					else{
						cout<<(R>=1)+(R>=2)<<'\n';
					}
				}else{
					if(s==t){
						cout<<(R>=1)<<'\n';
					}else if(t==root){
						cout<<(R>=1)+(R>=2)<<'\n';
					}else{
						cout<<(R>=1)+(R>=2)+(R>=3)<<'\n';
					}
				}
			}else{
				if(s==root){
					if(t==root) cout<<(R>=1)<<'\n';
					else cout<<(R>=2)<<'\n';
				}else{
					if(t==root){
						cout<<(R>=2)<<'\n';
					}else{
						cout<<(R>=3)<<'\n';
					}
				}
			}
		}
	}
}

namespace Sol2{
	int n,m,d[100010],fa[100010][21];
	vector<int> v[100010];
	int lca(int x,int y){
		if(d[x]<d[y]) swap(x,y);
		for(int i=20;i>=0;i--) if(d[fa[x][i]]>=d[y]) x=fa[x][i];
		if(x==y) return x;
		for(int i=20;i>=0;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
		return fa[x][0];
	}
	int get_dis(int x,int y){
		return d[x]+d[y]-2*d[lca(x,y)];
	}
	void dfs(int x,int faa){
		for(auto y:v[x]){
			if(y==faa) continue;
			d[y]=d[x]+1;
			fa[y][0]=x;
			dfs(y,x);
		}
	}
	void solve(){
		int s,t,op1,op2,R,x,y;
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		for(int i=1;i<=20;i++) for(int j=1;j<=n;j++) fa[j][i]=fa[fa[j][i-1]][i-1];
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>s>>t>>op1>>op2>>R;
			if(op1 && op2){
				cout<<get_dis(s,t)+1<<'\n';
				continue;
			}
			if(op1 || op2){
				cout<<1<<'\n';
				continue;
			}
			cout<<(s==t)<<'\n';
		}
	}
}

namespace Sol4{
	int n,m,b[2010],ans[2010];
	vector<int> v[2010],a[2010];
	struct Query{
		int t,R,id;
	};
	vector<Query> q[2010];
	int cmp(int x,int y){
		int len=min(a[x].size(),a[y].size());
		for(int i=0;i<len;i++){
			int w=cmp(a[x][i],a[y][i]);
			if(w==2) return 2;
			if(w==0) return 0;
		}
		if(a[x].size()>a[y].size()) return 2;
		if(a[x].size()<a[y].size()) return 0;
		return 1;
	}
	bool cmp2(int x,int y){
		return cmp(x,y)>1;
	}
	void dfs1(int x,int fa){
		if(v[x].size()==(fa>0)) return;
		for(auto y:v[x]){
			if(y==fa) continue;
			dfs1(y,x);
			a[x].push_back(y);
		}
		sort(a[x].begin(),a[x].end(),cmp);
	}
	void dfs2(int x,int fa){
		vector<int> c=a[x];
		for(int i=0;i<q[x].size();i++){
			int y=q[x][i].t,R=q[x][i].R,id=q[x][i].id;
			for(int j=1;j<=n;j++){
				if(b[j]==y){
					int k=j;
					while(k>1 && cmp(b[k-1],b[k])==1) k--;
					ans[id]=(k<=R);
				}
			}
		}
		for(auto y:v[x]){
			if(y==fa) continue;
			a[x].clear();
			for(auto z:v[x]){
				if(z==y) continue;
				a[x].push_back(z);
			}
			sort(a[x].begin(),a[x].end(),cmp);
			int id=1;
			for(int i=1;i<=n;i++) if(b[i]==x) id=i;
			while(id>1 && !cmp(b[id-1],b[id])) swap(b[id-1],b[id]),id--;
			while(id<n && !cmp(b[id],b[id+1])) swap(b[id],b[id+1]),id++;
			
			vector<int> d=a[y];
			a[y].push_back(x);
			sort(a[y].begin(),a[y].end(),cmp);
			id=1;
			for(int i=1;i<=n;i++) if(b[i]==y) id=i;
			while(id>1 && !cmp(b[id-1],b[id])) swap(b[id-1],b[id]),id--;
			while(id<n && !cmp(b[id],b[id+1])) swap(b[id],b[id+1]),id++;
			
			dfs2(y,x);
			
			a[y]=d;
			while(id>1 && !cmp(b[id-1],b[id])) swap(b[id-1],b[id]),id--;
			while(id<n && !cmp(b[id],b[id+1])) swap(b[id],b[id+1]),id++;
		}
		a[x]=c;
		int id=1;
		for(int i=1;i<=n;i++) if(b[i]==x) id=i;
		while(id>1 && !cmp(b[id-1],b[id])) swap(b[id-1],b[id]),id--;
		while(id<n && !cmp(b[id],b[id+1])) swap(b[id],b[id+1]),id++;
	}
	void solve(){
		int s,t,op1,op2,R,x,y;
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>s>>t>>op1>>op2>>R;
			q[s].push_back((Query){t,R,i});
		}
		dfs1(1,0);
		for(int i=1;i<=n;i++) b[i]=i;
		sort(b+1,b+n+1,cmp2);
		dfs2(1,0);
		for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
	}
}


int main(){
//	system("fc industry.out industry11.ans"); return 0;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c;
	cin>>c;
	if(c==1){
		Sol1::solve();
		return 0; 
	}
	if(c==2){
		Sol2::solve();
		return 0;
	}
	Sol4::solve();
	return 0;
}
