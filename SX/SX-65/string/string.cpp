#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e9;
ll c,t,n,k;
string s;
bool check(ll x) {
	ll sum=0,cnt=x;
	for(ll i=1; i<s.size(); i++) {
		sum+=cnt;
		cnt--;
	}
	if(sum>=k) return 1;
    else return 0;
}
bool check2(ll x) {
    ll sum=0,cnt=x;
	for(ll i=1; i<s.size(); i++) {
		sum+=cnt;
		cnt--;
	}
	if(sum==k) return 1;
    else return 0;
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--) {
    	cin>>n>>k;
    	ll l=1,r=N;
    	while(l<=r) {
    		ll mid=(l+r)/2;
    		if(check(mid)) r=mid-1;
    		else l=mid+1;
		}
		if(r==0 || check(l)) cout<<"Impossible\n";
		else {
			for(ll i=1; i<=l; i++) cout<<0;
			cout<<"\n";
		}
	}

    return 0;
}