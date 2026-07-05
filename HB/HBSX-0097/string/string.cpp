#include<bits/stdc++.h>
using namespace std;

int c,t,n,k,cnt;
string s,ans;
bool judge;

void check(string ss,int kk) {
	int L=ss.size();
	if(kk>k) return ;
	if(kk==k) {
		if(judge==false) {
			ans=ss;
			judge=true;
		}
		else if(judge==true) ans=min(ans,ss);
		return ;
	}
	int kkk=kk;
	string sss="";
	for(int j=0;j<n-1;++j) {
		if(ss[j]=='0') sss+="0";
		else sss+="1";
	}
	if("0"+sss<ss) kkk++;
	check("0"+ss,kkk+n-1);
	kkk=kk;
	if("1"+sss<ss) kkk++;
	check("1"+ss,kkk+n-1);
	kkk=kk;
	sss="";
	for(int j=L-n+1;j<L;++j) {
		if(ss[j]=='0') sss+="0";
		else sss+="1";
	}
	if(sss+"0"<ss) kkk++;
	check(ss+"0",kkk+n-1);
	kkk=kk;
	if(sss+"1"<ss) kkk++;
	check(ss+"1",kkk+n-1);
}

int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	for(int tt=0;tt<t;++tt) {
		judge=false;
		cin>>n>>k>>s;
		if(n==1 and s=="0" and k==1) {
			cout<<"Impossible"<<endl;
			continue;
		}
		cnt=n*(n+1)/2-1;
		if(k<cnt) {
			cout<<"Impossible"<<endl;
			continue;
		}
		check(s,cnt);
		if(judge==false) cout<<"Impossible"<<endl;
		else cout<<ans<<endl;
	}
	return 0;
}
