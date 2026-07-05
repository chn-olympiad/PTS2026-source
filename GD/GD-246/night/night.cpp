#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int C;
int n,m,a[505],c[505],b[505],op[505];
void solve1(){
	for(int i=0;i<(1<<n-m);i++){
		for(int j=0;j<n-m;j++)op[j]=((i>>j)&1);
		for(int j=1;j<=n;j++)c[j]=a[j];
		int cnt=n;
		for(int j=0;j<n-m;j++){
			if(op[j]==1){
				c[cnt+1]=(c[2]^c[1]);
				for(int k=1;k<cnt;k++)c[k]=c[k+2];
			}
			else{
				c[0]=(c[cnt-1]^c[cnt]);
				for(int k=cnt-1;k>=1;k--)c[k]=c[k-1];
			}
			cnt--;
		}
		bool flg=1;
		for(int j=1;j<=m;j++)
			if(c[j]!=b[j])flg=0;
		if(flg){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<2-op[i]<<" ";cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
void solve2(){
	int qwq=0;
	for(int i=1;i<=n;i++)qwq^=a[i];
	if(qwq==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<n;i++)cout<<1<<" ";cout<<'\n';
	}
	else cout<<"No\n";
}
void solve3(){
	int qwq=0;
	for(int i=1;i<=n;i++)qwq^=a[i];
	for(int i=1;i<=m;i++)qwq^=b[i];
	if(qwq==0){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<1<<" ";cout<<'\n';
	}
	else cout<<"No\n";
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(C<=2)solve1();
	else if(C==3)solve2();
	else solve3();
}
//bool ed;
int main(){
//	freopen("string.in","r",stdin);
//	freopen("string.out","w",stdout);
	int T;cin>>C>>T;while(T--)solve();
	return 0;
}
