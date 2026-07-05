#include<bits/stdc++.h>
using namespace std;

int c,T;
int n,k;
string s,t;
long long ans;

int main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	cin>>c>>T;
	
	while(T--){
		ans=0;
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=n;i++){
			ans+=i;
		}
		ans-=1;
		//cout<<ans<<"\n";
		if(ans>k || s=="0"){
			cout<<"Impossible"<<"\n";
			continue;
		}
		if(ans==k){
			cout<<s<<"\n";
			continue;
		}
		if(ans<k){
			t=s;
			int t1=0;
			bool f=1;
			for(int i=0;i<n;i++){
				if(s[i]=='1') t1++;
				else break;
			}
			for(int i=0;i<n;i++){
				if(s[i]=='1'){
					f=0;
					break;
				}
			}
			if(f){
				while(1){
					if(ans+n-1<=k) {
						ans+=n-1;
						t='0'+t;
					}
					else break;
				}
				if(ans==k) {
					cout<<t<<"\n";
					continue;
				}
				while(ans<k){
					int tt=0;
					t='1'+t;
					tt=1;
					while(1){
						if(ans+tt<=k) {
							ans+=tt;
							t='0'+t;
							tt++;
						}
						else break;
					}
				}
				cout<<t<<"\n";
			}
			if(t1==n){
				int cd=n+1;
				while(ans<k){
					if(ans+cd<=k){
						t='0'+t;
						ans+=cd;
						cd++;
					}
					else break;
				}
				while(ans<k){
					if(ans+n<=k){
						t+='1';
						ans+=n;
					}
					else break;
				}
				while(ans<k){
					cd=1;
					t='1'+t;
					while(1){
						if(ans+cd<=k){
							ans+=cd;
							t='0'+t;
							cd++;
						}
						else break;
					}
				}
				cout<<t<<"\n";
			}
			
		}
	}
	
	return 0;
} 
