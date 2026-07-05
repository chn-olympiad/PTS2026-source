#include<bits/stdc++.h>
using namespace std;
const int N = 205;
int a[N],b[N],c,T,n,m;
deque<int>vec;
bool Flg;
string ans;
void dfs(string s){
	if(Flg)return ;
	if(vec.size() == m){
		
		vector<int>tmp;
		while(vec.size()){
			tmp.push_back(vec.front());
			vec.pop_front();
		}
		bool flg = true;
		for(int i = 1;i <= m;i ++){
			if(b[i] != tmp[i - 1]){
				flg = false;
				break;
			}
		}
		  
		Flg |= flg;
		if(Flg)ans = s;
		for(int v : tmp){
			vec.push_back(v);
		}
	
		return ;
	}
	int x = vec.front();
	vec.pop_front();
	int y = vec.front();
	vec.pop_front();
	vec.push_back(x^y);
	dfs(s + '0');
	vec.pop_back();
	vec.push_front(x);
	vec.push_front(y);
	
	x = vec.back();
	vec.pop_back();
	y = vec.back();
	vec.pop_back();
	vec.push_front(x^y);
	dfs(s + '1');
	vec.pop_front();
	vec.push_back(x);
	vec.push_back(y);
} 
int main(){
	freopen("night1.in","r",stdin);
	
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c >> T;
	
	while(T --){
		Flg = false;
		vec.clear();
		cin >> n >> m;
		ans = "";
		for(int i = 1;i <= n;i ++){
			cin >> a[i];
			vec.push_back(a[i]);
		}
		for(int i = 1;i <= m;i ++){
			cin >> b[i];
		}
		
		dfs("");
		if(Flg){
			cout << "Yes\n";
			cout << ans << "\n";
		}
		else{
			cout << "No\n";
		}
		
	}

	
	
	
	
	
	
	
	
	return 0;
} 
