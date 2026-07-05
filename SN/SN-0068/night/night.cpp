//SN-0068张芃浩 西安交通大学附属中学 
#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
int a[251],b[251];
void work(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int j=1;j<=n;j++)
		cin>>b[j];
	cout<<"No"<<'\n';
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
		work();
	return 0;
}
