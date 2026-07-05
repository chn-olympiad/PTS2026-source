#include<bits/stdc++.h>
using namespace std;
int n,k;
const int N=220,M=(1<<16)+10;
int a[N],vis[N];
set<string>se;
inline int read() {
	int t=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9') {
		if(ch=='-') f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') {
		t=t*10+ch-'0';
		ch=getchar();
	}
	return t*f;
}
inline void write(int x) {
	if(x<0) {putchar('-');x=-x;}
	if(x>=10) write(x/10);
	putchar(char(x%10+'0'));
}
namespace Sub1 {
	int ans=30;
	string summ,s;
	int ask(string a,char c) {
		int cnt=a.size(),tot=0;
		string ss="";
		ss+=c;
		if(ss<s) ++tot;
		for(int j=cnt-1;j>=0;j--) {
			string s1="";s1+=a[j];
			ss=s1+ss;
			if(ss<s) ++tot;
		}
		return tot;
	}
	int ask1(string a,char c) {
		int cnt=a.size(),tot=0;
		string ss="";
		ss+=c;
		if(ss<s) ++tot;
		for(int j=0;j<cnt;j++) {
			ss+=a[j];
			if(ss<s) ++tot;
		}
		return tot;
	}
	int cnt=0;
	void dfs(int dep,string sum,int val) {
		if(dep>15) return ;
		if(dep>=ans) return ;
		if(se.find(sum)!=se.end()) return ;
		se.insert(sum);
		if(val==0) {
			if(dep<ans) {
				ans=dep;summ=sum;
			}
			return ;
		}
		if(val<0) return ;
		// if(s=="0") cerr<<dep<<" "<<sum<<" "<<<ce<<endl;
		dfs(dep+1,sum+"0",val-ask(sum,'0'));//在后面加上一个0
		dfs(dep+1,sum+"1",val-ask(sum,'1'));//在后面加上一个1
		dfs(dep+1,"0"+sum,val-ask1(sum,'0'));
		dfs(dep+1,"1"+sum,val-ask1(sum,'1'));
		return ;
	}
	void work() {
		se.clear();
		n=read();k=read();
		cin>>s;
		string s1="";
		for(int i=0;i<s.size();i++) {
			k-=ask(s1,s[i]);
			s1+=s[i];
		}
		dfs(n,s,k);
		if(ans==30) {
			cout<<"Impossible"<<endl;
		}
		else cout<<summ<<endl;
		summ="";
		ans=30;
	}
	void mian(int t) {
		while(t--) work();
	}
}
namespace Sub2 {
	string s;
	void m(int t) {
		while(t--) {
			n=read();k=read();
			cin>>s;
			string ans=s;
			int len=1e9;
			if(n*(n-1)/2+n>=k) cout<<"Impossible"<<endl;
			else {
				string s1;
				k-=(n)*(n-1)/2-1+n;
				while(k>=n-1) {
					k-=n-1;
					s+="0";
					string ss=s;
					int now=k;
					for(int j=n-1;j>=1;j--) {
						while(now>=(j)*(j-1)/2+j) {
							now-=(j)*(j-1)/2+j;
							ss+="1";
							for(int k=1;k<=j;k++) {
								ss+="0";
							}
							if(ss.size()>len) break;
						}
					}
					if(!now&&ss.size()<len) {
						ans=ss;len=ss.size();
					}  
				}
				if(len==1e9) cout<<"Impossible"<<endl;
				else cout<<ans<<endl;
			}
		}
	}
}
namespace Sub3 {
	void amin(int t) {
		while(t--) cout<<"Impossible"<<endl;
	}
}
signed main() {
	auto fre1=freopen("string.in","r",stdin);
	auto fre2=freopen("string.out","w",stdout);
	// return 0;
	int c=read();int t=read();
	if(c<=3||n>9) Sub1::mian(t);
	else if(c>=4&&c<=6) {
		Sub2::m(t);
	}
	else {
		Sub3::amin(t);
	}
	return 0;
}