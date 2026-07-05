#include <bits/stdc++.h>
using namespace std;

namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	typedef long long ll;
	const int N=210,V=2e5+10;
	int n,k;
	char str[N];
	int s[N],a[V];
	int cmp(int l,int r){
		int len=r-l+1;
		rep(i,l,min(r,l+n-1)){
			if(a[i]>s[i-l+1])return 0;
			if(a[i]<s[i-l+1])return 1;
		}
		if(n<=len)return 0;
		return 1;
	}
	bool check(int len){
		//1: substr
		bool f=0,x=0;
		per(p,len-n+1,1){
			if(f)break;
			x=1;
			rep(i,1,n){
				if(s[i]!=a[p+i-1]){x=0;break;}
			}
			f=x;
		}
		if(!f)return 0;
		//2: k
		int cnt=0;
		rep(l,1,len){
			rep(r,l,len){
				cnt+=cmp(l,r);
			}
		}
		return (cnt==k);
	}
	void run1(){
		cin>>n>>k>>(str+1);
		rep(i,1,n)s[i]=str[i]-'0';
		rep(len,n,15){
			req(x,0,1<<len){
				req(i,0,len)a[i+1]=(x>>i)&1;
				if(check(len)){
					rep(i,1,len)cout<<a[i];
					cout<<'\n';return;
				}
			}
		}
		cout<<"Impossible\n";
	}
	void run4(){
		cin>>n>>k>>(str+1);
		rep(i,1,n)s[i]=str[i]-'0';
		int len=n,now=n;
		rep(i,1,len)a[i]=0;
		k-=(2+n)*(n-1)/2;
		if(k<0){
			cout<<"Impossible\n";
			return;
		}
		while(k){
			if(now>=n-1){
				if(k>=n-1){
					k-=(n-1),now++,a[++len]=0;
					continue;
				}
			}else{
				if(k>=now+1){
					k-=(now+1),now++,a[++len]=0;
					continue;
				}
			}
			now=0,a[++len]=1;
		}
		rep(i,1,len)cout<<a[i];
		cout<<'\n';
	}
	int main(){
		int c,T;cin>>c>>T;
		while(T--){
			if(c>=1 && c<=3)run1();
			else if(c>=4 && c<=6)run4();
		}
		return 0;
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	zyc::main();
	
	return 0;
}
