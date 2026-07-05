#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=250+10;
int n,K,a[N],ans;
string s;

namespace xz1{

int num;
inline bool cmp(int x,int l){
	if(l<n){
		x<<=n-l;
		return x<=num;
	}else{
		x>>=l-n;
		return x<num;
	}
}
inline int get(int x,int len,int r){
	x>>=r;
	return x^(x>>len<<len);
}
inline void solve(){
	num=0;
	for(int i=1;i<=n;++i) num=num*2+(s[i]=='1');
	for(int len=n;len<=15;++len){
		for(int now=0;now<(1ll<<len);++now){
			bool fl=0;
			for(int i=0;i+n-1<len;++i){
				if(get(now,n,i)==num){fl=1;break;}
			}
			if(!fl) continue;
			int cnt=0;
			for(int i=0;i<len;++i){
				for(int ll=1;ll<=len-i;++ll){
					cnt+=cmp(get(now,ll,i),ll);
				}
			}
			if(cnt==K){
				bitset<20> bt(now);
				for(int i=len-1;i>=0;--i) cout<<bt[i];
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}
}
namespace xz2{

const int NN=2010;
int f[NN],trans[NN];
inline void solve(){
	K-=n*(n+1)/2-1;
	if(K<0){
		cout<<"Impossible\n";
		return;
	}
	f[0]=0;
	for(int i=1;i<=K;++i){
		if(i%(n-1)==0) f[i]=i/(n-1);
		else f[i]=1e9;
	}
	for(int j=1;j<n;++j){
		int s=j*(j+1)/2;
		for(int i=s;i<=K;++i){
			int ll=f[i-s]+j+1;
			if(f[i]>ll) f[i]=ll,trans[i]=j;
		}
	}
	int nowi=K,nowj;
	vector<int> v;
	while(trans[nowi]){
		nowj=trans[nowi];
		nowi-=nowj*(nowj+1)/2;
		v.push_back(nowj);
	}
	for(int i=1;i<=nowi/(n-1);++i) s+='0';
	for(int t:v){
		s+='1';
		for(int i=1;i<=t;++i) s+='0';
	}
	s.erase(0,1);
	cout<<s<<'\n';
	return;
}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>K>>s;
		s=' '+s;
		if(1<=C&&C<=3){
			xz1::solve();
			continue;
		}
		if(C==0||4<=C&&C<=6){
			xz2::solve();
			continue;
		}
		cout<<ans<<'\n';
	}
	return 0;
}
/*
g++ string.cpp -o string -O2 -std=gnu++14 -Wall -Wextra -fsanitize=address,undefined
*/