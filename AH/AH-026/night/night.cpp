#include <bits/stdc++.h>
using namespace std;

int a[255],b[255],c[255],tp,ed;
void work1(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n==m){
		bool f=1;
		for(int i=1;i<=n;i++) f=f&(a[i]==b[i]);
		if(f){
			cout<<"Yes"<<endl;
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
		return;
	}
	bool rt=0;
	for(int i=0;i<(1<<(n-m));i++){
		tp=n+1,ed=n*2;
		for(int j=1;j<=n;j++) c[j+n]=a[j];
		for(int j=0;j<n-m;j++){
			if (i&(1<<j)){
				int x=c[tp]^c[tp+1];
				c[++ed]=x;
				tp+=2;
			}
			else{
				int x=c[ed]^c[ed-1];
				c[--tp]=x;
				ed-=2;
			}
		}
		bool f=1;
		for(int j=tp;j<=ed;j++) f=f&(c[j]==b[j-tp+1]);
		if (f) {
			cout<<"Yes"<<endl;
			rt=1;
			for(int j=0;j<n-m;j++){
				if (i&(1<<j)) cout<<1<<" ";
				else cout<<2<<" ";
			}
			cout<<endl;
			break;
		}
	}
	if (!rt) cout<<"No"<<endl;
}
void work2(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	for(int i=1;i<=n;i++) a[i]=a[i]^a[i-1];
	if(a[n]==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<1<<" ";
		cout<<endl;
	}
	else{
		cout<<"No"<<endl;
	}
}
void work3(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	int x1=0,x2=0;
	for(int i=1;i<=n;i++) x1^=a[i];
	for(int i=1;i<=m;i++) x2^=b[i];
	if (x1==x2){
		cout<<"Yes"<<endl;
	for(int i=1;i<=n-m;i++) cout<<"1 ";
	cout<<endl;
	}
	else cout<<"No"<<endl;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	if (c==0||c==1||c==2) while(t--) work1();
	else if (c==3) while(t--) work2();
	else while(t--) work3();
	return 0;
}
