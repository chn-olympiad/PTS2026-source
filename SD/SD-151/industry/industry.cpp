#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1e5+5;
int c,n,m;
vector<int>vc[N];
namespace sol1{
	int in[N],ctr;
	void sol(){
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;in[u]++,in[v]++;
			vc[u].push_back(v);
			vc[v].push_back(u);
			if(in[u]>1)ctr=u;
			if(in[v]>1)ctr=v;
		}
		cin>>m;
		while(m--){
			int x,y,ox,oy,r;
			cin>>x>>y>>ox>>oy>>r;
			if(x==y)cout<<1<<'\n';
			else if(oy==0&&ox==0){
				if(x!=ctr&&y!=ctr){
					cout<<(3<=r)<<'\n';
				}
				else if(x==ctr){
					cout<<(2<=r)<<'\n';
				}
				else cout<<(2<=r)<<'\n';
			}
			else if(oy==0){
				if(x==ctr){
					cout<<1+(2<=r)<<'\n';
				}
				else if(x!=ctr&&y!=ctr){
					cout<<1+(2<=r)+(3<=r)<<'\n';
				}
				else{
					cout<<1+(2<=r)<<'\n';
				}
			}
			else if(ox==0){
				if(x==ctr){
					cout<<1+(2<=r)<<'\n';
				}
				else if(y==ctr){
					cout<<(2<=r)+1<<'\n';
				}
				else{
					cout<<1+(2<=r)+(3<=r)<<'\n';
				}
			}
			else{
				if(x==ctr||y==ctr){
					cout<<2+(2<=r)*2<<'\n';
				}
				else{
					cout<<3+4*(2<=r)+2*(3<=r)<<'\n';
				}
			}
		}
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	if(c==1)sol1::sol();
	
	return 0;
}

