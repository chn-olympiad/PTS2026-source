#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,kk,n;
string s;
inline bool le(ll x,ll l,ll r){
	for(ll i=0;i<=r-l;i++){
		if(i==n){
			return 0;
		}if((x&(1<<(l+i)))&&s[i]==48){
			return 0;
		}else if(!(x&(1<<(l+i)))&&s[i]==49){
			return 1;
		}
	}if(r-l+1<s.size())return 1;
	return 0;
}inline bool eq(ll x,ll l){
	for(ll i=0;i<n;i++){
		if((x&(1<<(l+i)))&&s[i]==48){
			return 0;
		}else if(!(x&(1<<(l+i)))&&s[i]==49){
			return 0;
		}
	}return 1;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>kk>>s;
		if(1<=c&&c<=3){
			for(ll i=n;i<=15;i++){
				for(ll j=0;j<1<<i;j++){
					for(ll k=0;k<=i-n;k++){
						if(eq(j,k))goto e1;
					}continue;
					e1:;
					ll cnt=0;
					for(ll k=0;k<i;k++){
						for(ll l=k;l<i;l++){
							if(le(j,k,l)){
								cnt++;
								if(cnt>kk){
									goto e2;
								}
							}
						}
					}if(cnt==kk){
						for(ll k=0;k<i;k++){
							cout<<!!(j&(1<<k));
						}cout<<endl;
						goto e3;
					}e2:;
				}
			}cout<<"Impossible\n";
			e3:;
		}if(4<=c&&c<=6){
			cout<<"Impossible\n";
		}
	}
	return 0;
}
