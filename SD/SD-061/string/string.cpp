#include<iostream>
#include<vector>
#include<queue>
#include<string>
#include<set>
using namespace std;
int C,T,n,m;
string s;
namespace subtask1{
	bool check(const string &t){
		int cnt=0;
//		cerr<<t<<'\n';
		for(int i=0;i<t.length();++i){
			for(int j=i;j<t.length();++j){
				bool flag=false;
				for(int k=0;k<=max(n-1,j-i);++k){
					if(k>=n){
						flag=false;
						break; 
					}
					if(k>j-i){
						flag=true;
						break;
					}
					if(s[k]!=t[i+k]){
						flag=t[i+k]<s[k];
						break;
					}
				}
				cnt+=flag;
//				if(cnt>m)return false;
			}
		}
//		cerr<<"cnt="<<cnt<<"\n";
		return cnt==m;
	}
	void solve(){
		set<string>vis;
		queue<string>q;
		q.push(s);
		while(!q.empty()){
			string t=q.front();
			q.pop();
			if(vis.count(t))continue;
			vis.insert(t);
			if(check(t)){
				cout<<t<<'\n';
				return;
			}
			if(t.length()<15){
				q.push('0'+t);
				q.push('1'+t);
				q.push(t+'0');
				q.push(t+'1');
			}
		}
		cout<<"Impossible\n";
	}
};
namespace subtask2{
	void solve(){
		for(int i=n;;++i){
			int cnt=0;
			for(int j=1;j<i;++j)cnt+=j*(i-j+1);
//			cerr<<"cnt="<<cnt<<"\n";
			if(cnt>m){
				cout<<"Impossible\n";
				return;
			}
			if(cnt==m){
				for(int j=1;j<=i;++j)cout<<'0';
				cout<<'\n';
				return;
			}
		} 
	}
}
void solve(){
//	cerr<<"==========\n";
	cin>>n>>m>>s;
	subtask1::solve();
}
int main(){
//	freopen("string.err","w",stderr);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>C>>T;
	while(T--)solve();
	return 0;
}
