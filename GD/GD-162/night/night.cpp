#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=1007;
ll a[N],b[N],c[N],d[N];
ll n,m,k,q,cnt,opt,res,sum,ans,tot,mx=-1e9,l,r,mid,x,y,z;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>opt>>q;
	while(q--){
		cin>>n>>m;
		for(ll i=1;i<=n;i++)cin>>a[i];
		for(ll i=1;i<=m;i++)cin>>b[i];
		if(opt<=2){
			bool fl=0;
			for(ll i=0;i<(1<<(n-m));i++){
				ll l=n-m+1,r=2*n-m,cnt=1;
				for(ll j=l;j<=r;j++)c[j]=a[j-n+m];
				for(ll j=0;j<n-m;j++){
					d[j+1]=cnt=((i>>j)&1)+1;
					if(cnt==1)c[++r]=(c[l]^c[l+1]),l+=2;
					else c[--l]=(c[r]^c[r-1]),r-=2;
				}
//				for(ll j=l;j<=r;j++)cout<<c[j]<<" ";cout<<"\n";
				for(ll j=l;j<=r&&cnt;j++)if(b[j-l+1]!=c[j])cnt=0;
				if(cnt){
					fl=1;break;
				}
			}
			if(fl){
				cout<<"Yes\n";
				for(ll i=1;i<=n-m;i++)cout<<d[i]<<' ';
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else{
			ll sa=0,sb=0;
			for(ll i=1;i<=n;i++)sa^=a[i];
			for(ll i=1;i<=m;i++)sb^=b[i];
			if(sa==sb){
				cout<<"Yes\n";
				for(ll i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
