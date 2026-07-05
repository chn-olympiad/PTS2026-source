#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,k;
char s[205];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		int cnt1=0,cnt0=0;
		int zxc=0;
		cin>>n>>k;
		if(n==0||k==0)continue;
		for(int i=1;i<=n;i++){
			cin>>s[i];
			if(s[i]=='0')cnt0++;
			else cnt1++;
		}
		if(n==1&&s[1]=='0')
			cout<<"Impossible"<<endl;
		else if(cnt1==0){
			int zxc=(n+1)*n/2-1;
			if(k<zxc){
				cout<<"Impossible"<<endl;
				continue;
			}
			if((k-zxc)%(n-1)==0){
				for(int i=1;i<=n+(k-zxc)/(n-1);i++)cout<<0;
				cout<<endl;
			}
			else{
				for(int i=1;i<=n+(k-zxc)/(n-1);i++)cout<<s[1];
				for(int i=1;i<=(k-zxc)%(n-1);i++)cout<<10;
				cout<<endl;
			}
		}
	}
	return 0;
}