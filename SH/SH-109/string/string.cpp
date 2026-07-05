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
const int N=3009;
int c,t,n,k;
int a[N],b[N];
bool sm(int l,int r){
	if(r-l+1!=n) return 0;
	rep(i,l,r){
		if(b[i]!=a[i-l+1]) return 0;
	}
	return 1;
}
bool bg(int l,int r){
	if(sm(l,r)) return 0;
	rep(i,0,n-1){
		if(l+i>r) return 1;
		if(b[l+i]<a[i+1]) return 1;
		if(b[l+i]>a[i+1]) return 0;
	}
	return 0;
}

bool ok(int w){
	int cnt=0;
	bool flag=0;
	rep(l,1,w){
		rep(r,l,w){
			cnt+=bg(l,r);
		///	if(bg(l,r)&&(b[1]==1&&b[2]==0)) cout<<l<<" "<<r<<endl;
			if(sm(l,r)) flag=1;
		}
	}
	//if(b[1]==1&&b[2]==0) cout<<cnt<<"fjsldk\n";
	return cnt==k&&flag;
}
int dfs(int x,int l){
	if(x==(l+1)) return ok(l);
	b[x]=0;
	if(dfs(x+1,l)) return 1;
	b[x]=1;
	return dfs(x+1,l);
}
void solve_bf(){
	cin>>n>>k;
	string s;
	cin>>s;
	rep(i,0,n-1){
		a[i+1]=s[i]-'0';
	}
	rep(i,n,15){
		if(dfs(1,i)){
			rep(j,1,i){
				cout<<b[j];
			}
			cout<<endl;
			return;
		}
	}
	cout<<"Impossible"<<endl;
}	
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		if(c<=3) solve_bf();
	}
	return 0;
}
