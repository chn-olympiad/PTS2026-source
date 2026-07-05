#include<bits/stdc++.h>
using namespace std;
const int N=257;
int c,T,n,m,a[N],b[N],tot;

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		tot=0;
		for(int i=1;i<=n;++i)
			cin>>a[i],tot^=a[i];
		for(int i=1;i<=m;++i)	
			cin>>b[i],tot^=b[i];
		if(!tot){
			cout<<"Yes\n";
			for(int i=1;i<=n-m-1;++i)
				cout<<"1 ";
			if(n>m)
				cout<<"1";
			cout<<"\n";
		}else cout<<"No\n";
	}
	return 0;
}
//g++ checker.cpp -o checker -std=gnu++14 -O2 -static