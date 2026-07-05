#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll M=998244353;
ll qp(ll x,ll y=M-2){ll z=1;for(;y;y>>=1,x=x*x%M)if(y&1)z=z*x%M;return z;}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	ll x,y;cin>>x>>y;cout<<x*qp(y)%M<<'\n';
}