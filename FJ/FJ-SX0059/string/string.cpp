#include<cstdio>
#include<iostream>
#include<queue>
using namespace std;
const int N=210;
int T,c,n,k;
string s;
queue<string> q;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9')ch=='-'?f=0:0,ch=getchar();
	while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return f?x:-x;
}
inline string cut(string s,int l,int r){
	string res="";
	for(int i=l-1;i<r;++i)
		res+=s[i];
	return res;
}
inline bool substring(string t){
	for(int i=0;i<t.size()-n+1;++i)
		if(s==cut(t,i+1,i+n))return 1;
	return 0;
}
inline int check(string t){
	int res=0;
	for(int i=1;i<=t.size();++i)for(int j=i;j<=t.size();++j)
		if(cut(t,i,j)<s)++res;
	return res==k?1:(res<k?0:-1);
}
inline void solve1(){
	string res;
	for(int L=n;L<=15;++L){
		for(int i=0;i<1<<L;++i){
			res="";
			for(int j=0;j<L;++j)res+=(i>>j&1?"1":"0");
			if(substring(res)&&check(res)==1)return cout<<res<<endl,void();
		}
	}
	puts("Impossible");
}
inline void solve(){
	cin>>n>>k>>s;
	if(c<=3)solve1();
	if(4<=c&&c<=6){
		k-=n*(n+1)/2,++k;
		if(k<0)return puts("Impossible"),void();
		if(k==0)return cout<<s+"1"<<endl,void();
		cout<<s;
		for(int i=(k-(n-1))/(n-1);i>0;--i)cout<<"0";
		k>(n-1)?k=(k%(n-1))+n-1:0;
		int t;
		if(k==0)return puts(""),void();
		if(k==n-1)return puts("0 "),void();
		while(k>0){
			for(t=0;(t+1)*(t+2)/2<=k&&t+1<n;++t);
			cout<<"1";
			for(int i=1;i<=t;++i)cout<<"0";
			k-=t*(t+1)/2;
		}
		return puts(""),void();
	}
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
/*
13:30 30 pts
*/
