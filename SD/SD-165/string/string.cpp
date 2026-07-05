#include<bits/stdc++.h>
using namespace std;
int c;
int n,k;
string t,ans;
string s;
void dfs(int cnt){
	if(cnt<0){
		return;
	}
	bool xx=0;
	for(int i=0;i<=15-cnt-n;i++){
		string ss;
		for(int j=i;j<=i+n-1;j++){
			ss.push_back(t[j]);
		}
		if(ss==s){
			xx=1;
			break;
		}
	}
	if(xx){
		int sum=0;
		for(int i=0;i<=14-cnt;i++){
			string ss;
			for(int j=i;j<=14-cnt;j++){
				ss.push_back(t[j]);
				if(ss<s){
					sum++;
				}else break;
			}
		}
		if(sum==k){
			if(t.size()<ans.size())ans=t;
		}
	}
	t.push_back('0');
	dfs(cnt-1);
	t.pop_back();
	t.push_back('1');
	dfs(cnt-1);
	t.pop_back();
}
void work(){
	cin>>n>>k;
	cin>>s;
	if(c<=3){
		t="";
		ans="";
		for(int i=1;i<=17;i++)ans.push_back(' ');
		dfs(15);
		if(ans.size()==17)cout<<"Impossible\n";
		else cout<<ans<<"\n";
		return;
	}
	if(c<=6){
		k-=n*(n-1)/2;
		if(k<0)cout<<"Impossible\n";
		else if(n==1&&k>0)cout<<"Impossible\n";
		else{
			while(k>=n-1){
				k-=n-1;
				s.push_back('0');
			}
			for(int i=n-1;i>0;i--){
				while(k>i*(i+1)/2){
					s.push_back('1');
					for(int j=1;j<=i;j++)s.push_back('0');
					k-=i*(i+1)/2;
				}
			}
			cout<<s<<"\n";
		}
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int ttt;
	cin>>c>>ttt;
	while(ttt--){
		work();
	}
	return 0;
}
