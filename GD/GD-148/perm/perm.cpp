#include<bits/stdc++.h>
#include"perm.h"
#define ll long long
#define ull unsigned long long
#define lowbit(x) (x&-x)
#define N 30010
#define INF 0x3f3f3f3f
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
using namespace std;
int _,T;
int tmp[N];
bool vis[N];// 标记哪些数字还没有填入
int ptr,a[N],b[N],lb; 
vector<int> ans;
set<int> st;

void init(int c,int t){
	_ = c;
}

std::vector<int> perm(int n) {
	ans.resize(n);
	if(_ == 9 || _ == 10){// p_0 = 0
    	tmp[0] = 1;
    	for(int i = 1;i < n;++i)vis[i] = 0,ans[i] = -1;
    	ans[0] = 0;vis[0] = 1,ptr = 1;// ptr 指向第一个未填入的 
    	int gen = 1;// 指向第一个 -1 的 
    	for(int i = 1;i < n;++i){tmp[i] = query(0,i);
    		if(tmp[i] == tmp[i-1])continue;
    		ans[i] = tmp[i-1];vis[tmp[i-1]] = 1;// 已经填入了
    		while(ptr != tmp[i]){
    			if(vis[ptr]){++ptr;continue;}// 不重复填入 
    			while(gen < n && ans[gen] != -1)++gen;
    			ans[gen] = ptr,vis[ptr] = 1,++ptr,++gen;
			}
		}
		return ans;
	}
//	else if(_ == 11 || _ == 12){
//		int posz = -1;
//		int ql;
//		ptr = 1;
//		for(int i = 1;i < n;++i)vis[i] = 0;vis[0] = 1;
//		for(int i = 0;i < n - 1;++i){tmp[i] = query(0,i);
//			// 先特判 0 
//			if(posz == -1 && tmp[i] != 0)posz = i,ans[i] = 0,ql = posz;
//			if(posz == -1)continue;
//			// 干正事，开始推到
//			ans[i+1] = tmp[i];vis[tmp[i]] = 1;
//			while(ptr < tmp[i]){
//				if(vis[ptr]){++ptr;continue;}
//				ans[--ql] = ptr;vis[ptr] = 1,--ptr;
//			}
//		}
//		return ans;
//	}
    // 先从右往左
    tmp[n-1] = n;
    int posz = -1;lb = 0;
    for(int i = 0;i < n;++i)vis[i] = a[i] = 0,st.insert(i);
	for(int i = n-2;i >= 0;--i){tmp[i] = query(0,i);
		if(tmp[i] == tmp[i+1])continue;
		// i+1 位置等于 tmp[i]
		ans[i+1] = tmp[i];vis[tmp[i]] = 1;// 我是重要的
		b[++lb] = ans[i+1];a[b[lb]] = i+1;st.erase(i+1);
		if(tmp[i] == 0){posz = i+1;break;}
	}
	if(posz == -1){// 第一个位置一定是 0 
		posz = 0;
		ans[0] = 0,vis[0] = 1;
		b[++lb] = 0,a[0] = 0;st.erase(0);
	}
	tmp[0] = n;
	for(int i = 1;i <= posz;++i){tmp[i] = query(i,n-1);
		if(tmp[i] == tmp[i-1])continue;
		ans[i-1] = tmp[i],vis[tmp[i]] = 1;// 我也是重要的 
		b[++lb] = ans[i-1];a[b[lb]] = i-1;st.erase(i-1);
	}
//	if(posz != 0 && !a[1]){// 只有我自己才能是1 
//		ans[posz-1] = 1,vis[1] = 1;// 我也是重要的 
//		b[++lb] = 1;a[b[lb]] = posz-1;st.erase(posz-1);
//	}
	sort(b+1,b+lb+1);b[++lb] = n;
//	for(int i = 1;i <= lb;++i)printf("[%d]",b[i]);printf("\n");
	// b 第一个位置一定是 0，第二个一定是 1 
	int minn = min(a[0],a[1]);
	int ptr = 0;
	for(int i = 3;i <= lb;++i){int x = b[i];
		while(ptr < x){
			if(vis[ptr]){++ptr;continue;}
			int num = *st.lower_bound(minn);
//			printf("x = %d num = %d ptr = %d\n",x,num,ptr);
//			system("pause");
			vis[ptr] = 1,ans[num] = ptr;++ptr;
			st.erase(num);
		}
		minn = min(minn,a[x]);
	}
	return ans;
}

//int main(){
//	return 0;
//}
