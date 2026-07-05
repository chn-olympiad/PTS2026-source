#include<bits/stdc++.h>
using namespace std;
#define ios ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define ll long long
const int mol=998244353;
int C,T,n,u[5050],v[5050];
int main() {
    ios;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--) {
		cin>>n;
		for(int i=1;i<=n;++i) {
			cin>>u[i]>>v[i];
		}
	}
    return 0;
}
