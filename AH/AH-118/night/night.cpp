#include<bits/stdc++.h>
using namespace std;
int n,m,t,k,a[251],b[251];
string s;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>k>>t;
    while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		    cin>>a[i];
		for(int i=1;i<=m;i++)
		    cin>>b[i];
		int d=a[1];
		for(int i=2;i<=n;i++)
		    d^=a[i];
		if(d==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)
			    cout<<1<<" ";
			cout<<endl;
			
		}else cout<<"No"<<endl;
	} 
    fclose(stdin); fclose(stdout);
    return 0;
}
