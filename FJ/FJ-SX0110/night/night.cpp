#include<bits/stdc++.h>
#define int long long
#define qwq ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define pii pair<int,int>
using namespace std;
const int N=512,mod=998244353;
int c,T,n,m,a[N];

signed main(){
	qwq;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		int sm=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sm^=a[i];
		}
		int k;
		cin>>k;
		if(m==1){
			if(sm!=k){
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"1 ";
			cout<<"\n";
		}
	}
	return 0;
}
/*
38 000000000000000000000000000000000000001111111
18 000000000000000000
7
25+38=63
63*64/2=2016
1997










*/
