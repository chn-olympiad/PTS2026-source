//GZ-014 贵阳市南明区李端棻中学 姜铭灿 
#include "perm.h"
#include <map>
#include <cstring>
using namespace std;

int STATE;
void init(int c, int t) {
	if(c <= 3) STATE = 1;
	else if(c <= 8) STATE = 2;
	else if(c <= 10) STATE = 3;
	else if(c <= 12) STATE = 4;
	else if(c <= 14) STATE = 5;
	else STATE = 6;
    return;
}

int N;
map <long long, int> mp;
int MEX(int l, int r){
	if(mp.count((l + 1) * 30002ll + r + 1)) return mp[(l + 1) * 30002ll + r + 1];
	return mp[(l + 1) * 30002ll + r + 1] = query(l, r);
}
vector <int> ans;
bool placed[30005], used[30005];
int calc(vector<int> w) {
    vector<int> s(N);
    for (int x: w) s[x] = 1;
	for (int i = 0; i < N; i++)
        if (!s[i])
        	return i;
    return N;
}

bool check(vector <int> vec){
	for(int l = 0; l < N; l++)
		for(int r = l + 1; r < N; r++)
			if(MEX(l, r) != calc(vector<int>(vec.begin() + l, vec.begin() + r + 1))) return 0;
	return 1;
}

void dfs(int pos, vector <int> &ret){
	if(!ans.empty()) return ;
	if(pos >= N){
		if(check(ret)) ans = ret;
		return ;
	}
	for(int i = 0; i < N; i++)
		if(!used[i]){
			used[i] = 1;
			ret[pos] = i;
			dfs(pos + 1, ret);
			used[i] = 0;
		}
}
std::vector<int> perm(int n) {
	N = n;
	mp.clear();
	vector <int> ret(n);
	memset(placed, 0, sizeof(placed));
	memset(used, 0, sizeof(used));
	if(STATE == 1){
		ans.clear();
		dfs(0, ret);
		return ans;
	}
	int pos_of_0;
	int lb = 0, rb = n - 1, mid;
	while(lb < rb){
		mid = (lb + rb) >> 1;
		if(MEX(0, mid) == 0) lb = mid + 1;
		else rb = mid; 
	}
	
	pos_of_0 = lb, ret[lb] = 0, used[0] = placed[lb] = 1;
	
	int l, r, num = 1, lst_t = 1, dir;
	l = r = pos_of_0, l--, r++;
	while(l >= 0 && r < n){
		dir = MEX(0, r - 1) >= num;
		if(dir == 0){
			while(l >= 1 && (lst_t = MEX(l, r - 1)) <= num) l--;
			if(l >= 0) ret[l] = num, used[num] = placed[l] = 1, num = max(lst_t, num + 1), l--;
		}
		else{
			while(r < n && (lst_t = MEX(l + 1, r)) <= num) r++;
			if(r < n) ret[r] = num, used[num] = placed[r] = 1, num = max(lst_t, num + 1), r++;
		}
	}
	while(l >= 0){
		while(l >= 0 && (lst_t = MEX(l, r - 1)) <= num) l--;
		if(l >= 0) ret[l] = num, used[num] = placed[l] = 1, num = max(lst_t, num + 1), l--;
	}
	while(r < n){
		while(r < n && (lst_t = MEX(l + 1, r)) <= num) r++;
		if(r < n) ret[r] = num, used[num] = placed[r] = 1, num = max(lst_t, num + 1), r++;
	}
	for(int i = 0, pos = 0; i < n; i++){
		while(used[pos] == 1 && pos < n) pos++;
		while(placed[i] == 1 && i < n) i++;
		if(i >= n) break;
		ret[i] = pos, used[pos] = 1, placed[i] = 1;
	}
    return ret;
}

             
