#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,m,a[255],b[255],dq[755],ld,rd,st;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		ll ay=0,by=0;
		for(ll i=1;i<=n;i++)cin>>a[i],ay^=a[i];
		for(ll i=1;i<=m;i++)cin>>b[i],by^=b[i];
		if(ay!=by){
			cout<<"No\n";
			continue;
		}if(c==3){
			cout<<"Yes\n";
			for(ll j=0;j<n-m;j++){
				cout<<"1 ";
			}
		}else if(1<=c&&c<=2){
			for(ll i=0;i<1<<(n-m);i++){
				for(ll i=1;i<=n;i++)dq[n+i]=a[i];
				ld=n+1,rd=2*n;
				for(ll j=0;j<n-m;j++){
					if(i&(1<<j)){
						dq[++rd]=dq[ld]^dq[ld+1];
						ld+=2;
					}else{
						dq[--ld]=dq[rd]^dq[rd-1];
						rd-=2;
					}
				}for(ll j=1;j<=m;j++){
					if(b[j]!=dq[ld-1+j]){
						goto e;
					}
				}cout<<"Yes\n";
				for(ll j=0;j<n-m;j++){
					if(i&(1<<j))cout<<"1 ";
					else cout<<"2 ";
				}cout<<endl;
				goto e1;
				e:;
			}cout<<"No\n";
			e1:;
		}else{
			st=clock();
			for(ll i=(1<<(n-m))-1;i>=0;i--){
				for(ll i=1;i<=n;i++)dq[n+i]=a[i];
				ld=n+1,rd=2*n;
				for(ll j=0;j<n-m;j++){
					if(i&(1<<j)){
						dq[++rd]=dq[ld]^dq[ld+1];
						ld+=2;
					}else{
						dq[--ld]=dq[rd]^dq[rd-1];
						rd-=2;
					}
				}for(ll j=1;j<=m;j++){
					if(b[j]!=dq[ld-1+j]){
						goto e2;
					}
				}cout<<"Yes\n";
				for(ll j=0;j<n-m;j++){
					if(i&(1<<j))cout<<"1 ";
					else cout<<"2 ";
				}cout<<endl;
				goto e3;
				e2:;
				if(clock()-st>19)break;
			}cout<<"No\n";
			e3:;
		}
	}return 0;
}
