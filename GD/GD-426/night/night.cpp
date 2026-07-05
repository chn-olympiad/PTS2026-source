#include<bits/stdc++.h>
#define int long long
using namespace std;
int a[255],b[255],c[5005];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	int t,n,m;cin>>t>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n<=16&&m<=16){
			bool flg=0;
			for(int i=0;i<(1<<(n-m))&&!flg;i++){
				for(int j=1;j<=n;j++) c[j+n]=a[j];
				int l=n+1,r=2*n;
				for(int j=0;j<(n-m)&&!flg;j++){
					if(i&(1<<j)){
						int tmp=c[l]^c[l+1];
						l+=2;c[++r]=tmp;
					}
					else{
						int tmp=c[r]^c[r-1];
						r-=2;c[--l]=tmp;
					}
				}
				bool f=1;
				for(int j=l;j<=r&&!flg;j++){
					if(c[j]!=b[j-l+1]) f=0;
//					cout<<c[j]<<" "<<b[j-l+1]<<"\n";
				}
				if(f){
					puts("Yes");
					for(int j=0;j<(n-m);j++){
						if(i&(1<<j)) cout<<"1 ";
						else cout<<"2 ";
					}
					puts("");
					flg=1;
				}
			}
			if(!flg) puts("No");
		}
		else{
			int s=0;
			for(int i=1;i<=n;i++){
				s^=a[i];
			}
			if(s==b[1]){
				puts("Yes");
				for(int i=1;i<n;i++) cout<<"1 ";
				puts("");
			}
			else{
				puts("No");
			}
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

12pts
*/
