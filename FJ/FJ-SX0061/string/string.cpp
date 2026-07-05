#include<bits/stdc++.h>
using namespace std;
int c,TTT,n,kk,Max=0;
string s,str="Impossible";
vector<char>t;
vector<char>ans;
int check(){
	int N=t.size(),cnt=0;
	bool vis=false;
	for(int l=0;l<N;++l)for(int r=l;r<N&&r-l+1<=n;++r){
		if(s[r-l]==t[r]){
			if(r-l+1!=n)++cnt;
			else vis=true;
		}else if(s[r-l]>t[r]){
			cnt+=(N-r);
			break;
		}else break;
	}
	//cout<<" ";
	//for(auto i:t)cout<<i;
	//cout<<"\n"<<cnt<<" "<<vis<<"\n";
	if(cnt>kk)return 2;
	if(!vis||cnt<kk)return 0;
	return 1;
}
void dfs(int k){
	if(k>=Max)return;
	int id=check();
	if(k==Max-1){
		if(id==1){
			ans.clear(),Max=t.size();
			for(auto i:t)ans.emplace_back(i);
		}
		return;
	}
	if(id==1){
		ans.clear(),Max=t.size();
		for(auto i:t)ans.emplace_back(i);
		return;
	}
	if(id==2)return;
	t.emplace_back('1'),dfs(k+1),t.pop_back();
	t.emplace_back('0'),dfs(k+1),t.pop_back();
	return;
}
void test(){
	t.clear(),ans.clear();
	if(0<=c&&c<=3)Max=16;
	else Max=n*10;
	cin>>n>>kk>>s;
	for(auto i:str)ans.emplace_back(i);
	dfs(0);
	for(auto i:ans)cout<<i;
	cout<<"\n";
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>TTT;
	while(TTT--)test();
	return 0;
}
