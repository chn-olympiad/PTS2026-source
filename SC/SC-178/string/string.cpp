#include<bits/stdc++.h>
using namespace std;
int n,m,T,flag;
string s;
bool check(string st,int len) {
	int sl=0;
	for(int i=0;i<=len;i++){
		string t="";
		for(int l=1;i+l-1<len;l++){
			t+=st[i+l-1];
//			int flagg=0;
//			if((int)(t.size())<(int)(s.size())) {
//				for(int i=0;i<(int)(t.size());i++){
//					if(t[i]>s[i]) flagg=0;
//					else if(t[i]<s[i]) flagg=1;
//				}
//				flagg=1;
//			}else {
//				for(int i=0;i<(int)(s.size());i++){
//					if(t[i]<s[i]) flagg=1;
//					else if(t[i]>s[i]) flagg=0;
//				}
//				flagg=0;
//			}
			if(t.size()>s.size()&&s<t) break;
			if(t>s) break;
			sl+=(t<s);
			
		}
	}
//	cout<<sl<<'\n';
	return sl==m;
}
bool zc(string tem) {
	for(int i=0;i+s.size()-1<tem.size();i++)
		if(tem.substr(i,s.size())==s) return 1;
	return 0;
}
void dfs(int x,int len,string st) {
	if(flag) return ;
	if(x==len) {
		if(zc(st)==0) return ;
		if(check(st,len)) {
			cout<<st<<'\n';
			flag=1;
		}
		return ;
	}
	dfs(x+1,len,st+'0');
	dfs(x+1,len,st+'1');
	
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>T>>T;
	while(T--) {
		flag=0;
		cin>>n>>m>>s;
		for(int i=n;i<=15;i++){ 
			dfs(0,i,"");
			if(flag) break;
		}
		if(flag==0)cout<<"Impossible\n";
	}
//	cout<<("110100"<"11010");
	return 0;
}
