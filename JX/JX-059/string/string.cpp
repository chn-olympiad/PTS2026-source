#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
bool check(string t){
	int m=(int)t.size(),flg=0;
	long long sum=0;
	for(int i=0;i<m;i++){
		int f2=1;
		for(int j=0;j<n&&i+j<m;j++){
			if(s[j]<t[i+j]){
				f2=0;sum+=j;break;
			}else if(s[j]>t[i+j]){
				f2=0;sum+=m-i;break;
			}
		}
		if(f2){
			if(m-i>=n) flg=1;
			sum+=min(n-1,m-i);
		}
	}
//	if(t=="0101") cerr<<flg<<' '<<sum<<endl;
	return flg==1&&sum==k;
}
namespace BF{
	string ans;int flg;
	void dfs(string now,int m){
		if(m>15) return ;
		
		if(m!=0&&check(now)){
			if(!flg||now.size()<ans.size()) ans=now,flg=1;
		}
		dfs(now+'0',m+1);
		
		dfs(now+'1',m+1);
	}
	void solve(){
		flg=0;dfs("",0);
		if(!flg){cout<<"Impossible"<<endl;return ;}
		cout<<ans<<endl;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		cin>>n>>k;
		cin>>s;
		
		BF::solve();
	}
	return 0;
}
