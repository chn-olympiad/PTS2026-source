#include <bits/stdc++.h>
using namespace std;
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
int c,T;
int n,k,L;
string s,p,q;
bool judge(string q){
	int cnt=0;
	for(int l=0;l<q.length();l++){
		string d="";
		for(int k=l;k<q.length();k++){
			d=d+q[k];
			if(d<s) cnt++;
		}
	}
	if(cnt==k) return 1;
	return 0;
}
bool dfs(int dep,int l){
	if(dep==l){
		for(int i=0;i<=l;i++){
			q="";
			for(int j=0;j<i;j++){
				q=q+p[j];
			}
			for(int j=0;j<L;j++){
				q=q+s[j];
			}
			for(int j=i;j<l;j++){
				q=q+p[j];
			}
			if(judge(q)) return 1;
		}
		return 0;
	}
	p[dep]='0';
	if(dfs(dep+1,l)) return 1;
	p[dep]='1';
	if(dfs(dep+1,l)) return 1;
	return 0;
}
void solve1(){
	n=read();
	k=read();
	cin>>s;
	L=s.length();
	for(int l=L;l<=15;l++){
		if(dfs(0,l-L)){
			cout<<q<<endl;
			return;
		}
	}
	cout<<"Impossible\n";
}
void solve2(){
	n=read();
	k=read();
	cin>>s;
	if(k<(n+2)*(n-1)/2){
		cout<<"Impossible\n";
	}else if(((n+2)(n-1)/2-k)%(n-1)!=0){
		cout<<"Impossible\n";
	}else{
		for(int i=1;i<=n;i++) cout<<0;
		for(int i=k;i<(n+2)(n-1)/2;i+=n){
			cout<<0;
		}
		cout<<endl;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		if(c<=3){
			solve1();
		}
		if(c>=4&&c<=6){
			solve2();
		}
	}
	return 0;
}

