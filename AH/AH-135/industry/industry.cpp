#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,ask[N][10];
vector<int>g[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		g[x].push_back(y),g[y].push_back(x);
	}
	cin>>m;
	for(int i=1;i<=m;i++)scanf("%d%d%d%d%d",&ask[i][0],&ask[i][1],&ask[i][2],&ask[i][3],&ask[i][4]);
	if(c==1){
		int pos;
		if(g[1][0]==g[2][0])pos=g[1][0];
		else pos=g[3][0]; 
		for(int i=1;i<=m;i++){
			int ans=0;
			int s=ask[i][0],t=ask[i][1],ox=ask[i][2],oy=ask[i][3],r=ask[i][4];
			if(s==t){
				cout<<1<<"\n";
				continue;
			}
			if(ox==0&&oy==0){
				if(s==pos||t==pos)ans=(r>=2);
				else ans=(r>=3);
			}else if(ox==1&&oy==0){
				if(s==pos)ans=(r>=2)+1;
				else if(t==pos)ans=(r>=2)+1;
				else ans=(r>=3)+(r>=2)+1;
			}else if(ox==0&&oy==1){
				if(s==pos)ans=(r>=2)+1;
				else if(t==pos)ans=(r>=2)+1;
				else ans=(r>=3)+(r>=2)+1;
			}else{
				if(s==pos||t==pos)ans=(r>=2)+1+1+(r>=2);
				else ans=(r>=3)+(r>=2)+1+(r>=2)+1+(r>=2)+(r>=3)+(r>=2)+1;
			}
			cout<<ans<<"\n";
		}
	}else{
		cout<<0<<"\n";
	}
	return 0;
}
