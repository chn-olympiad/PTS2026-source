#include<cstdio>
#include<iostream>
#include<unordered_map>
#include<queue>
using std::cin;
using std::cout;
using std::string;
using std::unordered_map;
using std::queue;
const int N=205;
int MIN(int x,int y){return x<y?x:y;}
int c,t,n,k;
string s;
unordered_map<string,bool>mp;
bool check(string str){
	int tot=0;
	int len=str.size();
	for(int i=0;i<len;i++){
		string now="";
		for(int j=i;j<len;j++){
			now+=str[j];
			if(now<s) tot++;
		}
	}
	return tot==k;
}
void bfs(){
	queue<string>q;
	q.push(s);
	mp[s]=1;
	while(!q.empty()){
		string str=q.front();
		q.pop();
		if(check(str)){
			cout<<str<<'\n';
			return;
		}
		string nxt="";
		nxt='0'+str;
		if(!mp[nxt]) mp[nxt]=1,q.push(nxt);
		nxt='1'+str;
		if(!mp[nxt]) mp[nxt]=1,q.push(nxt);
		nxt=str+'0';
		if(!mp[nxt]) mp[nxt]=1,q.push(nxt);
		nxt=str+'1';
		if(!mp[nxt]) mp[nxt]=1,q.push(nxt);
	}
	puts("can not find");
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		mp.clear();
		scanf("%d%d",&n,&k);
		cin>>s;
		bool allzero=1;
		int len=s.size();
		for(int i=0;i<len;i++) allzero&=s[i]=='0';
		if(allzero){
			if(n==1||n*(n+1)/2-1>k) puts("Impossible");
			else{
				int now=0;
				while(k){
					if(k<(now==n-1?now:now+1)){
						putchar('1');
						now=0;
						continue;
					}
					putchar('0');
					if(now<n-1) now++;
					k-=now;
				}
				puts("");
			}
			continue;
		}
		bfs();
	}
	return 0;
}
