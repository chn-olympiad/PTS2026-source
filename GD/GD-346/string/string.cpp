#include<bits/stdc++.h>
using namespace std;
#define File(x) (freopen(x".in","r",stdin),freopen(x".out","w",stdout))
#define int long long
const int N=2e5+5,mod=998244353;
int n,k;
string s;
string c;
string ans;
int isok;
void dfs(int pos,int m){
	if(isok==1)return;
	int cnt=0,is=0;
	for(int i=0;i<c.size();i++)
		for(int j=i;j<c.size();j++){
			if(c.substr(i,j-i+1)<s)cnt++;
			if(c.substr(i,j-i+1)==s)is=1;
		}
	if(cnt>k)return;
	if(pos>m){
		if(cnt==k&&is){
			isok=1,ans=c;
		}
		return;
	}
	string c2=c;
	c=c+'0';
	dfs(pos+1,m);
	c[c.size()-1]='1';
	dfs(pos+1,m);
	c=c2;
}
void work(){
	cin>>n>>k;
	int tag=1,tag2=1;
	ans="";
	cin>>s;
	for(auto i:s){
		if(i=='1')tag=0;
		else tag2=0;
	}
	if(tag){
		if(n==1)return puts("Impossible"),void();
		k-=n*(n-1)/2+n-1;
		if(k<0)return puts("Impossible"),void();
		int kk=k;
		ans=s;
		while(k){
			ans='1'+ans;
			for(int i=1;i<=n&&k-i>=0;i++)k-=i,ans='0'+ans;
		}
		k=kk;
		while(k-n+1>=0){
			k-=n-1,s='0'+s;
			c=s;
			kk=k;
			while(k){
				c='1'+c;
				for(int i=1;i<=n&&k-i>=0;i++)k-=i,c='0'+c;
			}
			if(c.size()<ans.size())ans=c;
			k=kk;
		}
		cout<<ans<<"\n";
	}
	else{
		for(int i=n;i<=50;i++){
			c="";isok=0;
			dfs(1,i);
			if(isok)return cout<<ans<<"\n",void();
		}
		puts("Impossible");
	}
}
signed main(){
	File("string");
	int c,_;cin>>c>>_;
	while(_--)work();
	return 0;
}
