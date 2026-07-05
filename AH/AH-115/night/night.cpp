#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define all(vc) vc.begin(),vc.end()
#define SZ(vc) (int)(vc.size())
#define pb push_back
#define ll long long
#define fi first
#define se second
using namespace std;
const int N=255;
int c,T;
int n,m,a[N],b[N];
deque<int>q;
bool ok[N];
int pre[N],suf[N];
void brutecase(){
	int tim=n-m;
	rep(i,0,(1<<tim)-1){
		rep(i,1,n)q.push_back(a[i]);
		int x,y;
		rep(j,0,tim-1){
			if(i>>j&1){
				x=q.back(),q.pop_back();
				y=q.back(),q.pop_back();
				q.push_front(x^y);
			}else{
				x=q.front();q.pop_front();
				y=q.front();q.pop_front();
				q.push_back(x^y);
			}
		}
		bool flag=1;
		rep(i,1,m){
			flag&=(b[i]==q.front());
			q.pop_front();
		}
		if(flag){
			cout<<"Yes\n";
			rep(j,0,tim-1)cout<<(i>>j&1)+1<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
void meqonecase(){
	cout<<"Yes\n";
	rep(i,1,n-m)cout<<1<<' ';
	cout<<'\n';
}
void meqtwocase(){
	if(m==1) {meqonecase();return;}
	rep(i,1,n)pre[i]=(pre[i-1]^a[i]);
	suf[n+1]=0;
	per(i,n,1)suf[i]=(suf[i+1]^a[i]);
	rep(i,0,n)rep(j,i+2,n+1){
		int v=(pre[i]^suf[j]);
		if((v==b[1]||v==b[2])&&(j-i-1)%3&&(i-(n-j+1))%3){
			cout<<"Yes\n";
			rep(k,1,n-m)cout<<1<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
void solve(){
	cin>>n>>m;
	int xa=0,xb=0;
	rep(i,1,n)cin>>a[i],xa^=a[i];
	rep(i,1,m)cin>>b[i],xb^=b[i];
	if(n==m){
		bool flag=1;
		rep(i,1,n)flag&=a[i]==b[i];
		if(flag){
			cout<<"Yes\n\n";
		}else cout<<"No\n";
		return;
	}
	if(xa!=xb){
		cout<<"No\n";
		return;
	}else{
		if(c<=2)brutecase();
		else if(c<=3)meqonecase();
		else meqtwocase();
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
