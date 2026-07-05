#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=;
int id,T,n;
inline ll read(){
	ll x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0' || ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
inline void solve(){
	
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	id=read(),T=read();
	while(T--) solve();
	return 0;
}
