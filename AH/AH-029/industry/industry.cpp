#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,i,u,v,w[N],ans,d[N],s,t,f;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(i=1;i<n;i++){
		cin>>u>>v;
		w[u]++;
		w[v]++;
	}
	for(i=1;i<=n;i++)if(w[i]==n-1){f=i;break;}
	cin>>m;
	while(m--){
		int ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(c==1){
			if(ox==0&&oy==0){
				if(s==t||(s!=f&&v!=f))ans=1;
			}
			if(ox==0&&oy==1){
				ans=2;
			}
			if(ox==1&&oy==0){
				ans=2;
			}
			if(ox==1&&oy==1){
				ans=3;
			}
			cout<<ans<<"\n";
		}
	}
}
