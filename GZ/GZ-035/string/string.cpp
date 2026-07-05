//余诗琪 GZ-035 贵阳市第三实验中学 
#include<bits/stdc++.h>
using namespace std;
const int mx=1e5+5;
#define ll long long
int n,k,c,t;
string s;
int main(){
	freopen("r","string.in",stdin);
	freopen("w","string.out",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c<=6&&c>=4){
			for(int i=2;i<=n;i++)k-=i;
			if(k%(n-1)==0)
			for(int i=1;i<=n+k/(n-1);i++) cout<<0;
			else cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
