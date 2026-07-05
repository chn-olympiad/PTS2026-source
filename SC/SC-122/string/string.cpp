#include<bits/stdc++.h>//code by Triben9
using namespace std;
inline int check(string s,string ans,int k){
	int cnt=0;
	bool f=0;
	for(int i=0;i<ans.size();i++){
		bool flag=0;
		int pos=0;
		for(int j=i,k=0;j<ans.size();j++,k++){
			if(!flag && (k>=s.size() || ans[j]!=s[k])) flag=1,pos=k;
			if(!flag && k<s.size()-1) cnt++;
			else if(flag && (pos<s.size() && ans[i+pos]<s[pos])) cnt++;
			if(!flag && k==s.size()-1) f=1;
//			if(cnt>k) return 0;
		}
	}
//	cout<<cnt<<"\n";
	if(cnt>k) return 2;
	return f&(cnt==k);
}
string s,A,ans;
int C,n,k;
inline void dfs(int x){
	if(A.size()>=ans.size() && ans.size()>0) return;
	int t=check(s,A,k);
	if(t==1) ans=A;
	if(t==2) return;
	if(x>15) return;
	A+='0';
	dfs(x+1);
	A.pop_back();
	A+='1';
	dfs(x+1);
	A.pop_back();
}
inline void dfs2(int x){
	if(A.size()>=ans.size() && ans.size()>0) return;
	string B=A;
	reverse(B.begin(),B.end());
//	cout<<B<<"\n";
	int t=check(s,B,k);
	if(t==1) ans=B;
	if(t==2) return;
	if(x>10) return;
	A+='0';
	dfs2(x+1);
	A.pop_back();
	A+='1';
	dfs2(x+1);
	A.pop_back();
}
inline void solve(){
	cin>>n>>k>>s;
	bool zr=1,ne=1;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1') zr=0;
		if(s[i]=='0') ne=0;
	}
	if(zr){
		int len=s.size();
		int cnt=len*(len+1)/2-1;
		if(cnt>k){
			cout<<"Impossible\n";
			return;
		}
		string ans=s,an;
		while(cnt+len-1<=k){
			ans.push_back('0'),cnt+=len-1;
			string A=ans;
			A.push_back('1');
			int t=0,c=cnt;
			while(c<k){
				t++;
				if(c+t*(t+1)/2>k) c+=t*(t-1)/2,t=0,A.push_back('1'); 
				else A.push_back('0');
			}
			if((A.size()<an.size() || an.size()==0) && c==k) an=A;
		}
		cout<<an<<"\n";
		return;
	}
	if(ne){
		
	}
	string z;
	ans="";
	for(int i=0;i<=k;i++){
		cout<<i<<"\n";
		A=z+s;
		dfs(1);
		string t=s;
		reverse(t.begin(),t.end());
		A=z+t;
		dfs2(1);
		z.push_back('0');
	}
	if(ans.size()==0) cout<<"Impossible\n";
	else cout<<ans<<"\n";
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cerr<<"start\n";
//	string s,ans;
//	int k;
//	cin>>s>>ans>>k;
//	cout<<check(s,ans,k); 
	int t;
	cin>>C>>t;
	while(t--) solve();
	cerr<<clock()<<" tm\n";
	return 0;
} 
//jmr 好像 AK 了 
//%%% JDScript0117