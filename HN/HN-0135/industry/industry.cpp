#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m;
int dis[N],f[N][20];
vector<int> vt[N];
void dfs(int x,int ff){
    for(int v:vt[x]){
	    if(v==ff) continue;
	    dis[v]=dis[x]+1;
	    f[v][0]=x;
	    for(int j=1;j<=18;j++) f[v][j]=f[f[v][j-1]][j-1];
	    dfs(v,x);	
	}
}
int lca(int x,int y){
    if(dis[x]>dis[y]) swap(x,y);
    for(int i=18;i+1;i--){
	    if(dis[f[y][i]]>=dis[x]){
		    y=f[y][i];	
		}	
    }	
    if(x==y) return x;
    for(int i=18;i+1;i--){
	    if(f[x][i]!=f[y][i]){
		    x=f[x][i];
		    y=f[y][i];
		}	
	}
	return f[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
    }
    dis[1]=1;
    dfs(1,0);
    cin>>m;
    for(int i=1,s,t,opx,opy,r;i<=m;i++){
	    cin>>s>>t>>opx>>opy>>r;
	    if(r==1){
		    if(opx==opy&&!opx){
			    cout<<(s==t)<<"\n";	
			}else if(opx+opy==1){
			    cout<<1<<"\n";	
			}else{
				int lc=lca(s,t);
				cout<<dis[s]+dis[t]-dis[lc]*2+1<<"\n";
		    }
		}else{
		    cout<<1<<"\n";	
	    }
	}
}
