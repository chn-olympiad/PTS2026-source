#include<bits/stdc++.h>
using namespace std;
int c,n,m,u,v,s,t,ox,oy,r;
struct node{
	int w,id=1;
}a[205][205];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<=205;i++){
		for(int j=1;j<=205;j++){
			a[i][j].w=10000;
		}
	}
	for(int i=1;i<=n-1;i++){
		cin>>u>>v;
		a[u][v].w=1;
		a[v][u].w=1;
	}
	for(int k=1;k<=200;k++){
		for(int i=1;i<=200;i++){
			for(int j=1;j<=200;j++){
				if(a[i][j].w>a[i][k].w+a[k][j].w){
					a[i][j].w=1;
					a[i][j].id=a[i][j].id+a[i][k].id+a[k][j].id;
				}
			}
		}
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(a[s][t].w!=10000)cout<<a[s][t].id<<"\n";
	}
	return 0;
}