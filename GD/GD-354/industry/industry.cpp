#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,q;
vector<int> g[N];
int C(int x,int y,int rt){
	if(x==y) return 1;
	if(x!=rt&&y!=rt) return 3;
	return 2;
}
void work(int rt){
	cin>>q;
	int Cc=0;
	while(q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		Cc++;
//		if(Cc==28) cerr<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<r<<'\n';//97658 
		vector<int>X,Y;
		if(ox==0)X.push_back(s);
		else{
			if(s==t) X.push_back(s);
			else if(s==rt||t==rt){
				X.push_back(s);X.push_back(t);
			}else{
				X.push_back(s);X.push_back(t);X.push_back(rt);
			}
		}if(oy==0)Y.push_back(t);
		else{
			if(s==t) Y.push_back(s);
			else if(s==rt||t==rt){
				Y.push_back(s);Y.push_back(t);
			}else{
				Y.push_back(s);Y.push_back(t);Y.push_back(rt);
			}
		}
		int ans=0;
		for(auto u:X){
			for(auto v:Y){
				ans+=(C(u,v,rt)<=r);
			}
		}
		cout<<ans<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}int fl=0;
	for(int i=1;i<=n;i++){
		if((int)g[i].size()==n-1){
			fl=i;break;
		}
	}
	if(fl){//以 fl 为根的菊花 
		work(fl);
	}return 0;
}
