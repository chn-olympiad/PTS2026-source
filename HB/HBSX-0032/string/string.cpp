#include <bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
bool cmp(string s1,string s2){
	for(int i=0;i<min(s1.size(),s2.size());++i){
		if(s1[i]>s2[i]) return true;
		if(s1[i]<s2[i]) return false;
	}
	return s1.size()>s2.size();
}
queue<string> q;
bool bfs(int now,string S){
	q.push(S);
	while(!q.empty()){
	int cnt=0;
	bool flag=false;
	if(S.size()>=s.size()){	
		for(int i=0;i<S.size()-s.size();++i){
			bool f=true;
			for(int j=0;j<s.size();++j){
				f&=(S[i+j]==s[j]);
			}
			flag|=f;
		}
	}
	if(flag){	
		for(int i=0;i<S.size();++i){
			for(int j=i;j<S.size();++j){
				if(j-i+1>s.size()) continue;
			string ss;
				for(int l=i;l<=j;++l) ss=ss+S[l];
				cnt+=cmp(s,ss);
			}
		}
		if(cnt==k){
			cout<<S<<'\n';
			return true;
		}
	}
	if(S.size()<15){
		S=S+"0";
		q.push(S);
		S[S.size()-1]='1';
		q.push(S);
	}
	}
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	/*if(c>=4&&c<=6){
		while(T--){
			cin>>n>>k>>s;
			if((n+1)*n/2-1>k) puts("Impossible");
			else{
				
			}
		}
		return 0;
	}
	*/
	while(T--){
		while(!q.empty()) q.pop();
		cin>>n>>k>>s;
		string S;
		S.clear();
		if(!bfs(0,S)) puts("Impossible");
		//cout<<"+++\n";
	}
	return 0;
}
