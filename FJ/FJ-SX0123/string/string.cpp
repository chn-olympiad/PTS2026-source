#include<bits/stdc++.h>
using namespace std;
int n,k;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c<='9'&&c>='0'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
string an,ans;
bool ansb=0;
void yz(string s){
	priority_queue<string> q;
	for(int i=0;i<s.size();i++){
		for(int j=i;j<s.size();j++){
			string ss;
			for(int k=i;k<=j;k++){
				ss+=s[k];
			}
			q.push(ss);
		}
	}
	int ant=0,anl=0;
	bool anbl=0;
	q.push(an);
	while(!q.empty()){
		if(q.top()==an) ant++,anbl=1;
		else if(anbl==1){
			anl++;
		}
		q.pop();
	}
	if(ant>1&&anl==k){
		ans=s;
		ansb=1;
	}
}
void mg(string s,int l){
	if(ansb==1) return;
	if(s.size()==l){
		yz(s);
		return ;
	}
	mg(s+'0',l);
	mg(s+'1',l);
}
void solve(string s,int k){
	for(int i=1;i<=15;i++){
		mg("",i);
		if(ansb==1) return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	c=read(),t=read();
	while(t--){
		n=read();k=read();
		cin>>an;
		if(c<=3){
			ansb=0;
			ans.clear();
			solve(an,k);
			if(ansb==0) cout<<"Impossible\n";
			else cout<<ans<<"\n";
		}
		else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
