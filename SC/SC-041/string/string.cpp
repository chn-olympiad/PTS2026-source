#include<bits/stdc++.h>

using namespace std;

using i64=long long;

const i64 mod=998244353;

const int N=21;



ifstream fin("string.in");

ofstream fout("string.out");

#define cin fin

#define cout fout



int sid,n,k;

string s;



string t,ans;

void dfs(int u,int ss){

	if(t.find(s)!=-1){

		int cnt=0;

		for(int i=0;i<t.size();++i){

			for(int j=0;j<s.size()&&i+j<t.size();++j){

				if(t[i+j]>s[j]) break;

				if(t[i+j]<s[j]){

					cnt+=t.size()-i-j;

					break;

				}

				cnt+=(j+1<s.size());

			}

		}

		if(cnt==k&&(ans.empty()||t.size()<ans.size())) ans=t;

	}

	if(sid<=3&&u>15) return;

	if(sid<=6&&u>500) return;

	if(sid<=6&&ss&&(u-ss)>=7)return;

	if(!ans.empty()&&u>ans.size()) return;

	t.push_back('0');

	dfs(u+1,ss);

	if(sid<=3||(sid<=6&&(!ss||(u-ss)<=7))){

		t.back()='1';

		dfs(u+1,ss?ss:u);

	}

	t.pop_back();

}



void work(){

	cin>>n>>k>>s;

	ans.clear();

	dfs(1,0);

	if(ans.empty()){

		cout<<"Impossible\n";

	} else cout<<ans<<"\n";

}



signed main(){

	int t;

	for(cin>>sid>>t;t--;work());

	return 0;

}





struct Code{

	Code(){ ios::sync_with_stdio(0),cin.tie(0),cout.tie(0); }

	~Code(){ cout.flush(); }

};

