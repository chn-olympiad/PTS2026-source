#include<bits/stdc++.h>
using namespace std;
inline int calc(string t,string s)
{
	int cnt=0,len=t.size(),n=s.size();
	for(int l=0;l<len;++l){
		for(int r=l,now=0;now<n&&r<len;++now,++r,cnt+=(now!=n)){
			if(s[now]<t[r])break;
			if(s[now]>t[r]){cnt+=len-r;break;}
		}
	}
	return cnt;
}
int c,n,k;
string s;
inline string work(int x)
{
	int r=k;
	string t="";
	for(int i=0;i<n;++i)t+='0';r-=n*(n+1)/2-1;
	while(r>=x*(n-1))r-=n-1,t+='0';
	while(r){
		t+='1';
		for(int i=1;r>=i;++i,i=min(i,n-1))r-=i,t+='0';
	}return t;
}
inline void solve()
{
	cin>>n>>k>>s;
	if(c<=3){
//		cout<<calc("0101","101")<<'\n';
		for(int len=s.size();len<=15;++len){
			string t;
			for(int i=0;i<(1<<len);++i){
				t="";for(int j=0;j<len;++j)t+='0'+((i>>j)&1);
				bool f=false;
				for(int l=0,r=n-1;r<len;++l,++r){if(t.substr(l,n)==s){f=true;break;}}
				if(!f)continue;
				if(calc(t,s)==k){cout<<t<<'\n';return;}
			}
		}
		cout<<"Impossible\n";return;
	}
	if(c==4||c==5||c==6){
		if(k<n*(n+1)/2-1||n==1){cout<<"Impossible\n";return;}
		string t,x;t.resize(10000);
		for(int i=1;i<=n;++i){
			x=work(i);
			if(t.size()>x.size())t=x;
		}
		cout<<t<<'\n';return;
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;cin>>c>>T;while(T--)solve();
	return 0;
}
/*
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

4 1
6 2000
000000

*/
