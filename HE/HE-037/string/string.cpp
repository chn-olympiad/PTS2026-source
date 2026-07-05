#include<bits/stdc++.h>
using namespace std;
string s;
int c,t,n,k;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c>=4&&c<=6){
			int p=(n+1)*n/2;
			if(p>k){
				cout<<"Impossible\n";
				continue;
			}
			n--; 
			int x=2*k+n*n-n;
			if(x%(2*n)) x=x/(2*n)+1;
			else x=x/(2*n);
			//cout<<x<<endl;
			int cnt=(x+x-n+1)*n/2-k;
			for(int i=1;i<=x-cnt;i++) cout<<'0';
			for(int i=x-cnt+1;i<=x;i++) cout<<'1';
			cout<<'\n';
		}
	}
//	cout<<(337+337-6+1)*6/2;
//	cout<<(402+402-6+1)*6/2;
	//cout<<47*23;
}
