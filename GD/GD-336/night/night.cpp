#include "bits/stdc++.h"
using namespace std;
int n,m,cnt,flag;
int a[255],b[255],w[255],tmp[255],tmp2[255];
void dg(int n,int step){
	if(flag) return;
	if(n==m){
		for(int i=1;i<=m;i++)
			if(a[i]!=b[i]) return;
		cout<<"Yes\n";
		for(int i=1;i<step;i++) cout<<w[i]<<" ";
		cout<<"\n";
		return void(flag=1);
	}
	int tmp2[255];
	for(int i=1;i<=n;i++) tmp2[i]=a[i];
	cnt=0;
	tmp[1]=a[n-1]^a[n];
	for(int i=1;i<=n-2;i++) tmp[i+1]=a[i];
	for(int i=1;i<=n-1;i++) a[i]=tmp[i]; 
	w[step]=2;
	dg(n-1,step+1);
	for(int i=1;i<=n;i++) a[i]=tmp2[i];
	if(flag) return;
	cnt=0;	
	for(int i=3;i<=n;i++) tmp[i-2]=a[i];
	tmp[n-1]=a[1]^a[2];
	for(int i=1;i<=n-1;i++) a[i]=tmp[i];
	w[step]=1;
	dg(n-1,step+1);
	for(int i=1;i<=n;i++) a[i]=tmp2[i];
}
int main(void){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		flag=0;
		cin>>n>>m;
		int xor_sum=0;
		for(int i=1;i<=n;i++) cin>>a[i],xor_sum^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			if(b[1]==xor_sum){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<"1 ";
				cout<<"\n"; 
			}else cout<<"No\n";
			continue;
		}
		dg(n,1);
		if(!flag) cout<<"No\n";
	}
	fclose(stdin);
	fclose(stdout);
}
