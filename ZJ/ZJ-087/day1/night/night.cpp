#include <bits/stdc++.h>
using namespace std;

namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	typedef long long ll;
	const int N=255;
	int n,m,q,a[N],b[N],op[N];
	inline int gb(int x,int i){return (x>>i)&1;}
	deque<int>t;
	bool check(){
		deque<int>().swap(t);
		rep(i,1,n)t.push_back(a[i]);
		rep(i,1,q){
			if(op[i]){
				int a1=t.back();t.pop_back();
				int a2=t.back();t.pop_back();
				t.push_front(a1^a2);
			}else{
				int a1=t.front();t.pop_front();
				int a2=t.front();t.pop_front();
				t.push_back(a1^a2);
			}
		}
		rep(i,1,m){
			if(t.front()!=b[i])return 0;
			t.pop_front();
		}
		return 1;
	}
	void run1(){
		cin>>n>>m;
		q=n-m;
		rep(i,1,n)cin>>a[i];
		rep(i,1,m)cin>>b[i];
		req(s,0,1<<q){
			req(i,0,q)op[i+1]=gb(s,i);//0:del L ins R
			if(check()){
				cout<<"Yes\n";
				rep(i,1,q)cout<<op[i]+1<<' ';
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
	void run3(){
		cin>>n>>m;
		q=n-m;
		int x=0;
		rep(i,1,n)cin>>a[i],x^=a[i];
		rep(i,1,m)cin>>b[i];
		if(b[1]==x){
			cout<<"Yes\n";
			rep(i,1,q)cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	void run7(){
		cin>>n>>m;
		q=n-m;
		rep(i,1,n)cin>>a[i];
		rep(i,1,m)cin>>b[i];
		vector<int>v;v.clear();
		int p=n,len=0,now=0;
		per(i,m,4){
			if(p==i){
				if(a[p--]!=b[i]){cout<<"No\n";return;}
			}
			while(now!=b[i] || (len-1)%3!=0 || len==1){
				if(p<i){cout<<"No\n";return;}
				len++,now^=a[p--];
			}
			v.pb(len);
			len=now=0;
		}
		cout<<"Yes\n";
		int t;
		for(auto i:v){
			t=(i-1)/3-1;
			while(t--)cout<<"2 2 1 ";
			cout<<"2 2 ";
		}
		t=v.size();
		while(t--)cout<<"1 ";
		cout<<'\n';
	}
	int main(){
		int c,T;cin>>c>>T;
		while(T--){
			if(c==1||c==2)run1();
			else if(c==3)run3();
			else if(c>=7&&c<=11)run7();//B
		}
		return 0;
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	zyc::main();
	
	return 0;
}
