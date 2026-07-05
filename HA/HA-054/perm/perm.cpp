/*

*/

#include<bits/stdc++.h>
#include "perm.h"

using namespace std;
typedef long long ll;
const int N = 1e5 + 10;
int L, R;


void init(int c, int t){
	
}

std::vector<int> perm(int n){
	vector<int> ans(n);
	for(int i = 0; i < n; i++)ans[i] = -1;
	
	int mid = 0, left = 0, right = n - 1;
	while(left <= right){
		int mid = (left + right) >> 1;
		if(query(left, mid) > 0){
			right = mid - 1;
		}
		else{
			left = mid + 1;
		}
	}
	ans[left] = 0;
	L = R = left;
	
	//cout << L << " " << R << '\n';
	                   
	if(L == 0){
		int num = 1, _id = 0, k = 0;
		for(int i = 1; i < n; i++){
			int cnt = query(0, i);
			if(cnt >= num + 1){
				//cout << i << " cnt:" << cnt << " k:" << k  << " num:" << num << '\n';
				ans[i] = num;
				for(int j = num + 1; j <= cnt - 1;){
					
//					cout << " k:" << k << '\n';
					k++;
					if(ans[k] != -1)continue;
					ans[k] = j; 
					j++;
				}
				num = cnt;
			}
		}
//		for(auto v : ans)cout << v << " ";
//		cout << '\n';
		return ans;
	}
	
	if(n > 10000){
		int num = 1;
		for(int i = 1; i < n; i++){
			if(R + 1 < n){
				if(query(L, R + 1) == num + 1){
					ans[R + 1] = num;
					R++;
				}
				else{
					ans[L - 1] = num;
					L--;
				}
			}
			else{
				if(query(L - 1, R) == num + 1){
					ans[L - 1] = num;
					L--;
				}
				else{
					ans[R + 1] = num;
					R++;
				}
			}
		}
		return ans;
	}
	
	for(int i = 1; i < n; i++){
		bool flag = 0;
		if(query(L, R) >= i + 1){
			for(int j = L + 1; j < R; j++){
				if(ans[j] != -1)continue;
				ans[j] = i;
				flag = true;
				break;
			}
			continue;
		}
		
		if(flag)continue;
		
		if(L - 1 >= 0){
			for(int j = L - 1; j >= 0; j--){
				if(query(j, R) >= i + 1){
					ans[j] = i;
					flag = 1;
					L = j;
					break;
				}
			}
		}
		
		
		if(flag)continue;
		
		if(R + 1 < n){
			for(int j = R + 1; j < n; j++){
				if(query(L, j) >= i + 1){
					ans[j] = i;
					R = j;
					break;
				}
			}
		}
		
	}
	
	return ans;
}       
/*
0 1
6
4 2 3 5 0 1
*/                    
                            