#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,m,a;
string s;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(s=="0"){
			cout<<"Impossible"<<"\n";
			continue;
		}
		a=(n+2)*(n-1)/2;
		if(a>k){
			cout<<"Impossible"<<"\n";
			continue;
		}
		a=0;
		for(int i=0;i<n;i++){
			if(s[i]=='1')a=1;
		}
		if(a==0){
			if(n%2==0){
				int x=(2*k+n*n-3*n+2)/2/(n-1);
				while(x--)cout<<"0";
				cout<<"\n";
				continue;
			}else{
				int x=(2*k+n*n-3*n+2)/2/(n-1);
				int cnt=x-k;
				//cout<<cnt<<" "<<x<<" "<<k;
				while(x>0){
					cout<<"0";
					x--;
				}
				while(cnt>0){
					cout<<"1";
					cnt--;
				}
				cout<<"1000010\n";
				continue;
			}
		}
		if(a==k){
			cout<<s<<"\n";
			continue;
		}
		if(k%2==0){
			for(int i=1;i<=500;i++){
				if(i*(i+1)==2*(k+1)){
					m=i;
					break;
				}
			}
			m=m-n;
			while(m--)cout<<"0";
			cout<<s<<"\n";
		}
		else{
			for(int i=1;i<=500;i++){
				if(i*(i+1)<=2*(k+1)&&(i+1)*(i+2)>=2*(k+1)){
					m=i+1;
					//cout<<m<<" "<<i<<"\n";
					break;
				}
			}
			if(m==n+1){
				cout<<"0"<<s<<"\n";
				continue;
			}
			int sum=(2*m-n+1)*n/2;
			//cout<<m<<" "<<sum<<"bbbbbbb"<<"\n";
			if(sum==k){
				m=m-n;
				while(m--){
					cout<<"0";
				}
				cout<<s<<"\n";
				continue;
			}
			if(sum>k){
				int cnt=sum-k;
				m=m-n-cnt;
				while(m--)cout<<"0";
				while(cnt--)cout<<"1";
				cout<<s<<"\n";
				continue;
			}
		}
		a=0;
		for(int i=0;i<n;i++){
			if(s[i]=='0')a=1;
		}
		if(a==0){
			int x=(2*k+n*n-3*n+2)/2/(n-1);
				while(x--)cout<<"0";
				cout<<"\n";
				continue;
		}
	}
	return 0;
}