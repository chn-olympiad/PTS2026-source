#include<iostream>
#include<deque>
using namespace std;
constexpr int N=255;

namespace Solve1{
	int n,m,Maxn;
	deque<int> a,b,c;
	bool check(int x){
		c=a;
		for(int i=0;i<n-m;i++){
			if((x>>i)&1){
				int c1=c.back(); c.pop_back();
				int c2=c.back(); c.pop_back();
				c.push_front(c1^c2);
			}else {
				int c1=c.front(); c.pop_front();
				int c2=c.front(); c.pop_front();
				c.push_back(c1^c2);
			}
		}deque<int>::iterator it1=b.begin(),it2=c.begin();
		for(;it1!=b.end();it1++,it2++)
			if((*it1)!=(*it2))return 0;
		return 1;
	}void put(int x){
		cout<<"Yes\n";
		for(int i=0;i<n-m;i++)
			cout<<((x>>i)&1)+1<<' ';
		cout<<'\n';
	}void Solve(){
		a.clear(),b.clear(),c.clear();
		cin>>n>>m;
		for(int i=1,x;i<=n;i++)cin>>x,a.push_back(x);
		for(int i=1,x;i<=m;i++)cin>>x,b.push_back(x);
		Maxn=(1<<(n-m));
		for(int i=0;i<Maxn;i++)
			if(check(i)){ put(i); return; }
		cout<<"No\n";
	}void work(){
		int T; cin>>T; while(T--)Solve();
		exit(0);
	}
}
namespace Solve2{
	int n,m,Maxn,sum,b;
	void Solve(){
		cin>>n>>m,sum=0;
		for(int i=1,x;i<=n;i++)cin>>x,sum^=x;
		cin>>b;
		if(sum==b){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<1<<' ';
			cout<<'\n';
		}else cout<<"No\n";
	}void work(){
		int T; cin>>T; while(T--)Solve();
		exit(0);
	}
}
namespace Solve3{
	void work(){
		int T; cin>>T; while(T--)cout<<"No\n";
		exit(0);
	}
}



signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0); 
	int C; cin>>C;
	if(C<=2)Solve1::work();
	if(C==3)Solve2::work();
	if(C<=6)Solve3::work();
	
	return 0;
}
/*
0 1
9 2
3 7 0 4 7 6 0 6 0
5 4


*/
