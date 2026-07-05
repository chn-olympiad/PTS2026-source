/*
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

*/
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=207;
int c,T,n,m,k;
string s[N],t;
bool check(string t){
	int cnt=0,num=0;
	for(int i=1;i<=m;i++){
		if(cnt==k&&s[i]==t){
			return 1;
		}
		num++;
		if(s[i+1]!=s[i]) cnt+=num,num=0;
	}
	return 0;
}
bool solve(string p,int n){
	m=0;
	for(int i=1;i<=n;i++){
			string tmp;
			for(int j=i;j<=n;j++){
				tmp.push_back(p[j-1]);
				s[++m]=tmp;
			}
		}
		sort(s+1,s+m+1);
		if(k>=m){
			return 0;
		}
		if(check(t)) return 1;
		else return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>t;
		bool op=0;
		for(int k=1;k<=15;k++){
			for(int i=0;i<(1<<k);i++){
				string p="";
				for(int j=0;j<k;j++) p.push_back((i>>j&1)+48);
				if(solve(p,k)){
					cout<<p<<'\n',op=1;
					break;
				}
			}
			if(op) break;
		}
		if(!op) cout<<"Impossible\n";
	}
	return 0;
}
