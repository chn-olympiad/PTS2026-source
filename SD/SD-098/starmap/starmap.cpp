//when you use vector or deque.jpg
//by OldDriverTree
#include"starmap.h"
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end()
#define P pair<int,int>
#define mid (l+r>>1)
using namespace std;

void init(int c, int t) {
	
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    report(n*(n-1)/2);
}
/*
交互库 4.5s hyw 
n<=8 怎么做，不会
考虑 k=3，显然最终不会存在 (x,y,z) 使得只有 <=1 条边
也就是说，每个点最多与一个点没有边
ans in [n(n-2)/2,n(n-1)/2]
n(n-1)/2-最大匹配？我不会 
0pts
*/
