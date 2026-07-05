#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ios ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
int C,n,m,u[100085],v[100085],s,t,ox,oy,r;
int main() {
    ios;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C>>n;
    for(int i=1;i<n;++i){
		cin>>u[i]>>v[i];
	}
	cin>>m;
	for(int i=1;i<=m;++i){
		cin>>s>>t>>ox>>oy>>r;
	}
    return 0;
}
