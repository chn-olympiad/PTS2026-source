//GZ-016 李星宸
//遵义市第四中学 
#include "perm.h"
#include <bits/stdc++.h>


void init(int c, int t){
	return;
}

std::vector<int> perm(int n){
	
	long long mp[40000];
	long long vis[40000];
	long long temp[40000];
	memset(mp , 0, sizeof(mp));
	memset(vis, 0, sizeof(vis));
	memset(temp, 0, sizeof(temp));
	
	long long head = 0;
	long long tail = n - 1;
	long long _now;
	long long _top = n - 1;
	bool pre_nxt;//0为从前往后，1为从后往前 
	std::vector<int> ans;
	
	mp[0] = query(1, n - 1);
	mp[n - 1] = query(0, n - 2);
	
	temp[0] = mp[0];
	temp[n - 1] = mp[n - 1];
	
	vis[mp[0]] = 1;
	vis[mp[n - 1]] = 1;
	if(mp[0] > mp[n - 1]){
		pre_nxt = 0;
		_now = mp[n - 1];
	}else{
		pre_nxt = 1;
		_now = mp[0];
	}
	long long cnt = 0;
	while(head < tail){
		
		if(!pre_nxt){//从前往后 
			head++;
			cnt++;
			if(head >= tail){
				break;
			}
			temp[head] = query(head + 1, tail);
			if(temp[head] != temp[head - 1]){
				mp[head] = temp[head];
				if(mp[head] < _now){
					pre_nxt = !pre_nxt;
					_now = mp[head];
				}
			}else{
				while(vis[_top] && _top >= 0){
					_top--;
				}
				mp[head] = _top;
			}
			vis[mp[head]] = 1;
		}else{//从后往前 
			tail--;
			if(head >= tail){
				break;
			}
			temp[tail] = query(head, tail - 1);
			if(temp[tail] != temp[tail + 1]){
				mp[tail] = temp[tail];
				if(mp[tail] < _now){
					pre_nxt = !pre_nxt;
					_now = mp[tail];
				}
			}else{
				while(vis[_top] && _top >= 0){
					_top--;
				}
				mp[tail] = _top;

			}
			vis[mp[tail]] = 1;	
		
		}
	}
	
	for(int i = 0; i <= n - 1; i++){
		ans.push_back(mp[i]);
	}
	return ans;
}
