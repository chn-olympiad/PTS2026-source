#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int mod=998244353;
bool _a;
int a[1010];
int b[1010];
int c[2010];
bool check(int x,int n,int m){
	for(int i=1;i<=n;i++){
		c[i+n]=a[i];
	}
	int l=n+1,r=n+n;
	for(int i=0;i<n-m;i++){
		if(x&(1<<i)){
			r++;
			c[r]=c[l]^c[l+1];
			l+=2;
		}
		else{
			l--;
			c[l]=c[r]^c[r-1];
			r-=2;
		}
	}
	for(int i=l;i<=r;i++){
		if(c[i]!=b[i-l+1]){
			return 0;
		}
	}
	return 1;
}
void work(int n,int m){
	for(int i=0;i<=(1<<(n-m))-1;i++){
		if(check(i,n,m)){
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++){
				if(i&(1<<j)){
					cout<<"1 ";
				}
				else{
					cout<<"2 ";
				}
			}
			cout<<"\n";
			return ;
		}
	}
	cout<<"No\n";
}
bool _b;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
//	cerr<<abs(&_a-&_b)*1.0/1024/1024<<"     MB\n\n\n";
	int c,T;
	cin>>c>>T;
	while(T--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		work(n,m);
	}
	return 0;
}

