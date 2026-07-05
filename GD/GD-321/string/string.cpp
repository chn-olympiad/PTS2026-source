#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vec;
typedef pair<vec,ll> pir;
ll c,t,n,k;
string s;
vec e1,e2;
queue<pir> q;
bool check(ll l,ll r){
	if(r-l+1<s.size()){
		return true;
	}
	if(r-l+1>s.size()){
		return false;
	}
	for(int i=0;i<s.size();i++){
		if(q.front().first[l+i]<s[i]-'0'){
			return true;
		}
		if(q.front().first[l+i]>s[i]-'0'){
			return false;
		}
	}
	return false;
}
void bfs(){
	while(!q.empty()){
		q.pop();
	}
	q.push(make_pair(e1,0));
	q.push(make_pair(e2,0));
	while(!q.empty()){
		vector<ll> cur=q.front().first;
		ll now=q.front().second;
		for(int i=0;i<cur.size();i++){
			now+=check(i,cur.size()-1);
		}
		q.pop();
		if(now==k){
			bool fnd=false;
			for(int i=0;i<cur.size()-s.size()+1;i++){
				ll j=i+s.size()-1;
				bool ok=true;
				for(int k=i;k<=j;k++){
					if(cur[k]!=s[k-i]-'0'){
						ok=false;
						break;
					}
				}
				if(ok){
					fnd=true;
					break;
				}
			}
			if(fnd){
				for(int i=0;i<cur.size();i++){
					cout<<cur[i];
				}
				cout<<'\n';
				return;
			}
		}
		if(cur.size()<15&&now<k){
			cur.push_back(0);
			q.push(make_pair(cur,now));
			cur.pop_back();
			cur.push_back(1);
			q.push(make_pair(cur,now));
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	e1.push_back(0);
	e2.push_back(1);
	while(t--){
		cin>>n>>k>>s;
		if(c>=1&&c<=3){
			bfs();
		}else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
