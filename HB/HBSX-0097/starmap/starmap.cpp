#include<bits/stdc++.h>
using namespace std;

int c,t,ans,cnt,n,m,k,p;

void bfs(vector<vector<bool>> &G,int pp) {
	if(pp==p) {
		cout<<ans<<" "<<cnt<<endl;
		return ;
	}
	int kk=0,res=ans;
	for(int i=1;i<n;++i) {
		for(int j=i+1;j<=n;++j) {
			if(!G[i][j] and kk<k) {
				G[i][j]=true;
			    kk++;
			    res++;
			}
		}
	}
	if(kk<k) res-=k-kk;
	if(ans<res) {
		ans=res;
		cnt=pp;
	}
	bfs(G,pp+1);
}

int main() {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	cin>>c>>t;
	for(int tt=0;tt<t;++tt) {
		vector<bool> x(n+1,false);
		vector<vector<bool>> G;
		cin>>n>>m>>k>>p;
		for(int i=0;i<=n;++i) {
			G.push_back(x);
		}
		for(int i=1,u,v;i<=m;++i) {
			cin>>u>>v;
			G[u][v]=true;
			G[u][v]=true;
		}
		bfs(G,1);
	}
    return 0;
}
