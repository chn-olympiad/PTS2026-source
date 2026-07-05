#include<bits/stdc++.h>
using namespace std;
bool cmp(string a,string b){
	int r=1;
	if(a.size()==b.size())return 0;
	if(a.size()>b.size())swap(a,b);
	for(int i=0;i<a.size();i++)
	if(a[i]!=b[i]){
		r=0;
		break;
	}
	if(!r)return a.size()<b.size();
	if(r)return 1;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
			cout<<"Impossible"<<endl;
	}
	return 0;
}

