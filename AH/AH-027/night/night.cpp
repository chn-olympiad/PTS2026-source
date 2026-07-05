#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstdlib>
using namespace std;
typedef long long ll;
const int maxn=300030;
string s,t,res;
ll c,T,n,m,del;
int ans=1e5;
ll dq[maxn],a[maxn],b[maxn];
bool check(ll s){
	int l=n+1,r=2*n;
	for(int i=1;i<=n;i++){
		dq[i+n]=a[i];
	}
	for(int i=0;i<del;i++){
		if(s&(1<<i)){
			ll x=dq[l++];
			ll y=dq[l++];
			dq[++r]=x^y;
		}
		else{
			ll x=dq[r--];
			ll y=dq[r--];
			dq[--l]=x^y;
		}
	}
	for(int i=1;i<=m;i++){
		if(dq[i+l-1]!=b[i])return 0;
	}
	return 1;
}
void print(ll s){
	for(int i=0;i<del;i++){
		if(s&(1<<i)){cout<<1<<' ';}
		else{cout<<2<<' ';}
	}
	cout<<endl;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	if(c==3){
		while(T--){
			cin>>n>>m;del=n-m;
			ll sum=0;
			for(int i=1;i<=n;i++){cin>>a[i];sum^=a[i];}
			for(int i=1;i<=m;i++){cin>>b[i];}
			if(sum==b[1]){
				cout<<"Yes\n";
				print(0);
			}
			else{
				cout<<"No\n";
			}
		}
		return 0;
	}
	if(c>=4){
		while(T--){
			cin>>n>>m;del=n-m;
			ll sum=0,tot=0;
			for(int i=1;i<=n;i++){cin>>a[i];sum^=a[i];}
			for(int i=1;i<=m;i++){cin>>b[i];tot^=b[i];}
			if(sum==tot){
				cout<<"Yes\n";
				for(int i=1;i<=del;i++){
					cout<<1<<' ';
				}cout<<endl;
			}
			else{
				cout<<"No\n";
			}
		}
		return 0;
	}
	while(T--){
		cin>>n>>m;del=n-m;
		for(int i=1;i<=n;i++){cin>>a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];}
		bool ok=0;
		for(int k=0;k<(1<<del);k++){
			if(check(k)){
				cout<<"Yes\n";
				print(k);ok=1;break;
			}
		}
		if(!ok){
			cout<<"No\n";
		}
	}
	return 0;
}
