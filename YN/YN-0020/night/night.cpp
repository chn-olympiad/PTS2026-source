#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=508;
const int INF=0x3f3f3f3f;
int c,t,n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
		cin>>c>>t;
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int j=1;j<=m;j++)cin>>b[j];
			if(c==3){
				int sum=a[1];
				for(int i=2;i<=n;i++){
					sum=sum^a[i];
				}
				if(sum==b[1]){
					cout<<"Yes"<<endl;
					for(int i=1;i<n;i++)cout<<1<<" ";
					cout<<endl;
				}
				else cout<<"No"<<endl;
				continue;
			}
			else if(c>=4&&c<=6){
				for(int k=1;k<=n;k++){
					int l=a[1],r=a[n];
					for(int i=2;i<=k;i++)l=l^a[i];
					for(int i=n-1;i>=k;i--)r=r^a[i];
					if(b[1]==l&&b[2]==2){
						cout<<"Yes"<<endl;
						for(int i=1;i<=k-1;i++)cout<<1<<" ";
						for(int i=1;i<=n-k-1;i++)cout<<r<<" ";	
						cout<<endl;
					}
					else cout<<"No"<<endl;
				}
				continue;
			}
		}
		return 0;
}
