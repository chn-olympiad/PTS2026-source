#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll _=30005;
ll N,n,s,a[_],i;mt19937_64 rng(time(0));
int main(){
	freopen("perm.in","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>N>>n;assert(N>0&&N<=100000&&n>0&&N*n*n*n<=1e9);
	cout<<"0 "<<N<<'\n';
	for(i=0;i<n;i++)a[i]=i;
	while(N--){
		shuffle(a,a+n,rng);
		cout<<n<<'\n';
		for(i=0;i<n;i++)cout<<a[i]<<" \n"[i==n-1];
	};
}