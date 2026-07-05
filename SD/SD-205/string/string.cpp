#include<bits/stdc++.h>
#define int long long
#define F(i,l,r) for(int i=l; i<=r; ++i)
using namespace std;
const int N=205,INF=0x3f3f3f3f3f3f3f3f;

int C,T,n,K;
bool OK;
string s;

inline void chk(string t){
	int len=t.size(),cnt=0;
	bool c=0;
	F(ll,1,len) F(l,0,len-ll){
		string a=t.substr(l,ll);
		cnt+=(a<s);
		c|=(a==s);
	}
	OK|=(cnt==K)&c;
	if(OK) cout<<t<<'\n';
}
inline void sol(int len,string t){
	if(t.size()==len) return chk(t);
	if(OK) return ;
	sol(len,t+'0');
	if(OK) return ;
	sol(len,t+'1');
}

inline void Sub2(){
	int now=0;
	for(int i=n; now<=K; ++i){
		int sum=0;
		F(j,1,n-1) sum+=i-j+1;
		now=sum;
		if(now==K){
			F(j,1,i) cout<<'0';
			cout<<'\n';
			return ;
		}
	}
	cout<<"Impossible\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	cin>>C>>T;
	F(cas,1,T){
		cin>>n>>K>>s;
		if(C>=4&&C<=6){
			Sub2();
			continue;
		} 
		OK=0;
		string t="";
		F(len,n,15){
			sol(len,t);
			if(OK) break;
		}
		if(!OK) cout<<"Impossible\n";
	}
	
	return 0;
}
/*
0 1
1 1
1
*/
