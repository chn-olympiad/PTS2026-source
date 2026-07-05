#include <bits/stdc++.h>
#define int long long 
using namespace std;
const int N=500;
int a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin >>c>>T;
	while(T--){
		int n,m;
		cin >>n>>m;
		for(int i=1;i<=n;i++) cin >>a[i];
		for(int i=1;i<=m;i++) cin >>b[i];
		if(c==3){
			int ans=0,bb=0;
			for(int i=1;i<=n;i++) ans^=a[i];
			for(int i=1;i<=m;i++) bb^=b[i];
			if(ans==bb){
				cout <<"Yes\n";
				for(int i=1;i<=n-m;i++) cout <<"1 ";
				cout <<endl;
			}
			else cout <<"No\n";
		}
		else{
			int ans=0,bb=0;
			for(int i=1;i<=n;i++) ans^=a[i];
			for(int i=1;i<=m;i++) bb^=b[i];
			if(ans!=bb) cout <<"No\n";
			else {
				bool flag=0;
				for(int i=1;i<=n;i++){
					for(int j=i;j<=n;j++){
						int x=0,y=0;
						for(int k=i;k<=j;k++) x^=a[k];
						for(int k=1;k<i;k++) y^=a[k];
						for(int k=j+1;k<=n;k++) y^=a[k];
						if(x==b[1]&&y==b[2]) flag=1;
						if(x==b[2]&&x==b[1]) flag=1;
						if(flag) break;
					}
					if(flag) break;
				}
				if(!flag) cout <<"No\n";
				else {
					cout <<"Yes\n";
					for(int i=1;i<=n-m;i++) cout <<"1 ";
					cout <<endl;
				}
			}
		}
	}
	return 0;
}
