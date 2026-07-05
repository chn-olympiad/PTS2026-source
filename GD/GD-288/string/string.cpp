#include<bits/stdc++.h>
#define psb push_back
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=3005;
int cas,t,n,k,f[N],op[N];
string s;
void solve(){
	cin>>n>>k>>s;
	for(int i=n;i<=15;i++){
		for(int j=0;j<1<<i;j++){
			string t="";
			for(int k=1;k<=i;k++){
				if(j>>(k-1)&1)t+="1";
				else t+="0";
			}
			if(t.find(s)>=t.size())continue;
			int cnt=0;
			for(int p=0;p<i;p++){
				string sub="";
				for(int l=p;l<i;l++){
					sub+=t[l];
					cnt+=sub<s;
				}
			}
			if(cnt==k){
				cout<<t<<endl;
				return;
			}
		}
	} 
	cout<<"Impossible"<<endl;
}
int calc(int n,int m){
	if(n<=m)return n*(n+1)/2;
	return m*(m+1)/2+m*(n-m);
}
void solve2(){
	cin>>n>>k>>s;
	if(k<calc(n,n-1))return cout<<"Impossible"<<endl,void();
	f[0]=0;
	for(int i=1;i<=k;i++){
		f[i]=1e9;
		for(int j=1;calc(j,n-1)<=i;j++){
			int x=f[i-calc(j,n-1)]+j+1;
			if(x<f[i]){
				f[i]=x;
				op[i]=j;
			}
		}
	}
	int opp=0,mi=1e9;
	for(int i=n;calc(i,n-1)<=k;i++){
		int x=f[k-calc(i,n-1)]+i;
		if(x<mi){
			mi=x;
			opp=i;
		}
	}
	for(int i=opp;i--;)cout<<'0';
	k-=calc(opp,n-1);
	while(k){
		cout<<'1';
		for(int i=op[k];i--;)cout<<'0';
		k-=calc(op[k],n-1);
	}
	cout<<endl;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>cas>>t;
	while(t--){
		if(cas<=3)solve();
		else solve2();
	}
	return 0;
}/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


 
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
