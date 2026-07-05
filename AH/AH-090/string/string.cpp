#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
string ans;
map<string,int>mp;
int minn=1e9;
int getxy(string a,string b){
	int sum=0;
	for(int i=0;i<a.size();i++){
		for(int j=1;j<=a.size()-i;j++){
			string c=a.substr(i,j);
			if(c<b)sum++;
		}
	}
	return sum;
}
int getfr(char c,string a,string b){
	int sum;
	if(c>b[0])return 0;
	if(c<b[0])return a.size()+1;
	if(b.size()==1)return 0;
	sum=1;
	for(int i=0;i<b.size()-2;i++){
		if(a[i]<b[i+1])return a.size()+1;
		else if(a[i]>b[i+1])return sum;
		else sum++;
	}
	if(a[b.size()-1]<b[b.size()-1])return a.size()+1;
	return sum;
}
int getbk(char c,string a,string b){
	int sum=0;
	a=a+c;
	for(int i=0;i<a.size();i++){
		string c=a.substr(i,a.size());
		if(c<b)sum++;
	}
	return sum;
}
bool checkf(char c,string s,int ss){
	return mp[c+s]!=ss+1?(mp[c+s]=ss+1,1):0;
}
bool checkb(char c,string s,int ss){
	return mp[s+c]!=ss+1?(mp[s+c]=ss+1,1):0;
}
queue<pair<string,int> >q;
void bfs(string st,int n,int c,int ss){
	while(!q.empty())q.pop();
	q.push({st,c});
	mp[st]=ss+1;
	while(!q.empty()){
		string str=q.front().first;
		int z=q.front().second;
		q.pop();
		if(z==k){
			cout<<str<<endl;
			return;
		}
		if(z+getfr('0',str,st)<=k&&checkf('0',str,ss))
			q.push({"0"+str,z+getfr('0',str,st)});
		if(z+getbk('0',str,st)<=k&&checkb('0',str,ss))
			q.push({str+"0",z+getbk('0',str,st)});
		if(z+getfr('1',str,st)<=k&&checkf('1',str,ss))
			q.push({"1"+str,z+getfr('1',str,st)});
		if(z+getbk('1',str,st)<=k&&checkb('1',str,ss))
			q.push({str+"1",z+getbk('1',str,st)});
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(s=="0"){
			if(k>0)cout<<"Impossible\n";
			else cout<<"0\n";
			continue;
		}
		int x=getxy(s,s);
		bfs(s,n,x,t);
	}
	return 0;
}
