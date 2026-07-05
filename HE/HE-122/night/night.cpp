#include<bits/stdc++.h>
#define int long long

using namespace std;
const int N=500;
int c,T;
int n,m;
int a[N];
int b[N];
int ans,xr1,xr2;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		xr1=xr2=0;
		bool diao=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			xr1^=a[i];
		}for(int i=1;i<=m;i++){
			cin>>b[i];
			if(b[i]!=a[i])diao=1;
			xr2^=b[i];
		}
		if(!diao){
			cout<<"Yes"<<'\n'<<'\n';
			continue;
		}
		if(xr1==xr2){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++){
				cout<<1<<' ';
			}
			cout<<'\n';
		}else{
			cout<<"No"<<'\n';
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

³Â¿µËà¹«ÉÆÉä£¬¶í¶øÑ©Öè¡£ 
*/
