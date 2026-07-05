#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
	ll c=0,f=1; char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		c=(c<<1)+(c<<3)+(ch^48);
		ch=getchar();
	}
	return c*f;
}
inline void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar('0'+x%10);
}
ll c,T;
ll n,k;
string s;
string t;
bool flag;
void dfs(ll p,ll lmt){
	if(p==lmt+1){
		ll cur=0;
		// cout<<"t"<<t<<endl;
		bool tag=0;
		for(ll l=0;l<lmt;l++){
			for(ll r=l;r<lmt;r++){
				string x=t.substr(l,r-l+1);
				// cout<<l<<" "<<r<<" "<<x<<" "<<s<<endl;
				if(x<s){
					// cout<<x<<" "<<s<<endl;
					cur++;
				}
				if(x==s) tag=1;
			}
		}
		if((cur==k)&&tag){
			flag=1;
			cout<<t<<"\n";
		}
		return;
	}
	string tmp=t;
	t+="0";
	dfs(p+1,lmt);
	if(flag) return;
	t=tmp;
	t+="1";
	dfs(p+1,lmt);
	if(flag) return;
	t=tmp;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	flag=0;
	for(ll i=1;i<=15;i++){
		t="";
		dfs(1,i);
		if(flag) return;
	}
	cout<<"Impossible\n";
	// cout<<"---"<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		solve();
	}
	return 0;
}