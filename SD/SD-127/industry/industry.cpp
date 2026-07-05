#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
const int NK=2010;
const int N=1e5+10;
int n,m;
int u,v;
int l;
vector<int> q[N];
int a[NK][NK];
int fa[NK];
int ru[NK];
int f[N][19];
int dep[N];
int qs,qt,qopx,qopy,qr;
int sumx;
queue<int> qu;
int C;
void dfs(int x,int y){
	fa[x]=y;
	for(auto it:q[x]){
		if(it==y){
			continue;
		}
		ru[x]++;
		dfs(it,x);
	}
}
void tuopu(int x){
	for(int i=1;i<=n;i++){
		if(!ru[i]){
			qu.push(i);
		}
	}
	int lenx=qu.size();
	int opw=1;
	while(!qu.empty()){
		l=qu.front();
		qu.pop();
		a[x][l]=opw;
		lenx--;
		ru[fa[l]]--;
		if(!ru[fa[l]]){
			qu.push(fa[l]);
		}
		if(lenx==0){
			if(!qu.empty()){
				lenx=qu.size();
				opw++;
			}
		}
	}
}
void dfs_x(int x,int y,int z){
	dep[x]=z;
	if(x!=1){
		f[x][0]=y;
		for(int i=1;i<=17;i++){
			f[x][i]=f[f[x][i-1]][i-1];
//			cerr<<f[x][i]<<" ";
		}
	}
//	cerr<<x<<" "<<z<<endl;
	for(auto it:q[x]){
		if(it==y){
			continue;
		}
		dfs_x(it,x,z+1);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=17;i>=0;i--){
		if(dep[f[x][i]]>dep[y]){
			x=f[x][i];
		}
	}
	if(dep[x]!=dep[y]){
		x=f[x][0];
	}
	for(int i=17;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	if(x!=y){
		return f[x][0];
	}
	return x;
}
void solve(){
	if(C>=5&&C<=8){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			q[u].push_back(v);
			q[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			dfs(i,0);
			tuopu(i);
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			sumx=1;
			cin>>qs>>qt>>qopx>>qopy>>qr;
			for(int i=1;i<=n;i++){
				if(a[qs][i]>a[qs][qt]){
					sumx++;
				}
			}
			if(sumx<=qr){
				cout<<1<<endl;
			} 
			else{
				cout<<0<<endl;
			}
		}
	}
	else if(C==2){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			q[u].push_back(v);
			q[v].push_back(u);
		}
		for(int i=0;i<=17;i++){
			f[1][i]=1;
		}
		dfs_x(1,0,1);
//		cerr<<f[90][17]<<endl;
//		cerr<<dep[3]+dep[2]-2*dep[lca(3,2)]+1<<endl;
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>qs>>qt>>qopx>>qopy>>qr;
			if(qopx+qopy==1){
				cout<<1<<endl;
			}
			else if(qopx+qopy==0){
				if(qs==qt){
					cout<<1<<endl;
				}
				else{
					cout<<0<<endl;
				}
			}
			else{
				int t=lca(qs,qt);
//				cerr<<dep[qs]<<endl<<dep[qt]<<endl<<2*dep[]<<endl;
				cout<<dep[qs]+dep[qt]-2*dep[t]+1<<endl;
			}
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	solve();
	return 0;
}
