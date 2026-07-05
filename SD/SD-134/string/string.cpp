#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s,w="Impossible";
unordered_map<string,bool>z;
void dfs(string a){
	//cout<<a<<' ';
	if(z[a]||a.size()>15)	return;
	z[a]=1;
	int cnt=0,q;
	for(int i=0;i<a.size();i++){
		q=a.size();
		for(int j=0;j<s.size();j++){
			if(a[i+j]<s[j]){
				q=i+j;
				break; 
			}
			else	if(a[i+j]>s[j])	break;
			if(q==a.size()&&j!=s.size()-1)	cnt++;
		}
		cnt+=a.size()-q;
	}
	if(cnt==k){
		if(w.size()>a.size()||w[0]=='I')w=a;
		return ;
	}
	dfs(a+'0');
	dfs(a+'1');
	dfs('1'+a);
	dfs('0'+a);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		z.clear();
		w="Impossible";
		cin>>n>>k;
		cin>>s;
		dfs(s);
		cout<<w<<'\n';
	}
	return 0;
}

