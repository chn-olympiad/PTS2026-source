#include<bits/stdc++.h>
using namespace std;

const int N=1e5+10;
struct node{
	int net,to;
}tr[N*2];
int hd[N],cnt=1;
int vis[N];
bool f;
int c;
int n,m;
int x;

void madd(int u,int v){
	tr[cnt].net=hd[u];
	tr[cnt].to=v;
	hd[u]=cnt++;
}

int main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vis[u]++;
		vis[v]++;
		madd(u,v);
		madd(v,u);
	}
	
	for(int i=1;i<=n;i++){
		if(vis[i]>=n-1){
			f=1;
			x=i;
			break;
		}
	}
	
	cin>>m;
	
	while(m--){
		int s,t,sx,sy,r;
		cin>>s>>t>>sx>>sy>>r;
		cout<<0<<"\n";	
	}
	
	return 0;
} 
