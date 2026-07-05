#include<bits/stdc++.h>
using namespace std;
int c,T,a[2500],b[2500]; 
void solve(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int sum=0; 
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-1;i++)cout<<1<<" ";
			cout<<endl;
		}
		else printf("No\n");
	}
	else{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)cout<<1<<" ";
		cout<<endl;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);	
	cin>>c>>T;
	while(T--)solve(); 
	return 0;
}
