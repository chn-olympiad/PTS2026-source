#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=955;
int n,m,myr,TT,a[N],b[N],t[N],ansa,ansb;
int main(){
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>myr>>TT;
	while(TT--){
		cin>>n>>m;
		ansa=ansb=0;
		for(int i=1;i<=n;i++){
			cin>>a[i+n];
			ansa^=a[i+n];
			t[i]=a[i+n];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			ansb^=b[i];
		}
		if(ansa!=ansb){
			cout<<"No\n";
			continue;
		}
		if(myr<=2){
			bool flag=0;
			if(n<m){
				cout<<"No\n";
				continue;
			}
			int l,r;
			for(int k=0;k<(1<<(n-m));k++){
				l=n+1,r=n+n,flag=1;
				for(int i=1;i<=n;i++){
					a[i+n]=t[i];
				}
				for(int i=n-m;i>=0;i--){
					if((k>>i)&1){
						a[++r]=a[l]^a[l+1];
						l+=2;
					}else{
						a[--l]=a[r]^a[r-1];
						r-=2;
					}
				}
				for(int i=l;i<=r;i++){
					if(a[i]!=b[i]){
						flag=0;
						break;
					}
				}
				if(flag==1){
					for(int i=n-m;i>=0;i--){
						if((k>>i)&1){
							cout<<1<<" ";
						}else{
							cout<<2<<" ";
						}
					}
					cout<<'\n';
					break;
				}
			}
			if(flag==0){
				cout<<"No\n";
			}
		}
	}
	return 0;
}/*0 5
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