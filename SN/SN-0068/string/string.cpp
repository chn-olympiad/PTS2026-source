//SN-0068张芃浩 西安交通大学附属中学 
#include<bits/stdc++.h>
using namespace std;
string s;
int n,k,c,t;
void work(){
	cin>>n>>k;
	cin>>s;
	if(c>=4&&c<=6){
		if(k==n*(n+1)/2-1)
			cout<<s<<'\n';
		else
			cout<<"Impossible"<<'\n';
	}
	else{
		cout<<"Impossible"<<'\n';
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
		work();
	return 0;
}
