#include<bits/stdc++.h>
using namespace std;
int c,T,n,k;
string s;
string ans;
bool flg;
queue<pair<int,string> >q;

void bfs(){
	q.push({1,"1"}),q.push({1,"0"});
	while(q.size()){
		auto t=q.front();
		q.pop();
		if(t.first>15){
			ans="Impossile";
			return;
		}
		int l=0;
		for(int p=0;p<t.first;++p)
			for(int j=p;j<t.first;++j)
				if(s>t.second.substr(p,j-p+1))
					++l;
		if(l==k){
			ans=t.second;
			return;
		}
		q.push({t.first+1,t.second+'1'});
		q.push({t.first+1,t.second+'0'});
	}
//	if(i>15)
//		return;
//	int t=0;
//	for(int p=0;p<i;++p)
//		for(int j=p;j<i;++j)
//			if(s>ans.substr(p,j-p+1))
//				++t;
//	if(t==k){
//		flg=true;
//		f=ans;
//		return;
//	}
//	ans+='1';
//	dfs(i+1);
//	ans[i]='0';
//	dfs(i+1);
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		ans="";
		flg=false;
		cin>>n>>k;
		cin>>s;
		bfs();
		cout<<ans<<"\n";
	}
	return 0;
}
