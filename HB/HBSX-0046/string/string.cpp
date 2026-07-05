//~ #include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
using namespace std;
constexpr const int N=200,K=3000;
int n,k,m;
int s[N+1],t[N+1];
bool ans;
bool equal(int l,int r){
	bool ans=true;
	for(int i=l;i<=r;i++){
		if(s[i-l+1]!=t[i]){
			ans=false;
			break;
		}
	}
	return ans;
}
bool leq(int l,int r){
	//~ cerr<<"leq("<<l<<","<<r<<")=";
	bool ans=true;
	for(int i=l;i<=min(r,n+l-1)+1;i++){
		if(i==min(r,n+l-1)+1){
			ans=r-l+1<n;
			break;
		}
		if(t[i]<s[i-l+1]){
			break;
		}else if(t[i]>s[i-l+1]){
			ans=false;
			break;
		}
	}
	//~ cerr<<ans<<'\n';
	return ans;
}
bool check(){
	bool flag=false;
	for(int l=1,r=n;r<=m;l++,r++){
		if(equal(l,r)){
			flag=true;
		}
	}
	if(!flag){
		return false;
	}
	//~ cerr<<"equal.\n";
	//~ for(int i=1;i<=m;i++){
		//~ cerr<<t[i];
	//~ }
	//~ cerr<<'\n';
	int cnt=0;
	for(int l=1;l<=m;l++){
		for(int r=l;r<=m;r++){
			//~ cerr<<"("<<l<<","<<r<<"):\n";
			//~ cerr<<"leq="<<leq(l,r)<<'\n';
			cnt+=leq(l,r);
			if(cnt>k){
				return false;
			}
		}
	}
	//~ cerr<<"cnt="<<cnt<<'\n';
	//~ cerr<<"return "<<(cnt==k)<<'\n';
	return cnt==k;
}
void dfs(int p){
	if(p>m){
		ans=check();
		return;
	}
	t[p]=0;
	dfs(p+1);
	if(ans){
		return;
	}
	t[p]=1;
	dfs(p+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char ch;
			cin>>ch;
			s[i]=ch^'0';
		}
		//~ m=4;
		//~ t[2]=1;
		//~ t[4]=1;
		//~ check();
		//~ return 0;
		ans=false;
		for(m=n;m<=15;m++){
			dfs(1);
			if(ans){
				break;
			}
		}
		if(ans){
			for(int i=1;i<=m;i++){
				cout<<t[i];
			}
			cout<<'\n';
		}else{
			cout<<"Impossible\n";
		}
	}
	
	cout.flush();
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
/*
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

10
Impossible
0101
011100
001100
*/

