#include<bits/stdc++.h>
using namespace std;
const int MAXN=2005;
bool b[MAXN];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c>=4&&c<=6){
		while(t--){
			int n,k;
			cin>>n>>k;
			for(int i=1;i<=n;i++){
				cin>>b[i];
			}
			int m=0;
			swap(m,n);
			for(int i=n;i<=k;i++)
				if(m*i-m*m*(m+1)/2+m==k){
					n=i;
					break;
				}
			if(!n){
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=m;i++){
				cout<<b[i];
			}
			cout<<endl;
		}
	}else if(c>=7&&c<=9){
		while(t--){
			int n,k;
			cin>>n>>k;
			for(int i=1;i<=n;i++){
				cin>>b[i];
			}
			int m=0;
			swap(m,n);
			for(int i=n;i<=k;i++)
				if(m*i-m*m*(m+1)/2+m==k){
					n=i;
					break;
				}
			if(!n){
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=m;i++){
				cout<<b[i];
			}
			cout<<endl;
		}
	}
	return 0;
}
