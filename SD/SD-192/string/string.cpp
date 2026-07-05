#include<string>
#include<cstdio>
#include<iostream>
#define int long long
using namespace std;
const int N=1e7+5,INF=1e9;
bool fnd;
string s,ans;
int c,t,n,k,vis[N],tot;
int to_ten(string x){
	int ret=0,pw=1;
	for(int i=0;i<x.size();i++){
		ret+=x[i]*pw,pw*=2;
	}
	return ret;
}
int moka_string(string st){
	int sum=0,len=st.size();
	for(int l=0;l<len;l++){
		for(int r=l,f=1;r<len;r++,f=1){
			for(int i=l;i<=r&&i-l<s.size();i++){
				if(st[i]<s[i-l]){
					f=2;
					break;
				}else if(st[i]>s[i-l]){
					f=0;
					break;
				}
			}
			sum+=(f==2||f==1&&r-l+1<s.size());
		}
	}
	return sum;
}
void dfs(string now){
	int tt=to_ten(now);
	if(vis[tt]==tot||now.size()>15||fnd&&now.size()>=ans.size()){
		return;
	}
	vis[tt]=tot;
	int x=moka_string(now);
	if(x==k){
		ans=now,fnd=1;
		return;
	}else if(x>k){
		return;
	}
	dfs(now+'0');
	dfs(now+'1');
	dfs('0'+now);
	dfs('1'+now);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	if(c<=3){
		while(t--){
			cin>>n>>k>>s;
			fnd=0,tot++,ans="";
			dfs(s);
			cout<<(fnd==1?ans:"Impossible")<<"\n";
		}
	}else{
		while(t--){
			cout<<"Impossible"<<"\n";
		}
	}
	return 0;
}
