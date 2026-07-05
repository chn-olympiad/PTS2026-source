#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,k,mx,mx1;
string s,l,ans;
bool ed=0;
int qwq(string t){
	int p=0;
	for(int i=0;i<t.size();i++){
		bool f=0;
		int j=i;
		for(;j<min(i+s.size(),t.size());j++)
			if(t[j]<s[j-i]){
				f=1;
				break;
			}
			else if(t[j]>s[j-i])break;
			else if(j!=i+s.size()-1)p++;
		if(f)p+=t.size()-j;
	}
	return p;
}
void dfs(int x,string t){
	if(x==mx)return;
	if(ed)return;
	int num=qwq(l+t);
	if(num>k)return;
	if(num==k){
		if(ans=="Impossible")ans=l+t;
		if(ans.size()>l.size()+t.size())ans=l+t;
		ed=1;
		return;
	}
	dfs(x+1,t+"0");
	if(ed)return;
	dfs(x+1,t+"1");
}
void dfs1(int x,string t){
	if(x==mx1)return;
	if(ed)return;
	int num=qwq(t+l);
	if(num>k)return;
	if(num==k){
		if(ans=="Impossible")ans=t+l;
		if(ans.size()>l.size()+t.size())ans=t+l;
		ed=1;
		return;
	}
	dfs1(x+1,t+"0");
	if(ed)return;
	dfs1(x+1,t+"1");
}
void solve(){
	ans="Impossible";
	cin>>n>>k>>s;
	if(qwq(s)>k){
		cout<<"Impossible\n";
		return;
	}
	if(s=="0"){
		cout<<"Impossible\n";
		return;
	}
	l=s;int o=0;
	int L=0,R=3000,mid;
	while(L<R){
		mid=(L+R+1)/2;
		l=s;
		for(int i=1;i<=mid;i++)l="0"+l;
		if(qwq(l)<=k)L=mid;
		else R=mid-1;
	}
	l=s;
	for(int i=1;i<=L;i++)l="0"+l;
	if(l.size()>1000)mx=10;
	else if(l.size()>500)mx=12;
	else mx=14;
	mx1=mx;
	for(int i=1;i<=min(L+1,20);i++)ed=0,dfs(0,""),ed=0,dfs1(0,""),l.erase(l.begin());
	cout<<ans<<'\n';
}
//bool ed;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;cin>>T>>T;while(T--)solve();
	return 0;
}
//conclusion:000000000000000000000+s+(<=10)
