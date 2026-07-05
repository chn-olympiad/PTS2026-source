#include<iostream>
#include<cstdio>
using namespace std;
const int N=5005;
int f[N];
int a[N],b[N];
int c[N];
int n,m;
bool solve(){
	int l=1,r=n;
	for(int i=1;i<=n;i++){
		c[i]=a[i];
	}
	for(int i=1;i<=n-m;i++){
		if(f[i]==1){
			c[r+1]=c[l]^c[l+1];
			r++;l+=2;
		}
		else if(f[i]==2){
			c[l-1]=c[r]^c[r-1];
			l--;r-=2;
		}
	}
	for(int i=l;i<=r;i++){
//		cout<<c[i]<<" "<<b[i-l+1]<<" ";
		if(c[i]!=b[i-l+1])return 0;
	}
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		cout<<f[i]<<" ";
	}
	cout<<"\n";
	return 1;
}
bool dfs(int d){
	if(d==1){
		f[d]=1;if(solve())return 1;
		f[d]=2;if(solve())return 1;
		return 0;
	}
	f[d]=1;
	if(dfs(d-1))return 1;
	f[d]=2;
	if(dfs(d-1))return 1;
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(c==3){
			for(int i=2;i<=n;i++){
				a[1]^=a[i];
			}
			if(a[1]==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++){
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
//		cout<<n-m<<" qwq\n";
		if(n-m==0){
			bool flg=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					cout<<"No\n";
					flg=0;
					break;
				}
			}
			if(flg==1){
				cout<<"Yes\n\n";
			}
		}
		else if(!dfs(n-m))cout<<"No\n";
	}
	return 0;
}
