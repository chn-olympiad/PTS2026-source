#include<bits/stdc++.h>
#define INF 1e18
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define Rep(i,l,r) for(int i=l;i>=r;--i)
#define gc getchar()
using namespace std;
namespace fastIO{
	int read(){
		int x=0,f=1;
		char ch=gc;
		while(ch<'0'||ch>'9'){
			if(ch=='-') f=-1;
			ch=gc;
		}
		while(ch>='0'&&ch<='9'){
			x=x*10+ch-'0';
			ch=gc;
		}
		return x;
	}
}
using namespace fastIO;
int n,m;
int a[259],b[259];
bool sm(){
	rep(i,1,n){
		if(a[i]!=b[i]) return 0;
	}
	return 1;
}
bool ok(int x){
	deque<int> q;
	rep(i,1,n){
		q.push_back(a[i]);
	}
	rep(i,0,n-m-1){
		if((x>>i&1)){
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
		}
		else{
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}
	}
	rep(i,1,m){
		if(q.front()!=b[i]) return 0;
		q.pop_front();
	}
	return 1;
}
void solve_bf(){
	n=read(),m=read();
	rep(i,1,n){
		a[i]=read();
	}
	rep(i,1,m){
		b[i]=read();
	}
	int tot=n-m;
	if(tot==0&&sm()){
		cout<<"Yes\n"<<endl;
		return;
	}
	int mx=(1LL<<tot)-1;
	rep(i,0,mx){
		if(ok(i)){
			cout<<"Yes"<<endl;
			rep(j,0,tot-1){
				cout<<((i>>j&1)+1)<<" ";
			} 
			cout<<endl;
			return;
		}
	}
	cout<<"No"<<endl;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--){
	if(c>=3){
		n=read(),m=read();
		int sum=0;
		rep(i,1,n){
			a[i]=read();
			sum^=a[i];
		}
		rep(i,1,m){
			b[i]=read();
			sum^=b[i];
		}
		if(sum==0){
			cout<<"Yes"<<endl;
			rep(i,1,n-m){
				cout<<"1 ";
			}
			cout<<endl;
		}
		else cout<<"No"<<endl;
	}
	else{
		solve_bf();
	}
}
	return 0;
}
