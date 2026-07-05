#include<bits/stdc++.h>
using namespace std;

constexpr int N=1e5+9,M=2e4+9;
int n,m;
int deg[N],rt;
vector<int> adj[N];

constexpr int pack(int x,int y){
	return x*100+y;
}

void solve1(){
	cin>>m;
	for(int i=1,s,t,ox,oy,r;i<=n;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<"1\n";
			continue;
		}
		switch(r){
			case 1:{
				switch(pack(ox,oy)){
					case pack(0,0):{ //f(s,t)
						cout<<"0\n";
					}
					case pack(0,1):{ //f(s,ch(s,t))
						cout<<"1\n";
						break;
					}
					case pack(1,0):{ //f(ch(s,t),t)
						cout<<"1\n";
						break;
					}
					case pack(1,1):{ //f(ch(s,t),ch(s,t))
						if(s==rt||t==rt){
							cout<<"2\n";
						}
						else{
							cout<<"3\n";
						}
						break;
					}
				}
				break;
			}
			case 2:{
				switch(pack(ox,oy)){
					case pack(0,0):{ //f(s,t)
						if(s==rt||t==rt){
							cout<<"1\n";
						}
						else{
							cout<<"0\n";
						}
					}
					case pack(0,1):{ //f(s,ch(s,t))
						cout<<"2\n";
						break;
					}
					case pack(1,0):{ //f(ch(s,t),t)
						cout<<"2\n";
						break;
					}
					case pack(1,1):{ //f(ch(s,t),ch(s,t))
						if(s==rt||t==rt){
							cout<<"4\n";
						}
						else{
							cout<<"6\n";
						}
						break;
					}
				}
				break;
			}
			default:{
				switch(pack(ox,oy)){
					case pack(0,0):{
						cout<<"1\n";
						break;
					}
					case pack(0,1):{ //f(s,ch(s,t))
						if(s==rt||t==rt){
							cout<<"2\n";
						}
						else{
							cout<<"1\n";
						}
						break;
					}
					case pack(1,0):{ //f(ch(s,t),t)
						if(s==rt||t==rt){
							cout<<"2\n";
						}
						else{
							cout<<"3\n";
						}
						break;
					}
					case pack(1,1):{ //f(ch(s,t),ch(s,t))
						if(s==rt||t==rt){
							cout<<"4\n";
						}
						else{
							cout<<"3\n";
						}
						break;
					}
				}
				break;
			}
		}
	}
}

signed main(){
	freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c;
	cin>>c>>n;
	for(int i=1,u,v;i<=n-1;i++){
		cin>>u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	for(int i=1;i<=n;i++){
		if(deg[i]>=n-1) rt=i;
	}
	cin>>m;
	switch(c){
		case 0:{
			solve1();
			break;
		}
		case 1:{
			solve1();
			break;
		}
		case 2:{
			break;
		}
		default:;
	}
	return 0;
}
