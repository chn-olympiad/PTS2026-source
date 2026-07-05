#include<iostream>
#include<cstdio>
#include<string>
using namespace std;
int C,_,n,k;	string str,res;
inline bool dfs(int dep,string cur){
	if(!dep){
		bool flag=false;
		for(int i=0;i<=cur.size()-str.size();i++)
			if(cur.substr(i,str.size())==str){
				flag=true;	break;
			}
		if(!flag)
			return false;
		int cnt=0;
		for(int l=0;(l<cur.size())&&(cnt<=k);l++)
			for(int r=l;r<cur.size();r++)
				if(cur.substr(l,r-l+1)<str)
					if((++cnt)>k)
						break;
		if(cnt==k){
			res=cur;	return true;
		}
		return false;
	}
	if(dfs(dep-1,cur+'0'))
		return true;
	if(dfs(dep-1,cur+'1'))
		return true;
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	for(cin>>C>>_;_--;){
		cin>>n>>k>>str;
		bool flag=false;
		for(int dep=str.size();dep<=17;dep++){
			res="";
			if(dfs(dep,"")){
				cout<<res<<endl;
				flag=true;	break;
			}
		}
		if(!flag)
			cout<<"Impossible"<<endl;
	}
	return 0;
}