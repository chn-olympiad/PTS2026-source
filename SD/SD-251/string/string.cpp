#include<bits/stdc++.h> 
using namespace std;
typedef long long ll;
const int N = 3005;
int c,T,n,k,a[N],to[N];
int val[N],w[N],f[N][N],fr[N][N];
vector<int>Ans;
bool Flg;
string s;
void dfs(int x,int len){
	if(Flg)return ;
	if(x == len + 1){
		int Num = 0;
		bool flg1 = false,flg2 = false;
		
		for(int i = 1;i <= len - n + 1;i ++){
			bool tmp = true;
			int id = 0;
			for(int j = i;j <= i + n - 1;j ++){
				id ++;
				if(a[j] != to[id])tmp = false;
			}
			flg1 |= tmp;
		}
		
		if(!flg1)return ;
		
		for(int i = 1;i <= len;i ++){
			string tmp = "";
			for(int j = i;j <= len;j ++){
				char now = a[j] + '0';
				tmp += now;
				if(tmp < s){
					Num ++;
				}
			}
		}
		
		if(Num == k)flg2 = true;
		
		if(flg1 && flg2){
			Flg = true;
			for(int i = 1;i <= len;i ++){
				cout << a[i];
			}
			cout << "\n";
		}
		return ;
	}
	a[x] = 0;
	dfs(x + 1,len);
	a[x] = 1;
	dfs(x + 1,len);
	
}
ll cal(int x){
	if(x < n){
		return (x + 1) * x / 2;
	}
	else{
		int id = x - n + 1;
		int l = x - id;
		return id * (n - 1) + n * l / 2; 
	}
}
//void print(int i,int j){
//	int lst = fr[i][j];
//	if(lst == 0){
//		return ;
//	}
//	Ans.push_back(lst);
//	
//	print(lst,j - val[lst]);
//	
//}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
		


	cin >> c >> T;
	
	
	while(T --){
		
		cin >> n >> k;
		cin >> s;
		
		if(c == 0 || c == 2 || c == 3){
			for(int i = 1;i <= n;i ++){
				to[i] = s[i - 1] - '0';
			}
			
			for(int len = n;len <= 15;len ++){
				if(!Flg)dfs(1,len);
			}
			if(!Flg)cout << "Impossible\n";
			
			for(int i = 1;i <= n;i ++){
				to[i] = 0;
			}
			Flg = false;
		}
		else if(c == 4 || c == 5 || c == 6){
			if(n == 1 || cal(n) > k){
				cout << "Impossible\n";
				continue;
			}
		    else if(cal(n) == k){
		     	cout << s << "\n";
		     	continue;
			}	
			else{
//				int Max;
//				for(int i = 1;i <= 3000;i ++){
//					if(cal(i) > k){
//						Max = i - 1;
//						break;
//					}
//					val[i] = cal(i);
//					w[i] = i + 1;
//				}
//				for(int i = 0;i <= Max;i ++){
//					for(int j = 1;j <= k;j ++){
//						f[i][j] = 1e9 + 7;
//						fr[i][j] = 0;
//					}
//					
//				}
//				for(int i = 1;i <= Max;i ++){
//					for(int j = 1;j <= k;j ++){
//					f[i][j] = f[i - 1][j];
//						fr[i][j] = i - 1;
//					}
//					for(int j = val[i];j <= k;j ++){
//						if(f[i][j] > f[i][j - val[i]] + w[i]){
//							
//							f[i][j] = f[i][j - val[i]] + w[i];
//							fr[i][j] = i; 
//						}
//					}
//				}
//				
//				print(n,k);
//				
//				for(int i = Ans.size() - 1;i >= 0;i --){
//					
//					if(i == 0){
//						for(int j = 1;j <= Ans[i];j ++){
//							cout << "0";
//						}
//						cout << "\n";
//					}
//					else{
//						for(int j = 1;j <= Ans[i];j ++){
//							cout << "0";
//						}
//						cout << "1";
//					}
//				}
//				
//				
//				
//				
//				
//				
//				
//				
				cout << s;
				int lst = n;
				while(1){
					if(k == 0){
						break;
					} 
					string tmp = "";
					for(int i = 0;i <= 3000;i ++){
						if(cal(i + lst) == k){
							lst = 0;
							k = 0;
							tmp += '0';
							cout << tmp << "\n"; 
							break;
						} 
						else if(cal(i + lst) > k){
							k -= cal(i + lst - 1);
							cout << tmp;
							cout << "1";
							lst = 0;
							break;
						}
						else{
							tmp += '0';
						}
					}
				}
			}
		}
			
		
	}

	

	
	
	return 0;
}
