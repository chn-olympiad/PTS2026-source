#include<bits/stdc++.h>
#define int long long 
using namespace std;
int c,T,n,k;
string s,t,ans;
void solve(){
	scanf("%lld%lld",&n,&k);
	cin>>s;
	for(int len=1;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			int cnt=0,pd=false,ppd=false;
			ans.clear();
			for(int l=0;l<len;l++){
				t.clear(); 
				ans+='0'+((i>>l)&1);
				for(int r=l;r<len;r++){
					t+=((i>>r)&1)+'0';
					if(t<s) cnt++;
					if(s==t) pd=true;
				} 
			}
			if(cnt==k&&pd){
				cout<<ans<<endl;
				return; 
			} 
		}
	}
	puts("Impossible");
	
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--) solve();
	return 0;
}
