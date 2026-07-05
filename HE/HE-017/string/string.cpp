#include<bits/stdc++.h>//ok
#define int long long
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
#define per(i,r,l,x) for(int i=(r);i>=(l);i-=(x))
using namespace std;
int c,T,n,k;
string s,t;
bool chk(int len){
	for(int i=1;i+n-1<=len;i++){
		string tmp=t.substr(i,n);
		tmp=" "+tmp;
		if(tmp==s)return 1;
	} 
	return 0;
}
int S(int l,int r){
	int tmplen=r-l+1;
	string tmp=t.substr(l,tmplen);
	tmp=" "+tmp;
	return tmp<s;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		s=" "+s;
		int ans=0,anslen=0;
		bool f=0;
		rep(len,n,15,1){
			rep(sub,0,(1ll<<len)-1,1){
				t=" ";
				rep(i,1,len,1){
					if(!(sub&(1ll<<i-1)))t+="0";
					else t+="1";
				}
				if(!chk(len))continue;
				int sum=0;
				rep(i,1,len,1){
					rep(j,i,len,1)sum+=S(i,j);
				}
				if(sum==k){
					f=1,ans=sub,anslen=len;
					break;
				}
			}
			if(f)break;
		}
		if(f){
			rep(i,1,anslen,1){
				if(!(ans&(1ll<<i-1)))cout<<0;
				else cout<<1;
			}
			cout<<'\n';
		}else{
			cout<<"Impossible\n";
		}
	}
	return 0;
} 
/*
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

10
Impossible
0101
011100
001100

0 1
3 9
101

0101
*/
