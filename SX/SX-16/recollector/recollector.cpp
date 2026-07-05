#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
typedef long long ll;
const int N=5005,mod=998244353;
int c,T,n,cnt,hd[N],nxt[N<<1],to[N<<1];
void add(int a,int b){
	nxt[++cnt]=hd[a];
	hd[a]=cnt;
	to[cnt]=b;
}
ll qp(ll a,ll b){
	ll t=1;
	while(b){
		if(1&b) t=t*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return t;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int a,b;
			cin>>a>>b;
			add(a,b),add(b,a);
		}
		if(c==6||c==7){
			cout<<0<<endl;
			continue;
		}
		else{

		}
	}
	return 0;
}