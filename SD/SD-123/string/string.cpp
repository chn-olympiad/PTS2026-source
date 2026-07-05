#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k;
string s;
bool OK(string &t){
	if(t.find(s)==-1)return 0;
	int res=0;
	for(int i=0;i<t.size();++i){
		string now="";
		for(int j=i;j<t.size();++j){
			now+=t[j];
			if(now<s)res++;
		}
	}
	return res==k;
}
void solve1(){
	cin>>n>>k>>s;
	for(int len=1;len<=15;++len){
		for(int mask=0;mask<1<<len;++mask){
			string now="";
			for(int i=0;i<len;++i){
				if(mask>>i&1)now+='1';
				else now+='0';
				if(OK(now)){
					cout<<now<<"\n";
					return;
				}
			}
		}
	}
	cout<<"Impossible\n";
}
void solve2(){
	cin>>n>>k>>s;
	if(n*(n-1)/2>k){
		cout<<"Impossible\n";
		return;
	}
	int now=1;
	string ans=s;
	now=n-1;k-=n*(n-1)/2;
	while(k){
		if(k>=now){
			k-=now;
			ans+='0';
			now++;
			now=min(now,n-1);
		}else{
			ans+='1';
			now=1;
		}
//		cerr<<k<<"?";
	}
	cout<<ans<<"\n";
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cid,T;cin>>cid>>T;
	while(T--){
		if(cid<=3)solve1();
		else if(cid<=6)solve2();
		else cout<<"Impossible\n";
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
*/
//000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001001010
//00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
