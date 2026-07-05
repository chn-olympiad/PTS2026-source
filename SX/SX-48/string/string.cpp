#include<bits/stdc++.h>
using namespace std;
char s[205];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,k;
		long long ans=0ll;
		cin>>n>>k>>s+1;
		for(int i=1;i<=n;i++){
			ans+=n-i+1;
		}
		if(n==1&&s[n]=='0'){
			cout<<"Impossible"<<"\n";
			continue;
		}
		else{
			for(int i=1;i<=ceil((k-ans)/n);i++)cout<<"0";
			for(int i=1;i<=n;i++)cout<<s[i];
			cout<<"\n";
		}
	}
	return 0;
}
