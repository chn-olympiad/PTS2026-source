#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll c,T;

ll n,k;
string s;
char t[5005];
ll ans=0;
ll nas=1e17;
char ark[5005];
char ank[5005];
inline void dfs(ll dep,ll op,bool f1){
	t[dep]=char(op+'0');

	if(dep>=n){



		bool km=1;
		for(int i=1;i<=dep-n+1;i++){
			int r=n+i-1;
			for(int j=i;j<=r;j++){
				if(t[j]!=s[j-i+1]) {
					km=0;
					break;
				}
			}
			if(km==1) break;
		}
		if(km==1) f1=1;



		bool fd=1,fx=1;
		ll cnt=0;
		for(int len=1;len<=dep;len++){







		for(int i=1;i<=dep-len+1;i++){
			int r=len+i-1;
			if(len!=n)fd=0;
			else fd=1;
			fx=1;
			for(int j=i;j<=r;j++){



				if(t[j]!=s[j-i+1]) fd=0;
				if(t[j]>s[j-i+1]) {
					fx=0;
					break;
				}

			}
			if(fx==1&&fd==0||(fd==1&&len<n)){
				cnt++;
			}

		}
		}
		//
		//cout<<t<<'\n';
		//
		if(cnt==k&&f1==1){
			if(dep<=nas) {
				nas=dep;
				for(int i=1;i<=dep;i++){
					ark[i]=t[i];
				}
			}
			return ;
		}
	}
	if(dep==15) return ;

	dfs(dep+1,0,0);
	dfs(dep+1,1,0);

	return ;
}


int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;

		//for(int i=0;i<=20;i++) s[i]=char(1);
		cin>>s;
		ans=0;
		s=" "+s;

		if(c>=4&&c<=6){
			for(int i=1;i<=200;i++){
				ans=(i)*(i-1)/2;
				if(k%ans==0&&k/ans<=i){
				ll ed=k/ans;

				for(int j=1;j<=ed;j++){
					cout<<'1';
				}
				for(int j=ed+1;j<=i;j++){
					cout<<'0';
				}
				cout<<'\n';
				continue;
			}
			}
			cout<<"Impossible\n";


		}
		for(int i=0;i<=5002;i++) t[i]='0';
		nas=1e17;
		dfs(1,0,0);
		dfs(1,1,0);
		if(nas==1e17) cout<<"Impossible\n";
		else {
			for(int i=1;i<=nas;i++)cout<<ark[i];
			cout<<'\n';
		}
	}
	return 0;
}
