#include <bits/stdc++.h>
using namespace std;
const int inf=1e9;
int n,k,flag;
vector<int>x,y,ans;
string s;
void clear(){
	x.clear();
	ans.clear();
	flag=0;
}
int calc(){
	int res=0;bool f=0;
	for(int i=0;i<y.size();i++){
		int pos=-1,l=0;
		for(int j=0;j<x.size();j++){
			if(i+j<y.size()){
				if(y[i+j]==x[j])l++;
				else break;
			}
		}
		if(l==x.size()){
			f=1;
			res+=l-1;
		}else{
			if(i+l>=y.size())res+=l;
			else{
				res+=l;
				if(y[i+l]<x[l])res+=y.size()-i-l;
			}
		}
	}
	if(!f)return inf;
	return res;
}
void work(){
	cin>>n>>k;
	cin>>s;
	for(int i=0;i<n;i++)x.push_back(s[i]-'0');
	for(int i=n;i<=15;i++){
		int mn=inf,val;
		for(int S=0;S<(1<<i);S++){
			int T=S,val;
			for(int j=i;j>0;j--)y.push_back(T&1),T/=2;
			reverse(y.begin(),y.end());
			val=calc();
			if(val==k){
				ans=y;flag=1;
				break;
			}else mn=min(mn,val);
			y.clear();
		}
		if(mn>k)break;
	}
	if(flag){
		for(auto v:ans)cout<<v;cout<<endl;
	}
	else cout<<"Impossible"<<'\n';
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		work();
		clear();
	}
	return 0;
} 
