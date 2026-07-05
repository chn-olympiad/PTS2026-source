#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m;
int a[505];
int b[505];
signed main(){
	srand(time(0));
    ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=t;i++){
		int n,m;
		cin>>n>>m;
		int sum1=0,sum2=0; 
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sum1^=a[i]; 
		}
		bool flag=1;
		for(int i=1;i<=m;i++){
			cin>>b[i];
			sum2^=b[i]; 
			if(a[i]!=b[i]){
				flag=0;
			} 
		}
		if(flag==1&&n==m){
			cout<<"Yes\n\n";
			continue;
		}
		if(sum1==sum2){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<rand()%2+1<<' ';
			cout<<'\n'; 
		} else{
			cout<<"No\n";
		}
	}
    return 0;
}


