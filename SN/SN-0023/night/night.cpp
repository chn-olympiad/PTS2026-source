//SN-0023 蒋欣晨 b1-54 西安高新一中实验中学 
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 7;

int n, m, b[N], a[N];
int c, t;
bool flag;

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin>>c>>t;
	while(t--){
		flag = false;
		cin>>n>>m;
		int inp;
		for(int i = 1; i <= n; i++){
			cin>>a[i];
		}
		for(int i = 1; i <= m; i++) cin>>b[i];
		for(int k = 0; k < (1 << (n - m)); k++){
			deque<int> q;
			for(int i = 1; i <= n; i++) q.push_back(a[i]);
			for(int p = 0; p < (n - m); p++){
				if((k >> p) & 1){
					int tmp = q.front();
					q.pop_front();
					tmp ^= q.front();
					q.pop_front();
					q.push_back(tmp);
				}else{
					int tmp = q.back();
					q.pop_back();
					tmp ^= q.back();
					q.pop_back();
					q.push_front(tmp);
				}
			}
			for(int i = 1; i <= m; i++){
				if(b[i] != q.front()){
					flag = true;
					break;
				}
				q.pop_front();
			}
			if(flag){
				flag = false;
				continue;
			}
			cout<<"Yes\n";
			for(int p = 0; p < (n - m); p++){
				if((k >> p) & 1){
					cout<<"1 ";
				}else{
					cout<<"2 ";
				}
			}
			cout<<'\n';
			flag = true;
			break;
		}
		if(!flag) cout<<"No\n";
	}
	return 0;
}
