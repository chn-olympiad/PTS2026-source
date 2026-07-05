#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
const int N=10005;
int kkksc03,T;
int n,k;
ull hall;
int a[N];
string str;ull h[N];
ull hsh(int l,int r){return h[r]-(h[l-1]<<(r-l+1));}
int m;

int check(string s){
	m=s.size();
	int ret=0;
	for(int i=1;i<=m;i++)h[i]=h[i-1]*2+(s[i-1]-'0');
	for(int i=1;i<=m;i++)for(int j=i;j<=m;j++)if(hsh(i,j)<hall)ret++;
	return ret;
}
string ans;
void bfs(){
	deque<pair<string,bool> >q;
	q.push_back({"",false});
	while(q.size()){
		string s=q.front().first;//cout<<s<<" ";
		bool v=q.front().second;
		q.pop_front();
		if(s.size()-v*n>20){
		
			continue ;
		}
		if(v){
			int num=check(s);
			if(num==k){
				if(ans.size()==0||ans.size()>s.size())ans=s;
			}
			if(num>=k)continue;
			q.push_front({s+"0",1});
			q.push_front({s+"1",1});
		}
		else{
			q.push_back({s+"0",0});
			q.push_back({s+"1",0});
			q.push_front({s+str,1});
		}
	}
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>kkksc03>>T;
	while(T--){hall=0;
		cin>>n>>k;
		cin>>str;
		for(int i=1;i<=n;i++){
			a[i]=str[i-1]-'0';
			hall=hall*1+a[i];
		}
		ans="";
		bfs();
		if(ans.size()==0)cout<<"Impossible\n";
		else cout<<ans<<"\n";
	}
	return 0;
}/*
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
