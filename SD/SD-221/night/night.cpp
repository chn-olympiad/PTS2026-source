#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-f;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
const int N=1e6+5,mod=998244353;
int n,m,a[N],b[N],c[N],d[N]; 
void sl(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		a[i]=read();
	}
	for(int i=1;i<=m;i++){
		b[i]=read();
	}
	for(int i=0;i<(1<<n-m);i++){
		for(int j=1;j<=n-m;j++){
			if((1<<j-1)&i){
				c[j]=1;
			}
			else c[j]=2;
		}
		for(int j=n+1;j<=2*n;j++){
			d[j]=a[j-n];
		}
		int l=n+1,r=2*n;
		for(int j=1;j<=n-m;j++){
			if(c[j]==1){
				d[r+1]=d[l]^d[l+1];
				l+=2,r++;
			}
			else {
				d[l-1]=d[r]^d[r-1];
				l--;
				r-=2;
			}
		}
		bool flag=1;
		for(int j=l;j<=r;j++){
			if(d[j]!=b[j-l+1])flag=0;
		}
		if(flag){
			cout<<"Yes\n";
			for(int j=1;j<=n-m;j++)cout<<c[j]<<" ";
			cout<<"\n";
			return ;
		}
	}
	cout<<"No\n";
}
void sl1(){
	cin>>n>>m;
	int x=0;
	for(int i=1;i<=n;i++){
		a[i]=read();x^=a[i];
	}
	int y=read();
	if(x==y){
		cout<<"Yes\n";
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<"\n";
	}
	else cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=1;
	cin>>t;
	if(c<=2)while(t--)sl();
	else if(c==3)while(t--)sl1();
	return 0;
}

