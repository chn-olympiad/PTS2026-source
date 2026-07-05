#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=209; 
ll n,k;
char s[N];
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++) cin>>s[i];
		bool success=false;
		if(n<=15){
			ll tot=0;
			for(int i=n;i<=15;i++){
				for(int j=0;j<(1<<i);j++){
					ll num=0;
					bool ok=0;
					for(int a=1;a<=i-n+1;a++){
						bool success=1;
						for(int b=a;b<=a+n-1;b++){
							if((j>>(b-1)&1)!=(s[b-a+1]-'0')){
								success=0;
								break;
							}
							if(success) ok=1;
						}
					}
					if(!ok) continue;
					for(int a=1;a<=i;a++){
						tot=0;
						for(int b=a;b<=i;b++){
							tot++;
							if(tot>n) break;
							if(s[tot]=='1'&&(!(j>>(b-1)&1))){
								num+=(i-b+1);
								break;
							}
							else if(s[tot]=='0'&&(j>>(b-1)&1)) break;
							else if(tot<n) num++;
						}
					}
					if(num==k){
						for(int a=1;a<=i;a++)
							cout<<(j>>(a-1)&1);
						cout<<endl;
						success=1;
						break;
					}
				}
				if(success) break;
			}
			if(!success) cout<<"Impossible\n";
			continue;
		}
		for(int i=n;i<=k;i++){
			if((n-1)*(2*i-n+2)/2==k){
				success=true;
				for(int j=1;j<=i;j++) cout<<"0";
				cout<<endl;
				break;
			}
		}
		if(!success) cout<<"Impossible\n";
	}
	return 0;
}
