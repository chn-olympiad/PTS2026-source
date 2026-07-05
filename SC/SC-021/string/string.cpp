#include<bits/stdc++.h>
#define int long long
#define pii  pair<int,int> 
#define pb emplace_back
using namespace std;
int n,k;
string s;
namespace subtask1{
	string t,ans;
	bool flag;
	inline void check(int m){
	  bool f=0;
	  int cnt=0;
	  for(int i=0;i<m;++i){
		string ss="";
		for(int j=i;j<m;++j){
		  ss+=t[j];
		  if(t[j]<s[j-i]||(t[j]==s[j-i]&&j-i<n-1)){
			if(t[j]<s[j-i]){
			  cnt+=m-j;
			  break;
			}
			++cnt;
		  }
		  else if(ss==s){
			f=1;
			break;
		  }
		  else break;
		  if(cnt>k)return;
		}
	  }
	  if(f&&cnt==k&&(!flag||t.size()<ans.size()))ans=t,flag=1;
	}
	inline void solve(){
	  cin>>n>>k>>s;
	  t=ans="",flag=0;
	  for(int len=n;len<=15;++len){
		int limit=1<<len;
		for(int i=0;i<limit;++i){
		  t="";
		  for(int j=0;j<len;++j)t+='0'+((i>>j)&1);
		  check(len);
		  if(flag)break;
		}
	  }
	  if(!flag)cout<<"Impossible\n";
	  else cout<<ans<<"\n";
	}
}
namespace subtask2{
	inline void solve(){
	  cin>>n>>k>>s;
	  int ans=((n*(n+1))>>1)-1;
	  if(ans>k){
		cout<<"Impossible\n";
		return;
	  }
	  string res="";
	  while(1){
	  	int qwq=ans;
	  	string now=s;
		while(qwq<k){
		  int j=1;
		  while(qwq+((j*(j+1))>>1)<=k)++j;
		  --j;
		  if(j>=n)break;
		  qwq+=(j*(j+1))>>1;
		  now+='1';
		  while(j--)now+='0';
		}
		if(qwq==k){
		  if(!res.size()||res.size()>now.size())
			res=now;
		}
		if(ans==k){
		  if(!res.size())res=ans;
		  else if(res.size()>s.size())res=s;
		  break;
		}
		if(ans>k)break;
		s+='0';
		ans+=n-1;
	  }
	  cout<<res<<"\n";
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T=1;
	cin>>c>>T;
	if(c<=3)while(T--)subtask1::solve();
	else while(T--)subtask2::solve();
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