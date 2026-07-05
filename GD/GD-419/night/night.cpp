#include<bits/stdc++.h>
using namespace std;
const int N=255;
int ce,T,n,m,a[N],b[N],a1,b1;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> ce >> T;
	while(T--){
		a1=0;b1=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			cin >> a[i];
			a1=a1^a[i];
		}
		for(int j=1;j<=m;j++){
			cin >> b[i];
			b1=b1^a[i]; 
		}
		if(a1!=b1){
			puts("No");
			continue;
		}
		else{
			puts("Yes");
			for(int i=1;i<=n-m;i++)
			{
				cout << "1 ";
			}
			puts("");
		}
	}
}
