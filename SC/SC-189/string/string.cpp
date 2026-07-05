#include<bits/stdc++.h>
using namespace std;
unordered_map<string,bool> mp;
string s,ans;
bool flag;
int c,T,n,K,yu,mx;
inline string read_str(){
	string res="";
	char ch=getchar();
	while(ch!='0'&&ch!='1'){
		ch=getchar();
	}
	while(ch=='0'||ch=='1'){
		res+=ch;
		ch=getchar();
	}
	return res;
}
inline void print_str(string s){
	for(int i=0;i<s.size();++i){
		putchar(s[i]);
	}
	putchar('\n');
}
inline long long read(){
	char ch=getchar();
	long long res=0;
	int f=1;
	while(!isdigit(ch)){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(isdigit(ch)){
		res=(res<<1)+(res<<3)+(ch^48);
		ch=getchar();
	}
	return res*f;
}
inline void print(long long x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		print(x/10);
	}
	putchar((x%10)^48);
}
inline void dfs(string now){
	if(now.size()>yu){
		return;
	}
	if(mp.find(now)==mp.end()){
		mp[now]=1;
	}
	else{
		return;
	}
//	cout<<"now = "<<now<<'\n';
	string sub;
	int cnt=0;
	for(int len=1;len<=now.size();++len){
		for(int i=0;i+len-1<now.size();++i){
			sub=now.substr(i,len);
//			cout<<"sub = "<<sub<<'\n';
			cnt+=(sub<s);
		}
	}
//	cout<<"cnt = "<<cnt<<'\n';
	if(cnt==K){
		if(now.size()<mx){
			ans=now;
			mx=now.size();
		}
		flag=1;
		return;
	}
	string temp;
	temp='0'+now;
	dfs(temp);
	temp='1'+now;
	dfs(temp);
	temp=now+'0';
	dfs(temp);
	temp=now+'1';
	dfs(temp);
}
inline void solve(){
	mp.clear();
	flag=0;
	mx=3000;
	if(1<=c&&c<=3){
		yu=min(n+K,15);
		dfs(s);
	}
	else if(4<=c&&c<=6){
		int had=((n+2)*(n-1))>>1;
		if(had==K){
			flag=1;
			ans=s;
		}
		else if(had<K){
			yu=n+K;
			dfs(s);
		}
		else{
			ans="";
		}
	}
	else if(7<=c&&c<=9){
		int had=((n+2)*(n-1))>>1;
		if(had==K){
			flag=1;
			ans=s;
		}
		else if(had<K){
			yu=n+K;
			dfs(s);
		}
		else{
			ans="";
		}
	}
	else{
		yu=n+K;
		dfs(s);
	}
	if(flag){
		print_str(ans);
	}
	else{
		fputs("Impossible\n",stdout);
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		n=read();
		K=read();
		s=read_str();
		solve();
	}
	return 0;
}
/*

Input#1:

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

Ouput#1:

10
Impossible
0101
011100
001100

*/