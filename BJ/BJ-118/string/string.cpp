#include <bits/stdc++.h>
using namespace std;
int readd(){
	char c=getchar();int f=0,fu=1;
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-')fu=-1,c=getchar();
	while(c>='0'&&c<='9')f=f*10+c-'0',c=getchar();
	return f*fu;
}void output(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)output(x/10);
	putchar(x%10+'0');
}
int c,t,n,k;
string s,s2,f;
queue<string> q;
map<string,bool> mp;
bool check(){
	string ff;
	int js=0;
	for(int i = 0;i<f.size();++i){
		ff="";
		for(int j = i;j<f.size();++j){
			ff+=f[j];
			if(ff<s2)++js;
			if(js>k)return 0;
		}
	}
	return js==k;
}
bool qpl(){
	mp[s2]=1;
	string nw;
	while(!q.empty()){
		f=q.front();
		q.pop();
		if(f.size()>15)break;
		if(check()){
			cout<<f<<'\n';
			return 1;
		}
		nw='0'+f;
		if(!mp[nw]){
			mp[nw]=1;
			q.push(nw);
		}
		nw='1'+f;
		if(!mp[nw]){
			mp[nw]=1;
			q.push(nw);
		}
		nw=f+'0';
		if(!mp[nw]){
			mp[nw]=1;
			q.push(nw);
		}
		nw=f+'1';
		if(!mp[nw]){
			mp[nw]=1;
			q.push(nw);
		}
	}
	return 0;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s2;
		if(c==1){
			while(!q.empty())q.pop();
			mp.clear();
			q.push(s2);
			if(!qpl())cout<<"Impossible\n";
		}else if(c==0){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible\n";
				continue;
			}
			int js=n*(n+1)/2-1,len=n;
			cout<<s2;
			while(js<k){
				if(js+min(n-1,len)>k){
					cout<<'1';
					len=0;
				}else{
					cout<<"0";
					js+=min(n-1,len),++len;
				}
			}
			cout<<'\n';
		}
	}
	return 0;
}
/*
g++ string.cpp -O2 -static -std=gnu++14 -o string
*/
