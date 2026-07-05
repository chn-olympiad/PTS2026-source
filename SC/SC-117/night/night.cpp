#include<bits/stdc++.h>
#define int long long
using namespace std;const int N=252;
int n,m,a[N],b[N],c[N];
signed main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _C,_T;cin>>_C>>_T;
	while(_T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int R=0;
			for(int i=1;i<=n;i++)R^=a[i];
			if(R!=b[1])cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<"\n";
			}
			continue;
		}
		if(n-m<=16){
			bool Flag=0;
			for(int i=0;i<(1<<(n-m));i++){
				for(int j=1;j<=n;j++)c[j+n]=a[j];
				int L=n+1,R=2*n;
				for(int j=0;j<n-m;j++)(!((i>>j)&1)?(c[R+1]=(c[L]^c[L+1]),L+=2,R++):(c[L-1]=(c[R]^c[R-1]),R-=2,L--));
				bool flag=1;
				for(int i=1;i<=m;i++)if(b[i]!=c[i+L-1]){flag=0;break;}
				if(flag){
					Flag=1,cout<<"Yes\n";
					for(int j=1;j<=n-m;j++)cout<<((i>>(j-1))&1)+1<<" ";
					cout<<"\n";break;
				}
			}
			if(!Flag)cout<<"No\n";
		}
		else{
			int R1=0,R2=0;
			for(int i=1;i<=n;i++)R1^=a[i];
			for(int i=1;i<=n;i++)R2^=a[i];
			if(R1!=R2)cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}
		}
	}
	return 0;
}