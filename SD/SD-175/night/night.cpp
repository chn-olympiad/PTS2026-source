#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdlib>
#include <bitset>
#include <queue>
#include <stack>
#define ll long long
#define ull unsigned long long
#define uint unsigned int
#define ld long double
#define FOR(i,m,n) for(long long i=m;i<=n;i++)
#define FRO(i,m,n) for(long long i=m;i>=n;i--)
#define pll pair<long long,long long>
using namespace std;
const ll N=3e5+5;
ll a[N],b[N];
deque<ll>c;
ll n,m;
stack<ll>s;
bool dfs(ll len){
//	cout<<c.front()<<endl;
//	queue<ll>q;
//	while(!c.empty()){
//		q.push(c.front());
//		cout<<c.front()<<" ";c.pop_front();
//	} 
//	cout<<endl;
//	while(!q.empty()){
//		c.push_back(q.front());q.pop();
//	}
	if(len==m){
//		cout<<"!"<<endl;
		FOR(i,1,m){
//			cout<<"! "<<i<<" ";
			if(b[i]==c.front()){
				c.pop_front();
			}
			else {
				FRO(j,i-1,1)
					c.push_front(b[j]);
				return 0;
			}
		}
		return 1;
	}
	ll x=c.front();c.pop_front();
	ll y=c.front();c.pop_front();
	s.push(1); 
	c.push_back(x^y);
	if(dfs(len-1))return 1;
	s.pop();
	c.pop_back();
	c.push_front(y);c.push_front(x);
	x=c.back();c.pop_back();
	y=c.back();c.pop_back();
	s.push(2); 
	c.push_front(x^y);
	if(dfs(len-1))return 1;
	s.pop();
	c.pop_front();
	c.push_back(y);c.push_back(x);
	return 0;
}
void solveA(){
	cin>>n>>m;
	ll suma=0,sumb=0;
	c.clear();
	FOR(i,1,n)cin>>a[i],suma^=a[i],c.push_back(a[i]);
	FOR(i,1,m)cin>>b[i],sumb^=b[i];
	if(suma!=sumb)cout<<"No\n";
	if(m==1){
		cout<<"Yes\n";
		FOR(i,1,n-m)cout<<"1 ";
		cout<<"\n";
		return ;
	}
	if(dfs(n)){
		cout<<"Yes\n";
		stack<ll>tmp; 
		while(!s.empty()){
			tmp.push(s.top());
			s.pop();
		}
		while(!tmp.empty()){
			cout<<tmp.top()<<" ";
			tmp.pop();
		}
		cout<<"\n";
	}
	else cout<<"No\n";
}



int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	ll c,_;
	cin>>c>>_;
	while(_--)solveA();

	return 0;
}






