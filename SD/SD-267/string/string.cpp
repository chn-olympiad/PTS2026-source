#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(_i,_l,_r) for(auto _i=_l;_i<=_r;_i++)

using namespace std;
int n,k;
char a[205];
void solve(){
	cin>>n>>k;
	up(i,1,n) cin>>a[i];
	int cnt=0,sum=0;
	while(1){
		if(sum==k){
			up(i,1,n) cout<<a[i];
			up(i,1,cnt) cout<<0;
			cout<<endl;
			return;
		}else{
			if(sum>k){
				cout<<"Impossible"<<endl;
				return;
			}else{
				cnt++;
				sum+=n-1;
			}
		}
	}
}/*
0 5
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
*/
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,t;cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}

