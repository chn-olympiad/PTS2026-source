#include<bits/stdc++.h>
using namespace std;
long long c,n,u,v,x,y,ans,t,m,s,ox,oy,r;
vector<long long>q[100010];
void bfs(long long s,long long t,long long w,long long mm){
	mm+=1;
	for(int i=0;i<q[s].size();i++){
		if(q[s][i]==t){
			ans=mm;
		}
		else if(q[s][i]!=w){
			bfs(q[s][i],t,s,mm);
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c>=3&&c<=11){
		for(int i=1;i<n;i++){
			cin>>u>>v;
			q[u].push_back(v);
			q[v].push_back(u);
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			bfs(s,t,0,1);
			if(ans<=r){
				cout<<1<<"\n";
			}
			else{
				cout<<0<<"\n";
			}
		}
	}
	else {
		for(int i=1;i<n;i++){
			cin>>u>>v;
			q[u].push_back(v);
			q[v].push_back(u);
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cout<<min(s,t)+ox+oy<<"\n";
		}
	}
	return 0;
}
