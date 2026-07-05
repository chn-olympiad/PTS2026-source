#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll _=6e5+5;
ll ID,N,n,k;string a,b;
bool p(ll m,string b){
	ll t=0,i,j;
	for(i=n;i<=m;i++)if(b.substr(i-n,n)==a)break;
	if(i==m+1)return 0;
	for(i=0;i<m;i++)for(j=i;j<m;j++)t+=(b.substr(i,j-i+1)<a);
	return t==k;
}
void P(){
	cin>>n>>k>>a;ll i,j,g;
	for(i=n;i<=15;i++)for(j=0;j<(1<<i);j++){
		for(b="",g=0;g<i;g++)b+=char(48^((j>>g)&1));
		if(p(i,b)){cout<<b<<'\n';return;}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>ID>>N;while(N--)P();
}