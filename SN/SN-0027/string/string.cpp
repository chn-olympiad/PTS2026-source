//Aapwp gxyz 0027
#include<bits/stdc++.h>
using namespace std;
const int maxn=3005;
int id,T,n,k;

string s,t;
multiset<string> st;
int fl;
void dfs(int x,int len){
	if(fl) return;
	if(x==len+1){
		string q;
		st.clear(); 
		for(int l=1;l<=len;l++){
			q=' ';
			q+=t[l];
			st.insert(q);
			for(int r=l+1;r<=len;r++){
				q+=t[r];
				st.insert(q);
			}
		}
		int cnt=0,qwq=0;
		for(auto x:st){
			if(x==s){
				qwq=1;break;
			}
			cnt++;
		}
		if(!qwq) return; 
		if(cnt!=k) return;
		for(int i=1;i<=len;i++) cout<<t[i];
		cout<<'\n';
		fl=1;
		return; 
	}
	t[x]='0',dfs(x+1,len);
	t[x]='1',dfs(x+1,len);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		s=" "+s;
		t[0]=' ';
		fl=0;
		for(int i=n;i<=min(15,2*n);i++){
			dfs(1,i);
			if(fl) break;
		}
		if(!fl) cout<<"Impossible"<<'\n';
	}
}
/*
0 1
1 1
0
*/

