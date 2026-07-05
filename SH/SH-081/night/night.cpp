#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define cll const ll
#define rep(i,a,b) for(ll i=a;i<=b;++i)
#define Rep(i,a,b) for(ll i=b;i>=a;--i)
#define Set(a,b) memset(a,b,sizeof(a))
#define Cpy(a,b) memcpy(a,b,sizeof(b))
#define all(x) x.begin(),x.end()
using namespace std;
bool _St; cll N=260;
ll c,n,m,a[N],b[N],ap[N];
namespace BF{
	deque<ll> dq;
	void solveBF(){
		ll nSt=(1<<(n-m));
		rep(i,1,n)ap[i]=a[i];
		rep(i,0,nSt-1){
			rep(i,1,n)dq.push_back(a[i]);
			rep(j,1,n-m){
				if(i>>(j-1)&1){
					ll x=dq.front(); dq.pop_front();
					ll y=dq.front(); dq.pop_front();
					dq.push_back(x^y);
				}else{
					ll x=dq.back(); dq.pop_back();
					ll y=dq.back(); dq.pop_back();
					dq.push_front(x^y);
				}
			}
			bool ok=1;
			rep(j,1,m){
				if(dq.front()!=b[j])ok=0;
				dq.pop_front();
			}
			if(ok){
				cout<<"Yes"<<endl;
				rep(j,1,n-m)cout<<(2-(i>>(j-1)&1))<<" "; cout<<endl;
				return;
			}
		}
		cout<<"No"<<endl;
	}
}
void solveM1(){ 
	rep(i,1,n)b[1]^=a[i];
	if(b[1])cout<<"No"<<endl;
	else{
		cout<<"Yes"<<endl;
		rep(i,1,n-m)cout<<"1 ";cout<<endl;
	}
}
void work(){
	cin>>n>>m; rep(i,1,n)cin>>a[i]; rep(i,1,m)cin>>b[i];
	if(c<=2)BF::solveBF();
	else if(c==3)solveM1();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll T;cin>>c>>T;
	while(T--)work();
	return 0;
}
