#include<bits/stdc++.h>
using namespace std;
const int N=259;
int n,m,a[N],b[N];
void solve3(){
	int x=0;
	for(int i=1;i<=n;i++) x^=a[i];
	if(x==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<endl;
	}else{
		cout<<"No"<<endl;
	}
}
int c[N],d[N];
inline void solveBF(){
	bool valid=1;
	if(n==m){
		for(int i=1;i<=n;i++)
			if(a[i]!=b[i]) valid=0;
		if(valid){
			cout<<"Yes"<<endl; cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
		return;
	}
	for(int k=0;k<pow(2,n-m);k++){
		valid=1;
		for(int i=1;i<=n;i++) c[i]=a[i];
		int r=0,len=n;
		int kp=k;
		for(;len>m;len--){
			d[++r]=(kp&1)+1;
			kp>>=1;
			if(d[r]==1){
				c[len+1]=c[1]^c[2];
				for(int i=1;i<len;i++) c[i]=c[i+2];
			}else{
				c[0]=c[len-1]^c[len];
				for(int i=len-1;i>=1;i--) c[i]=c[i-1];
			}
		}
		for(int i=1;i<=m;i++)
			if(b[i]!=c[i]) valid=0;
		if(valid){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<d[i]<<" ";
			cout<<endl;
			return;
		}
	}
	cout<<"No"<<endl;
}
void solve(){
	int oo=0;
	for(int i=1;i<=n;i++) oo^=a[i];
	int pp=0;
	for(int i=1;i<=m;i++) pp^=b[i];
	if(oo!=pp) cout<<"No"<<endl; 
	else{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<"1"<<" ";
		cout<<endl;
	}
	//dzd NOOOOO!!!!!!! HELP ME!!!!!!!!!
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,t;
	cin>>C>>t;
	while(t--){
		cin>>n>>m;
		for(int i=0;i<max(m,n)+1;i++) a[i]=b[i]=c[i]=d[i]=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C==1||C==2)
			solveBF();
		else if(C==3)
			solve3();
		else
			solve();
	}
	return 0;
}
