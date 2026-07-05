#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,k;
string s;
int ii,jj;
string s0,p;
bool ans=0;
bool check(string l){
	int cnt=0;
	string m;
	for(int i=0;i<l.size();i++){
		m.clear();
		for(int j=i;j<l.size();j++){
			m.push_back(l[j]);
			if(m<s)cnt++;
		}
	}
	return cnt==k;
}
void dfs(int step){
	if(ans==1)return;
	if(step==ii+jj){
		p="";
		for(int i=0;i<ii;i++)p.push_back(s0[i]);
		p+=s;
		for(int i=ii;i<ii+jj;i++)p.push_back(s0[i]);
		if(check(p)){
			ans=1;
		}
		return;
	}
	s0.push_back('0');
	dfs(step+1);
	if(ans==1)return;
	s0[s0.size()-1]='1';
	dfs(step+1);
	if(ans==1)return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(4<=c&&c<=6){
			int m=k-n*(n+1)/2+1;
			if(m<0||n==1)cout<<"Impossible\n";
			else{
				cout<<s;
				while(m--)cout<<"10";
				cout<<'\n';
			}
			continue;
		}
		else{
			for(int l=s.size();l<=15;l++){
				for(ii=0;ii<=l-s.size();ii++){
					for(jj=0;jj<=l-s.size()-ii;jj++){
						ans=0;
						s0.clear();
						dfs(0);
						if(ans){
							break;
						}
					}
					if(ans){
						break;
					}
				}
				if(ans){
					break;
				}
			}
			if(ans){
				cout<<p<<'\n';
			}else cout<<"Impossible\n";
		}
	}
	return 0;
}
