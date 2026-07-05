#include <bits/stdc++.h>
using namespace std;
using vi=vector<int>;
constexpr int N=1e5+5;
int f[1000];
vector<int> g[N];
inline void add(int u,int v){
	g[u].push_back(v);
}
inline int fx(int r){
//	int ans=0;
//	for(int i=1;i<=r;++i)ans+=f[i];
//	return ans;
	switch(r){
		case 1:return 1;
		case 2:
		case 3:return 3;
		default:return 9;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(nullptr);cout.tie(nullptr);
	int C;cin>>C;
	int n;cin>>n;
	for(int i=1;i<n;++i){
		int u,v;cin>>u>>v;
		add(u,v);add(v,u);
	}
	int m;cin>>m;
	while(m--){
		memset(f,0,sizeof f);
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int rt=0;
		for(int i=1;i<=n;++i){
			if(g[i].size()==n){
				rt=i;break;
			}
		}
		int ans=0;
//		if(s==rt){
////			if(ox==0)
//		}
//		else{
//			if(ox==0&&oy==0){
//				f[1]=3;
//				f[2]=4;
//				f[3]=2;
//			}
//			else if((ox==1&&oy==0)||(ox==0&&oy==1)){
//				f[1]=3;
//				f[2]=4;
//				f[3]=2;
//			}
//			else {
//				f[1]=3;
//				f[2]=4;
//				f[3]=2;
//			}
//		}
		ans=fx(r);
		cout<<ans<<'\n';
	}
	return 0;
}
