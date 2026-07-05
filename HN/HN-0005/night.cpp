#include<bits/stdc++.h>
using namespace std;
int n,tc,T,m;
namespace sub1{
	int b[255];
	bool fl;
	deque<int>a;
	vector<int>ans;
	void dfs(deque<int>c){
		if((int)c.size()==m){
			for(int i=1,x;i<=m;i++){
				x=c.front(),c.pop_front();
				if(x!=b[i])
					return;
			}
			cout<<"Yes\n";
			for(int x:ans)
				cout<<x<<' ';
			return cout<<'\n',fl=1,void();
		}
		int x=0,y=0;
		x=c.front(),c.pop_front(),y=c.front(),c.pop_front(),
		ans.emplace_back(1),c.emplace_back(x^y),dfs(c),
		ans.pop_back(),c.pop_back(),c.emplace_front(y),c.emplace_front(x);
		if(fl)
			return;
		x=c.back(),c.pop_back(),y=c.back(),c.pop_back(),
		ans.emplace_back(2),c.emplace_front(x^y),dfs(c),
		ans.pop_back(),c.pop_front(),c.emplace_back(y),c.emplace_back(x);
	}
	void solve(){
		a.clear(),ans.clear(),fl=0;
		for(int i=1,x;i<=n;i++)
			cin>>x,a.emplace_back(x);
		for(int i=1;i<=m;i++)
			cin>>b[i];
		dfs(a);
		if(!fl)
			cout<<"No\n";
	}
}
namespace sub2{
	void solve(){
		int x=0,y=0;
		for(int i=1,z;i<=n;i++)
			cin>>z,x^=z;
		cin>>y;
		if(x==y){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<'\n';
		}
		else
			cout<<"No\n";
	}
}
namespace sub3{
	int a[255],b[255],s[255];
	bool check(int l,int r,int o){
		if(!((r-l+1)%3)||(l-1)%3==(n-r)%3)
			return 0;
		int val=s[r]^s[l-1];
		if(val!=b[o])
			return 0;
		int c=(r-l+1)*(n-m)%3,st=(o?n-r:l-1)*(r-l+1)%3;
		return c==st;
	}
	void solve(){
		for(int i=1;i<=n;i++)
			cin>>a[i],s[i]=s[i-1]^a[i];
		cin>>b[0]>>b[1];
		for(int i=1;i<=n;i++)
			for(int j=i;j<=n;j++)
				if(check(i,j,0)||check(i,j,1)){
					cout<<"Yes\n";
					int p1=i-1,p2=n-j;
					while(p1+p2>1){
						// assert(p1!=p2);
						while(p1>=2)
							p1-=2,p2++,cout<<"1 ";
						while(p2>=2)
							p2-=2,p1++,cout<<"2 ";
					}
					if(p1)
						p1=0,p2=j-i+1;
					else
						p1=j-i+1,p2=0;
					while(p1+p2>1){
						// assert(p1!=p2);
						while(p1>=2)
							p1-=2,p2++,cout<<"1 ";
						while(p2>=2)
							p2-=2,p1++,cout<<"2 ";
					}
					cout<<'\n';
					return;
				}
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cin>>tc>>T;
	while(T--){
		cin>>n>>m;
		if(tc<=2)
			sub1::solve();
		else if(tc==3)
			sub2::solve();
		else if(tc<=6)
			sub3::solve();
	}
	return 0;
}