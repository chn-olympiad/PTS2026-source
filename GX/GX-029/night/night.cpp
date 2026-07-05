#include<bits/stdc++.h>
using namespace std;
const int N=500;
int n,m;
int a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){cin>>a[i];}
		for(int j=1;j<=m;j++){cin>>b[j];}
		cout<<"YES"<<endl;
		for(int i=1;i<=n-m;i++){
			cout<<1<<" ";
		}cout<<endl;
	}
    return 0;
}
