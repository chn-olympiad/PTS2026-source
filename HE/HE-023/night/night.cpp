#include<bits/stdc++.h>
using namespace std;

const int N=300;
int c,T;
int n,m;
long long a[N],b[N];

int main(){
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	cin>>c>>T;
	
	while(T--){
		long long ans1=0,ans2=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		
		for(int i=1;i<=n;i++) ans1^=a[i];
		for(int i=1;i<=m;i++) ans2^=b[i];
		
		if(ans1==ans2){
			if(m==1){
				cout<<"Yes"<<"\n";
				for(int i=1;i<=n-m;i++) cout<<1;
				cout<<"\n";
			}
			else if(n==m){
				bool f=1;
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]) f=0;
				}
				if(f) {
					cout<<"Yes"<<"\n";
					cout<<"\n";
				}
				else cout<<"No"<<"\n";
			}
			else cout<<"Yes"<<"\n",cout<<"\n";
		}
		else cout<<"No"<<"\n";
	}
	
	return 0;
} 
