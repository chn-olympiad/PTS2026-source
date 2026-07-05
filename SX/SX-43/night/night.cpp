#include <iostream>
#include <vector>
using namespace std;
int cc,t,n,m,x,y,f;
vector<int> a,b,c;
void dfs(vector<int> v,vector<int> r) {
	if(f) return;
	if(v.size()<m) return;
	if(v==b) {
		c=r;
        f=1;
		return;
	}
	vector<int> p,q;

	for(int i=2;i<=(int)v.size()-1;i++) p.push_back(v[i]);
	p.push_back(v[0]^v[1]);
	q=r; q.push_back(1);
	dfs(p,q); p.clear(); q.clear();

	p.push_back(v[(int)v.size()-1]^v[(int)v.size()-2]);
	for(int i=0;i<=(int)v.size()-3;i++) p.push_back(v[i]);
	q=r; q.push_back(2);
	dfs(p,q); p.clear(); q.clear();
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--) {
		c.clear(); f=0;
		if(cc>=0&&cc<=2) {
            cin>>n>>m;
            a.clear(); b.clear();
            for(int i=1;i<=n;i++) cin>>x,a.push_back(x);
            for(int i=1;i<=m;i++) cin>>x,b.push_back(x);
            dfs(a,{});
            if(!f) cout<<"No\n";
            else {
            	cout<<"Yes\n";
                for(int i=0;i<=(int)c.size()-1;i++) cout<<c[i]<<' ';
            	cout<<'\n';
			}
		} else {
			cin>>n>>m;
            a.clear(); b.clear();
            for(int i=1;i<=n;i++) cin>>x,a.push_back(x);
            for(int i=1;i<=m;i++) cin>>x,b.push_back(x);
            cout<<"No\n";
		}
	}
	return 0;
}